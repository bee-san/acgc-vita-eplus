#!/usr/bin/env python3
"""Reconstruct native e+ scene data using exact JP bytes and typed REL edges.

No USA payload or guessed pointer values are used. Unknown schemas, invalid
spans, conflicting scalar interpretations, and unresolved native targets fail.
"""
from __future__ import annotations
from collections import Counter, deque
from bisect import bisect_right
import json
from pathlib import Path
import re
import struct

from compare_eplus_rel_data import Originals
from gen_runtime_assets import ROOT, write_if_changed

MONOLITHS = ('foresti', 'foresto')
BUFFER_MODULES = ('foresti', 'foresto', 'forestd')
SCHEMAS = {'u8', 'char', 's8', 'u16', 's16', 'u32', 's32', 'Vtx', 'Gfx', 'u16*',
           'cKF_Skeleton_R_c', 'cKF_Joint_R_c', 'cKF_Animation_R_c',
           'EVW_ANIME_DATA', 'EVW_ANIME_SCROLL', 'EVW_ANIME_COLREG', 'EVW_ANIME_TEXANIME', 'POINTER_TEXTURE'}


class SceneData:
    def __init__(self, originals, roots, central):
        self.originals, self.roots = originals, roots
        self.images = originals.images
        self.central = {entry['match']['name']: entry for entry in central}
        self.permutations = {module: bytearray(self.images[module].sections['data'][2]) for module in BUFFER_MODULES}
        self.queue, self.visited = deque(), set()
        self.fixups, self.external = {}, {}
        self.migrated = set()
        self.types, self.events = Counter(), []
        self.relocations = {(module, section, offset): (kind, target, target_section, address)
                            for module, image in self.images.items() for section, records in image.relocations.items()
                            for offset, kind, target, target_section, address in records}

    def span(self, module, section, address, size):
        image = self.images[module]
        offset = image.offset(section, address, size)
        if offset is None or offset + size > len(image.data):
            raise ValueError(f'{module}/{section}+{address:X}: span {size:X} outside original')
        return image.data[offset:offset + size]

    def symbol(self, module, section, address):
        addresses, symbols = self.images[module].target_index[section]
        end = bisect_right(addresses, address)
        choices = [s for s in symbols[max(0, end - 20):end]
                   if s.address <= address < s.address + s.size and re.fullmatch(r'[A-Za-z_]\w*', s.name)]
        if not choices: raise ValueError(f'{module}/{section}+{address:X}: no named original symbol')
        return min(choices, key=lambda s: (s.address != address, s.size, not s.global_scope, s.name))

    def mark(self, module, address, size, unit):
        values = self.permutations[module]
        if address < 0 or size < 0 or address > len(values) or size > len(values) - address or size % unit or address % unit:
            raise ValueError(f'{module}+{address:X}: invalid unit-{unit} field span {size:X}')
        pattern = {1: (4,), 2: (5, 3), 4: (7, 5, 3, 1)}[unit]
        for index in range(size):
            new = pattern[index % unit]
            old = values[address + index]
            if old and old != new:
                raise ValueError(f'{module}+{address + index:X}: conflicting field byte order {old}/{new}')
            values[address + index] = new

    def enqueue(self, module, section, address, schema, size=None):
        if schema not in SCHEMAS: raise ValueError('Unknown e+ scene schema: ' + schema)
        if section != 'data': raise ValueError(f'{module}/{section}: cannot interpret scene {schema}')
        if size is None:
            symbol = self.symbol(module, section, address)
            size = symbol.address + symbol.size - address
        self.span(module, section, address, size)
        key = module, section, address, size, schema
        if key not in self.visited:
            self.visited.add(key)
            self.queue.append(key)

    def pointer(self, module, address, schema, size=None, nullable=False):
        record = self.relocations.get((module, 'data', address))
        if record is None:
            value, = struct.unpack('>I', self.span(module, 'data', address, 4))
            if nullable and value == 0: return None
            raise ValueError(f'{module}+{address:X}: pointer has no original REL relocation ({value:X})')
        kind, target_id, section_index, target_address = record
        if kind != 1: raise ValueError(f'{module}+{address:X}: unsupported relocation type {kind}')
        target_image = self.originals.ids[target_id]
        target_module = target_image.module
        target_section = 'absolute' if target_id == 0 else target_image.section_names[section_index]
        self.mark(module, address, 4, 4)
        if target_module in MONOLITHS and target_section == 'data':
            symbol = self.symbol(target_module, target_section, target_address)
            if size is not None and size > symbol.size - (target_address - symbol.address):
                raise ValueError('Typed target span exceeds ' + symbol.name)
            self.enqueue(target_module, target_section, target_address, schema, size)
            target = ('buffer', BUFFER_MODULES.index(target_module), target_address)
        else:
            # Data already compiled/loaded elsewhere must point to its actual
            # mutable native object, particularly foresta's BSS texture buffers.
            addresses, symbols = target_image.target_index[target_section]
            end = bisect_right(addresses, target_address)
            candidates = [s for s in symbols[max(0, end - 20):end]
                          if (target_id == 0 or s.section == target_section)
                          and s.address <= target_address < s.address + s.size
                          and re.fullmatch(r'[A-Za-z_]\w*', s.name)
                          and (s.global_scope or target_module == 'forestd')]
            if not candidates:
                raise ValueError(f'No native target for {target_module}/{target_section}+{target_address:X}')
            symbol = min(candidates, key=lambda s: (s.address != target_address, s.size, not s.global_scope, s.name))
            if size is not None and size > symbol.size - (target_address - symbol.address):
                raise ValueError('Native pointer target span exceeds ' + symbol.name)
            if target_module == 'forestd' and (not symbol.global_scope or symbol.name in self.central or symbol.name in ('tmpr2_model', 'tmpr2_modelT')):
                self.enqueue('forestd', 'data', target_address, schema, size)
                target = ('buffer', 2, target_address)
                if symbol.name in self.central: self.migrated.add(symbol.name)
            else:
                self.external.setdefault(symbol.name, len(self.external))
                target = ('native', self.external[symbol.name], target_address - symbol.address)
        previous = self.fixups.setdefault((module, address), target)
        if previous != target: raise ValueError('Conflicting native pointer binding')
        return target_module, target_section, target_address

    def palette_extent(self, module, address, requested):
        _, target_id, section, at = self.relocations[(module, 'data', address)]
        image = self.originals.ids[target_id]
        if image.module not in MONOLITHS: return requested
        symbol = self.symbol(image.module, image.section_names[section], at)
        available = symbol.size - (at - symbol.address)
        if requested > available:
            # Original e+ requests256 colors for this16-color chest palette.
            # Its sole CI8 image uses indices3/4; preserve the original command
            # while never byte-swapping the adjacent texture as palette data.
            if (module, address, symbol.name, requested, available) != (
                    'foresti', 0x1DA31C, 'int_sum_blue_chest02_pal', 512, 32):
                raise ValueError('Unverified oversized original palette request')
            top = self.symbol('foresti', 'data', 0x1D9E40)
            pixels = self.span('foresti', 'data', top.address, top.size)
            if top.name != 'int_sum_blue_chest02_top_tex' or top.size != 256 or set(pixels) != {3, 4}:
                raise ValueError('Chest palette exception image proof failed')
            self.events.append({'kind': 'original_tlut_count_exceeds_named_palette', 'source_module': module,
                                'source_address': address, 'palette': symbol.name, 'requested': requested,
                                'declared_bytes': available})
        return min(available, requested)

    def process(self, module, section, address, size, schema):
        self.types[schema] += 1
        data = self.span(module, section, address, size)
        if schema in ('u8', 's8', 'char', 'EVW_ANIME_SCROLL'):
            self.mark(module, address, size, 1)
        elif schema in ('u16', 's16'):
            self.mark(module, address, size, 2)
        elif schema in ('u32', 's32'):
            self.mark(module, address, size, 4)
        elif schema == 'Vtx':
            if size % 16: raise ValueError('Vtx span is not 16-byte records')
            for at in range(address, address + size, 16):
                self.mark(module, at, 12, 2)
                self.mark(module, at + 12, 4, 1)
        elif schema in ('u16*', 'POINTER_TEXTURE'):
            if size % 4: raise ValueError('Pointer table size')
            for at in range(address, address + size, 4):
                self.pointer(module, at, 'u16' if schema == 'u16*' else 'u8', nullable=True)
        elif schema == 'Gfx':
            if size % 8: raise ValueError('Gfx span is not 8-byte records')
            self.mark(module, address, size, 4)
            for relative in range(0, size, 8):
                word, = struct.unpack_from('>I', data, relative)
                pointer_at = address + relative + 4
                if (module, 'data', pointer_at) not in self.relocations: continue
                opcode = word >> 24
                if opcode == 0x01: self.pointer(module, pointer_at, 'Vtx', ((word >> 12) & 255) * 16)
                elif opcode == 0xFD:
                    if word == 0xFD100000:
                        # gsDPLoadTLUT_pal16 sets a classic N64 RGBA16,
                        # width-one image before the non-Dolphin LOADTLUT.
                        self.pointer(module, pointer_at, 'u16')
                        self.events.append({'kind': 'classic_n64_tlut_palette_image', 'source_module': module,
                                            'source_address': pointer_at, 'command': word})
                        continue
                    if not word & 0x40000:
                        # Classic N64 tile/load commands describe their height
                        # separately. The original named image bounds apply.
                        self.pointer(module, pointer_at, 'u8')
                        continue
                    width, height = (word & 1023) + 1, (((word >> 10) & 255) + 1) * 4
                    pixel_size = (word >> 19) & 3
                    block_width, block_height = ((8, 8), (8, 4), (4, 4), (4, 4))[pixel_size]
                    texture_size = ((width + block_width - 1) // block_width) * ((height + block_height - 1) // block_height) * (64 if pixel_size == 3 else 32)
                    self.pointer(module, pointer_at, 'u8', texture_size)
                elif opcode == 0xF0:
                    self.pointer(module, pointer_at, 'u16', self.palette_extent(module, pointer_at, (word & 0x3FFF) * 2))
                elif opcode == 0xDE: self.pointer(module, pointer_at, 'Gfx')
                elif opcode == 0xDA: self.pointer(module, pointer_at, 'u32', 64)
                elif opcode == 0xDC and (word & 255) == 8: self.pointer(module, pointer_at, 'u16', 16)
                else: raise ValueError(f'{module}+{address + relative:X}: unknown Gfx pointer opcode {word:08X}')
        elif schema == 'cKF_Skeleton_R_c':
            if size != 8: raise ValueError('Skeleton ABI size')
            self.mark(module, address, 2, 1)
            self.pointer(module, address + 4, 'cKF_Joint_R_c', data[0] * 12)
        elif schema == 'cKF_Joint_R_c':
            if size % 12: raise ValueError('Joint ABI size')
            for at in range(address, address + size, 12):
                self.pointer(module, at, 'Gfx', nullable=True)
                self.mark(module, at + 4, 2, 1)
                self.mark(module, at + 6, 6, 2)
        elif schema == 'cKF_Animation_R_c':
            if size != 20: raise ValueError('Animation ABI size')
            for offset, primitive in ((0, 'u8'), (4, 's16'), (8, 's16'), (12, 's16')):
                self.pointer(module, address + offset, primitive, nullable=True)
            self.mark(module, address + 16, 4, 2)
        elif schema == 'EVW_ANIME_DATA':
            if size % 8: raise ValueError('EVW root ABI size')
            for relative in range(0, size, 8):
                segment, kind = data[relative], struct.unpack_from('>h', data, relative + 2)[0]
                self.mark(module, address + relative, 1, 1)
                self.mark(module, address + relative + 2, 2, 2)
                if not segment: continue
                if kind == 0: self.pointer(module, address + relative + 4, 'EVW_ANIME_SCROLL', 4)
                elif kind == 1: self.pointer(module, address + relative + 4, 'EVW_ANIME_SCROLL', 8)
                elif kind in (2, 3, 4): self.pointer(module, address + relative + 4, 'EVW_ANIME_COLREG', 16)
                elif kind == 5: self.pointer(module, address + relative + 4, 'EVW_ANIME_TEXANIME', 16)
                else: raise ValueError('Unknown EVW animation type ' + str(kind))
        elif schema == 'EVW_ANIME_COLREG':
            if size != 16: raise ValueError('EVW color register ABI')
            self.mark(module, address, 4, 2)
            self.pointer(module, address + 4, 'u8', nullable=True)
            self.pointer(module, address + 8, 'u8', nullable=True)
            self.pointer(module, address + 12, 'u16', nullable=True)
        elif schema == 'EVW_ANIME_TEXANIME':
            if size != 16: raise ValueError('EVW texture animation ABI')
            self.mark(module, address, 4, 2)
            self.pointer(module, address + 4, 'POINTER_TEXTURE')
            self.pointer(module, address + 8, 'u8')
            self.pointer(module, address + 12, 'u16', nullable=True)
        else: raise ValueError('Unhandled exact schema ' + schema)

    def build(self):
        for name, item in self.roots.items():
            module, = item['modules']
            symbol, = [s for s in self.images[module].symbols[name] if s.section == 'data']
            schema = item['type']
            if name == 'int_tak_nes_af_tex_rgb_ci4':
                # Genuine consumer binds this mislabeled Gfx extern to texture
                # segment8. The JP model itself proves CI4,32x32 at that segment.
                model, = self.images[module].symbols['int_tak_nes01_game_on_model']
                command = self.span(module, 'data', model.address + 40, 8)
                if symbol.size != 512 or command != bytes.fromhex('FD441C1F08000000') or any(
                        m == module and section == 'data' and symbol.address <= offset < symbol.address + symbol.size
                        for m, section, offset in self.relocations):
                    raise ValueError('Mislabeled NES texture schema proof failed')
                schema = 'u8'
                self.events.append({'kind': 'texture_consumer_overrides_mislabeled_gfx_extern', 'name': name,
                                    'bytes': 512, 'model': model.name, 'model_command_offset': 40,
                                    'command': 'FD441C1F08000000', 'source': item['source'], 'line': item['line']})
            self.enqueue(module, 'data', symbol.address, schema, symbol.size)
        for entry in self.central.values():
            symbol = entry['symbol']
            if symbol.module in MONOLITHS and entry['type'] not in ('u8', 's8', 'char'):
                self.enqueue(symbol.module, symbol.section, symbol.address, entry['type'], symbol.size)
        while self.queue:
            item = self.queue.popleft()
            try: self.process(*item)
            except ValueError as error: raise ValueError(f'{item}: {error}') from error
        # Native C can directly access an entire migrated primitive array.
        # Preserve that full primitive schema even if a Gfx edge uses a slice.
        for name in self.migrated:
            entry = self.central[name]
            symbol = entry['symbol']
            if entry['type'] not in ('u8', 's8', 'char'):
                self.enqueue(symbol.module, symbol.section, symbol.address, entry['type'], symbol.size)
        while self.queue: self.process(*self.queue.popleft())

    def operations(self):
        result = []
        for module, values in self.permutations.items():
            offset = 0
            while offset < len(values):
                value = values[offset]
                if value in (0, 4): offset += 1; continue
                unit = 4 if value == 7 else 2 if value == 5 else None
                if unit is None: raise ValueError('Noncanonical scalar permutation')
                pattern = bytes((7, 5, 3, 1) if unit == 4 else (5, 3))
                start = offset
                while values[offset:offset + unit] == pattern: offset += unit
                result.append((BUFFER_MODULES.index(module), start, offset - start, unit))
        return result


def generate(central):
    originals_dir = ROOT / 'orig/GAEJ01_01'
    # Original image parser expects flat filenames; the tracked loader uses
    # normal ignored orig/ layout, so explicit private symlinks are read only.
    flat = ROOT / '.runtime/scene-originals'
    flat.mkdir(parents=True, exist_ok=True)
    for path in [originals_dir / 'sys/main.dol', *(originals_dir / 'files' / (m + '.rel') for m in ('foresta', 'forestd', 'foresti', 'foresto'))]:
        link = flat / path.name
        if not link.exists(): link.symlink_to(path)
    originals = Originals(ROOT, 'GAEJ01_01', flat)
    roots = json.loads((ROOT / 'pc/tools/eplus_scene_roots.json').read_text())
    scene = SceneData(originals, roots, central)
    scene.build()
    operations = scene.operations()
    aliases = {}
    for name, item in roots.items():
        module, = item['modules']; symbol, = [s for s in originals.images[module].symbols[name] if s.section == 'data']
        aliases[name] = module, symbol.address, symbol.size
    for name, entry in scene.central.items():
        symbol = entry['symbol']
        if symbol.module in MONOLITHS or name in scene.migrated: aliases[name] = symbol.module, symbol.address, symbol.size
    lines = ['/* Generated exact GAEJ01 Rev1 scene spans, aliases, scalar schemas and REL fixups. */']
    for module in BUFFER_MODULES:
        lines.append(f'u8 pc_scene_{module}[0x{len(scene.permutations[module]):X}] ATTRIBUTE_ALIGN(32);')
    for name, (module, address, size) in sorted(aliases.items()):
        lines.append(f'__asm__(".global {name}\\n.set {name}, pc_scene_{module} + {address}\\n.size {name}, {size}\\n");')
    for name, number in scene.external.items():
        lines.append(f'extern u8 pc_scene_native_{number}[] __asm__("{name}");')
    lines += ['typedef struct { u32 module, offset, size, unit; } SceneScalar;', 'static const SceneScalar scene_scalars[] = {']
    lines += [f'    {{ {module}, 0x{offset:X}, 0x{size:X}, {unit} }},' for module, offset, size, unit in operations]
    lines += ['};', 'typedef struct { u32 module, offset, target_module, target_offset; u8* native; } ScenePointer;',
              'static const ScenePointer scene_pointers[] = {']
    for (module, offset), target in sorted(scene.fixups.items()):
        kind, target_module, addend = target
        lines.append(f'    {{ {BUFFER_MODULES.index(module)}, 0x{offset:X}, {target_module if kind == "buffer" else 3}, 0x{addend:X}, '
                     + ('NULL' if kind == 'buffer' else f'pc_scene_native_{target_module}') + ' },')
    lines += ['};', 'static void pc_scene_data_load(void) {',
              '    u8* buffers[] = { pc_scene_foresti, pc_scene_foresto, pc_scene_forestd };',
              '    const u32 sizes[] = { sizeof(pc_scene_foresti), sizeof(pc_scene_foresto), sizeof(pc_scene_forestd) };',
              '    unsigned int i, errors = load_errors;']
    for module in BUFFER_MODULES:
        image = originals.images[module]
        offset, _, size = image.sections['data']
        source_id = {'foresti': 3, 'foresto': 4, 'forestd': 2}[module]
        lines.append(f'    pc_load_asset("{module}/native-scene-data", pc_scene_{module}, 0x{size:X}, 0x{offset:X}, {source_id}, SWAP_NONE);')
    lines += ['    if (load_errors != errors) return;',
              '    for (i = 0; i < sizeof(scene_scalars) / sizeof(scene_scalars[0]); i++) {',
              '        const SceneScalar* s = &scene_scalars[i];',
              '        if (s->module >= 3 || s->offset > sizes[s->module] || s->size > sizes[s->module] - s->offset ||',
              '            (s->unit != 2 && s->unit != 4) || s->offset % s->unit || s->size % s->unit) { load_errors++; continue; }',
              '        if (s->unit == 2) pc_bswap_asset_u16(buffers[s->module] + s->offset, s->size);',
              '        else pc_bswap_asset_u32(buffers[s->module] + s->offset, s->size);',
              '    }',
              '    for (i = 0; i < sizeof(scene_pointers) / sizeof(scene_pointers[0]); i++) {',
              '        const ScenePointer* p = &scene_pointers[i];',
              '        u8* target;',
              '        if (p->module >= 3 || p->offset > sizes[p->module] || 4 > sizes[p->module] - p->offset || p->offset % 4 ||',
              '            p->target_module > 3 || (p->target_module < 3 && p->target_offset >= sizes[p->target_module]) ||',
              '            (p->target_module == 3 && !p->native)) { load_errors++; continue; }',
              '        target = p->target_module < 3 ? buffers[p->target_module] + p->target_offset : p->native + p->target_offset;',
              '        memcpy(buffers[p->module] + p->offset, &target, 4);',
              '    }', '}', '']
    output = ROOT / 'pc/src/pc_eplus_scene_data.c_inc'
    write_if_changed(output, '\n'.join(lines))
    report = {'roots': len(roots), 'aliases': len(aliases), 'schemas': dict(scene.types), 'scalar_operations': len(operations),
              'pointer_fixups': len(scene.fixups), 'native_targets': scene.external, 'events': scene.events,
              'visited': [dict(zip(('module', 'section', 'address', 'size', 'schema'), item)) for item in sorted(scene.visited)],
              'aliases_by_name': {name: {'module': value[0], 'address': value[1], 'size': value[2]} for name, value in aliases.items()}}
    (ROOT / '.runtime/eplus-scene-data.json').write_text(json.dumps(report, indent=2) + '\n')
    return set(aliases), report
