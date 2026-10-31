#!/usr/bin/env python3
"""Generate private-disc GAEJ01_01 runtime locations and native array storage.

Game bytes stay in ignored orig/. The generated C contains metadata only.
Unresolved/ambiguous locations are reported before any source changes.
"""
from __future__ import annotations
import argparse
import ast
from collections import defaultdict
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
import sys
import yaml

ROOT = Path(__file__).resolve().parents[2]
VERSION = 'GAEJ01_01'
ORIG = ROOT / 'orig' / VERSION
MODULES = ('foresta', 'forestd', 'foresti', 'foresto')
SOURCE_IDS = {'foresta': 0, 'static': 1, 'forestd': 2, 'foresti': 3, 'foresto': 4}
TYPE_SIZE = {'u8': 1, 's8': 1, 'char': 1, 'unsigned char': 1,
             'u16': 2, 's16': 2, 'unsigned short': 2, 'Vtx': 16,
             'u32': 4, 's32': 4, 'unsigned int': 4, 'unsigned long': 4}
# These original data units use byte arrays, while their actual game consumers
# declare/read u16 palettes (m_field_make.c and ac_haniwa.c). Native loading
# must preserve the numeric colours rather than their original PPC byte order.
U16_PALETTE_STORAGE = {
    'mFM_obj_tree_01_pal_dol': 0x1C0,
    'mFM_obj_gold_01_pal_dol': 0x1C0,
    'hnw_face': 0x20,
}
# These byte-backed objects have numeric consumers in m_random_field.h and
# m_field_make.h. A combo record is two u16 IDs followed by type and padding;
# swapping the whole record as u16 would corrupt the last two bytes.
BYTE_STORAGE_SWAP = {
    'data_combi_table_number': (4, 3),  # SWAP_U32: the original count is 369.
    'data_combi_table': (0x8A6, 4),     # SWAP_FIELD_COMBO: 369 six-byte records.
}
ARRAY_RE = re.compile(
    r'(?P<indent>^[ \t]*)(?P<storage>(?:(?:static|extern|const|volatile)\s+)*)'
    r'(?P<type>unsigned\s+(?:char|short|int|long)|[A-Za-z_]\w*)\s+'
    r'(?P<name>\w+)\s*(?P<dim>\[[^\]\n]*\])\s*'
    r'(?P<align>(?:(?:ATTRIBUTE_ALIGN\(\d+\)|__attribute__\s*\(\(aligned\(\d+\)\)\))\s*)?)'
    r'=\s*\{[^\n]*\n[ \t]*#include\s+"(?P<header>assets/[^"\n]+\.inc)"\s*\n[ \t]*\};',
    re.MULTILINE)
SYMBOL_RE = re.compile(
    r'(?P<name>[^\s=]+)\s*=\s*\.(?P<section>\w+):(?P<address>0x[\da-fA-F]+);'
    r'\s*//.*?size:(?P<size>0x[\da-fA-F]+)')
TOKEN_RE = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[{}]')


def read32(data, off):
    if off < 0 or off + 4 > len(data):
        raise ValueError('Truncated binary header')
    return struct.unpack_from('>I', data, off)[0]


def write_if_changed(path, content):
    encoded = content.encode('utf-8', errors='surrogateescape')
    if not path.exists() or path.read_bytes() != encoded:
        path.write_bytes(encoded)


def yaz0_decode(data):
    if not data.startswith(b'Yaz0'):
        return data
    size = read32(data, 4)
    if size > 128 * 1024 * 1024:
        raise ValueError('Unreasonable Yaz0 allocation')
    out, pos = bytearray(), 16
    while len(out) < size:
        if pos >= len(data):
            raise ValueError('Truncated Yaz0 flags')
        flags, pos = data[pos], pos + 1
        for bit in range(7, -1, -1):
            if len(out) == size:
                break
            if flags & (1 << bit):
                if pos >= len(data):
                    raise ValueError('Truncated Yaz0 literal')
                out.append(data[pos]); pos += 1
            else:
                if pos + 2 > len(data):
                    raise ValueError('Truncated Yaz0 backreference')
                first, second = data[pos:pos + 2]; pos += 2
                distance, length = ((first & 15) << 8 | second) + 1, first >> 4
                if length:
                    length += 2
                else:
                    if pos >= len(data):
                        raise ValueError('Truncated Yaz0 length')
                    length, pos = data[pos] + 18, pos + 1
                if distance > len(out) or len(out) + length > size:
                    raise ValueError('Invalid Yaz0 backreference')
                for _ in range(length):
                    out.append(out[-distance])
    return bytes(out)


def prepare_originals(directory):
    sources = [('main.dol', ORIG / 'sys/main.dol')]
    sources += [(name + '.rel.szs', ORIG / 'files' / (name + '.rel.szs')) for name in MODULES]
    for name, dest in sources:
        src, data = directory / name, (directory / name).read_bytes()
        dest.parent.mkdir(parents=True, exist_ok=True)
        if dest.exists() and dest.read_bytes() != data:
            raise ValueError('Different original already exists: ' + str(dest))
        if not dest.exists():
            shutil.copy2(src, dest)
        if name.endswith('.szs'):
            raw, target = yaz0_decode(data), dest.with_suffix('')
            if target.exists() and target.read_bytes() != raw:
                raise ValueError('Different decompressed original exists: ' + str(target))
            if not target.exists():
                target.write_bytes(raw)


@dataclass(frozen=True)
class Symbol:
    module: str
    name: str
    section: str
    address: int
    size: int
    offset: int
    owner: str


def parse_splits(path):
    sections, owner = defaultdict(list), None
    for line in path.read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(':'):
            owner = line[:-1]
        match = re.match(r'\s*\.(\w+)\s+start:(0x[\da-fA-F]+)\s+end:(0x[\da-fA-F]+)', line)
        if match and owner:
            section, lo, hi = match.groups()
            sections[section].append((int(lo, 16), int(hi, 16), owner))
    return sections


class Image:
    def __init__(self, module, config):
        self.module, self.path = module, ORIG / config['object']
        self.data = self.path.read_bytes()
        if hashlib.sha1(self.data).hexdigest().lower() != config['hash'].lower():
            raise ValueError(f'{module}: original SHA-1 does not match {VERSION}')
        self.sections, self.dol_sections = {}, []
        if module == 'static':
            for i in range(18):
                if i < 7:
                    off, address, size = read32(self.data, i * 4), read32(self.data, 0x48 + i * 4), read32(self.data, 0x90 + i * 4)
                else:
                    j = i - 7
                    off, address, size = read32(self.data, 0x1C + j * 4), read32(self.data, 0x64 + j * 4), read32(self.data, 0xAC + j * 4)
                if size:
                    self.check_range(off, size)
                    self.dol_sections.append((address, off, size))
        else:
            count, table = read32(self.data, 12), read32(self.data, 16)
            # The three data-only e+ RELs have no .rodata section. Read the
            # actual section order; the USA foresta fixed index map is wrong.
            section_names = ['none']
            for line in (ROOT / config['splits']).read_text().splitlines()[1:]:
                if not line.strip():
                    break
                match = re.match(r'\s*\.(\w+)\s+type:', line)
                if match:
                    section_names.append(match[1])
            if count > 64 or table + count * 8 > len(self.data):
                raise ValueError('Invalid REL section table: ' + module)
            for i in range(min(count, len(section_names))):
                off, size = read32(self.data, table + i * 8) & ~1, read32(self.data, table + i * 8 + 4)
                if off and size:
                    self.check_range(off, size)
                    self.sections[section_names[i]] = (off, size)
        splits, self.symbols = parse_splits(ROOT / config['splits']), defaultdict(list)
        for line in (ROOT / config['symbols']).read_text().splitlines():
            match = SYMBOL_RE.match(line)
            if not match:
                continue
            name, sec = match['name'], match['section']
            address, size = int(match['address'], 16), int(match['size'], 16)
            offset = self.file_offset(sec, address, size)
            if offset is None or not size:
                continue
            owners = [owner for start, end, owner in splits.get(sec, []) if start <= address < end]
            self.symbols[name].append(Symbol(module, name, sec, address, size, offset, owners[0] if len(set(owners)) == 1 else ''))

    def check_range(self, offset, size):
        if offset < 0 or size < 0 or offset > len(self.data) or size > len(self.data) - offset:
            raise ValueError(f'{self.module}: binary range outside original')

    def file_offset(self, section, address, size):
        if self.module == 'static':
            for va, off, span in self.dol_sections:
                if va <= address and address - va <= span and size <= span - (address - va):
                    return off + address - va
        elif section in self.sections:
            off, span = self.sections[section]
            if address <= span and size <= span - address:
                return off + address
        return None


class Assets:
    def __init__(self):
        self.config = yaml.safe_load((ROOT / 'config' / VERSION / 'config.yml').read_text())
        configs = [('static', self.config)] + [(Path(x['object']).stem, x) for x in self.config['modules']]
        self.images = {module: Image(module, config) for module, config in configs}
        self.headers, self.all_symbols = {}, defaultdict(list)
        for module, config in configs:
            for name, values in self.images[module].symbols.items():
                self.all_symbols[name].extend(values)
            for item in config.get('extract', []):
                if item.get('header'):
                    if item['header'] in self.headers:
                        raise ValueError('Duplicate extraction header: ' + item['header'])
                    self.headers[item['header']] = (module, item['symbol'])

    def resolve(self, header, name, source, owner_context=None):
        if header in self.headers:
            module, locator = self.headers[header]
            symbol_name, _, qualifier = locator.partition('!')
            options = self.images[module].symbols.get(symbol_name, [])
            if qualifier:
                section, address = qualifier.lstrip('.').split(':')
                options = [x for x in options if x.section == section and x.address == int(address, 16)]
            if re.sub(r'\$\d+$', '', symbol_name) != name:
                raise ValueError(f'{header}: declared {name}, extraction specifies {symbol_name}')
        else:
            options = self.all_symbols.get(name, [])
            parts = Path(header).parts
            if len(parts) > 1 and parts[1] in MODULES:
                options = [x for x in options if x.module == parts[1]]
        if len(options) > 1:
            if owner_context:
                owned = [x for x in options if x.owner in owner_context]
                if owned:
                    options = owned
            stem = source.stem.removesuffix('.c')
            owners = [x for x in options if Path(x.owner).stem == stem]
            if owners:
                options = owners
        if len(options) > 1:
            raw = {(x.size, self.images[x.module].data[x.offset:x.offset + x.size]) for x in options}
            if len(raw) == 1:
                options = sorted(options, key=lambda x: (SOURCE_IDS[x.module], x.offset))[:1]
        if len(options) != 1:
            raise ValueError(f'{header}: {len(options)} locations for {name} in {source.relative_to(ROOT)}')
        return options[0]

    def owner_context(self, matches):
        common = None
        for match in matches:
            owners = {x.owner for x in self.all_symbols.get(match['name'], []) if x.owner}
            if owners:
                common = owners if common is None else common & owners
        return common


def clean_source(text):
    text = re.sub(r'/\* EPLUS_RUNTIME_ARRAY_BEGIN \*/\n#ifdef TARGET_PC\n.*?\n#else\n(.*?)\n#endif\n/\* EPLUS_RUNTIME_ARRAY_END \*/', r'\1', text, flags=re.DOTALL)
    text = re.sub(r'\n/\* EPLUS_RUNTIME_UNDEF_BEGIN \*/.*?/\* EPLUS_RUNTIME_UNDEF_END \*/\n', '', text, flags=re.DOTALL)
    text = re.sub(r'\n/\* EPLUS_RUNTIME_FILE_BEGIN \*/.*?/\* EPLUS_RUNTIME_FILE_END \*/\n?', '', text, flags=re.DOTALL)
    # The portability merge may bring the USA generator's wrappers along with
    # platform fixes. Restore only their original asset declarations and discard
    # their offset-bearing init hooks before generating e+ locations.
    text = re.sub(r'\n#ifdef TARGET_PC\nextern void pc_load_asset\([^\n]*\nvoid _pc_load_[^\n]*\{\n.*?\n}\n#endif\n?', '\n', text, flags=re.DOTALL)
    edits = []
    for match in ARRAY_RE.finditer(text):
        start = text.rfind('#ifdef TARGET_PC', 0, match.start())
        if start < 0:
            continue
        before = text[start:match.start()]
        tail = re.match(r'\s*#endif\b', text[match.end():])
        if tail and before.rstrip().endswith('#else') and before.count('#if') == 1:
            native = before.split('#else')[0]
            if match['name'] in native and ('pc_load_asset' in native or (';' in native and '{' not in native)):
                edits.append((start, match.end() + tail.end(), match[0]))
    for start, end, original in reversed(edits):
        text = text[:start] + original + text[end:]
    return text


def function_name(path):
    return '_pc_load_' + re.sub(r'\W', '_', str(path.relative_to(ROOT)))


def scope_at(text, position):
    stack = []
    for match in TOKEN_RE.finditer(text):
        if match.start() >= position:
            break
        if match[0] == '{':
            stack.append(match.start())
        elif match[0] == '}' and stack:
            stack.pop()
    if not stack:
        return None
    depth = 0
    for match in TOKEN_RE.finditer(text, stack[-1]):
        if match[0] == '{':
            depth += 1
        elif match[0] == '}':
            depth -= 1
            if depth == 0:
                return match.start()
    raise ValueError('Unbalanced source braces')


def scan(assets):
    result, problems = [], []
    for path in sorted((ROOT / 'src').rglob('*')):
        if not path.is_file() or path.suffix not in ('.c', '.cpp', '.c_inc'):
            continue
        text = clean_source(path.read_bytes().decode('utf-8', errors='surrogateescape'))
        matches = list(ARRAY_RE.finditer(text))
        owner_context = assets.owner_context(matches)
        for match in matches:
            try:
                sym = assets.resolve(match['header'], match['name'], path, owner_context)
                typ = ' '.join(match['type'].split())
                if match['name'] in BYTE_STORAGE_SWAP:
                    size, _ = BYTE_STORAGE_SWAP[match['name']]
                    if typ != 'u8' or sym.size != size:
                        raise ValueError('Original byte-backed field data changed: ' + match['name'])
                if match['name'] in U16_PALETTE_STORAGE:
                    if typ != 'u8' or sym.size != U16_PALETTE_STORAGE[match['name']]:
                        raise ValueError('Original byte-backed palette changed: ' + match['name'])
                    typ = 'u16'
                if typ not in TYPE_SIZE or sym.size % TYPE_SIZE[typ]:
                    raise ValueError('Asset size/type mismatch: ' + typ)
                local_end = scope_at(text, match.start())
                if local_end is not None and 'static' not in match['storage'].split():
                    raise ValueError('Function-local asset is not static')
                result.append({'file': path, 'match': match, 'symbol': sym, 'type': typ,
                               'local_end': local_end, 'static': 'static' in match['storage'].split()})
            except ValueError as error:
                problems.append({'file': str(path.relative_to(ROOT)), 'name': match['name'],
                                 'header': match['header'], 'error': str(error)})
    return result, problems


def swap_type(typ):
    return 2 if typ == 'Vtx' else 1 if TYPE_SIZE[typ] == 2 else 3 if TYPE_SIZE[typ] == 4 else 0


def asset_swap(entry):
    override = BYTE_STORAGE_SWAP.get(entry['match']['name'])
    return override[1] if override else swap_type(entry['type'])


def source_load(entry, variable):
    sym = entry['symbol']
    return (f'pc_load_asset("{entry["match"]["header"].replace(".inc", ".bin")}", {variable}, '
            f'0x{sym.size:X}, 0x{sym.offset:X}, {SOURCE_IDS[sym.module]}, {asset_swap(entry)});')


def configured_data_sources():
    """Explicit objects plus existing split sources and local include closure."""
    from eplus_source_inventory import inventory
    return inventory(ROOT)[1]


def rewrite_sources(entries, data_only=False):
    active_data = configured_data_sources()
    by_file, globals_by_name = defaultdict(list), defaultdict(list)
    for entry in entries:
        by_file[entry['file']].append(entry)
        if not entry['static'] and entry['local_end'] is None:
            globals_by_name[entry['match']['name']].append(entry)
    canonical = {}
    for name, values in globals_by_name.items():
        bindings = {(x['symbol'].module, x['symbol'].offset, x['symbol'].size, x['type']) for x in values}
        if len(bindings) != 1:
            raise ValueError('Conflicting global definitions: ' + name)
        canonical[name] = min(values, key=lambda x: (x['file'].is_relative_to(ROOT / 'src/data') and x['file'] not in active_data,
                                                    len(x['file'].parts), str(x['file'])))
    # A compiled typed initializer is authoritative over an obsolete raw .inc
    # representation of the same object (notably the pointer-rich data_fdd).
    native_initializers = {}
    initializer = re.compile(r'^[ \t]*(?P<storage>(?:(?:static|const|extern)\s+)*)'
                             r'(?P<type>[A-Za-z_]\w*)(?:(?P<pointer>(?:[ \t]*\*[ \t]*(?:(?:const|volatile)[ \t]*)?)+)|[ \t]+)'
                             r'(?P<name>\w+)\s*(?:\[[^\]\n]*\]\s*)+'
                             r'(?:ATTRIBUTE_ALIGN\(\d+\)\s*)?=\s*\{', re.M)
    for source in sorted(active_data):
        text = clean_source(source.read_bytes().decode('utf-8', errors='surrogateescape'))
        for match in initializer.finditer(text):
            name = match['name']
            if name not in canonical or 'static' in match['storage'].split() or scope_at(text, match.start()) is not None:
                continue
            end = scope_at(text, match.end())
            if end is None or re.search(r'#include\s+"assets/', text[match.start():end]):
                continue
            native_initializers[name] = {'file': str(source.relative_to(ROOT)), 'type': match['type'] + (match['pointer'] or '').strip(),
                                         'line': text[:match.start()].count('\n') + 1,
                                         'original_bytes': canonical[name]['symbol'].size}
    write_if_changed(ROOT / '.runtime/native-data-initializers.json', json.dumps(native_initializers, indent=2) + '\n')
    central = [entry for name, entry in canonical.items() if name not in native_initializers]
    hooks, changed = [], []
    for path, values in by_file.items():
        if data_only and not path.is_relative_to(ROOT / 'src/data'):
            continue
        if path.is_relative_to(ROOT / 'src/data') and path not in active_data:
            write_if_changed(path, clean_source(path.read_bytes().decode('utf-8', errors='surrogateescape')))
            continue
        text, modifications, lifts, loads = clean_source(path.read_bytes().decode('utf-8', errors='surrogateescape')), [], [], []
        for number, entry in enumerate(values):
            match, sym = entry['match'], entry['symbol']
            name, typ = match['name'], entry['type']
            count = f'0x{sym.size:X}' if TYPE_SIZE[typ] == 1 else f'0x{sym.size:X} / sizeof({typ})'
            align = match['align'].strip() or 'ATTRIBUTE_ALIGN(32)'
            storage = 'static ' if entry['static'] else ''
            if entry['local_end'] is not None:
                lifted = function_name(path) + f'_local_{number}_{name}'
                lifts.append(f'{typ} {lifted}[{count}] {align};')
                native = f'extern {typ} {lifted}[{count}];\n#define {name} {lifted}'
                loads.append(source_load(entry, lifted))
                undef = f'\n/* EPLUS_RUNTIME_UNDEF_BEGIN */\n#ifdef TARGET_PC\n#undef {name}\n#endif\n/* EPLUS_RUNTIME_UNDEF_END */\n'
                modifications.append((entry['local_end'], entry['local_end'], undef))
            elif entry['static']:
                native = f'{storage}{typ} {name}[{count}] {align};'
                loads.append(source_load(entry, name))
            elif canonical[name] is entry:
                native = f'extern {typ} {name}[{count}];'
            else:
                native = f'extern {typ} {name}[{count}];'
            replacement = ('/* EPLUS_RUNTIME_ARRAY_BEGIN */\n#ifdef TARGET_PC\n' + native +
                           '\n#else\n' + match[0] + '\n#endif\n/* EPLUS_RUNTIME_ARRAY_END */')
            modifications.append((match.start(), match.end(), replacement))
        for start, end, value in sorted(modifications, key=lambda x: x[0], reverse=True):
            text = text[:start] + value + text[end:]
        if lifts or loads:
            text += '\n/* EPLUS_RUNTIME_FILE_BEGIN */\n#ifdef TARGET_PC\n' + '\n'.join(lifts) + '\n'
            if loads:
                hook = function_name(path)
                hooks.append(hook)
                text += 'extern void pc_load_asset(const char*, void*, unsigned int, unsigned int, int, int);\n'
                text += 'void ' + hook + '(void) {\n' + ''.join('    ' + x + '\n' for x in loads) + '}\n'
            text += '#endif\n/* EPLUS_RUNTIME_FILE_END */\n'
        write_if_changed(path, text)
        changed.append(str(path.relative_to(ROOT)))
    return central, hooks, changed


def write_runtime(central, hooks, assets):
    from gen_eplus_scene_data import generate
    scene_aliases, scene_report = generate(central)
    # The platform's diagnostic BFN parser performs its own structured endian
    # conversion, so retain that hook while binding it to the exact e+ DOL.
    font_source = ROOT / 'src/static/JSystem/JFramework/JFWSystem.cpp'
    font_options = assets.images['static'].symbols.get('JUTResFONT_Ascfont_fix12', [])
    if len(font_options) != 1:
        raise ValueError('Ambiguous diagnostic BFN font symbol')
    font = font_options[0]
    source = font_source.read_bytes().decode('utf-8', errors='surrogateescape')
    pattern = r'(void _pc_load_JUTResFONT_Ascfont_fix12\(void\)\s*\{\s*)pc_load_asset\([^;]+;'
    replacement = (r'\1pc_load_asset(NULL, (void*)&JUTResFONT_Ascfont_fix12, '
                   f'0x{font.size:X}, 0x{font.offset:X}, 1 /* SRC_DOL */, 0 /* SWAP_NONE */);')
    source, count = re.subn(pattern, replacement, source)
    if count != 1:
        raise ValueError('Diagnostic BFN load hook missing or duplicated')
    write_if_changed(font_source, source)
    hooks = [*hooks, '_pc_load_JUTResFONT_Ascfont_fix12']
    template = (ROOT / 'pc/tools/runtime_assets_template.c').read_text()
    declarations, table = [], []
    for entry in central:
        name, typ, sym = entry['match']['name'], entry['type'], entry['symbol']
        count = f'0x{sym.size:X}' if TYPE_SIZE[typ] == 1 else f'0x{sym.size:X} / sizeof({typ})'
        if name in scene_aliases:
            declarations.append(f'extern {typ} {name}[{count}];')
        else:
            declarations.append(f'{typ} {name}[{count}] ATTRIBUTE_ALIGN(32);')
            table.append(f'    {{"{entry["match"]["header"].replace(".inc", ".bin")}", {name}, 0x{sym.size:X}, '
                         f'0x{sym.offset:X}, {SOURCE_IDS[sym.module]}, {asset_swap(entry)}}},')
    content = template.replace('@DECLARATIONS@', '\n'.join(declarations)).replace('@ASSET_TABLE@', '\n'.join(table))
    content = content.replace('@HOOK_DECLARATIONS@', '\n'.join('extern void ' + name + '(void);' for name in hooks))
    content = content.replace('@HOOK_CALLS@', '\n'.join('    ' + name + '();' for name in hooks))
    write_if_changed(ROOT / 'pc/src/pc_assets.c', content)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--originals', type=Path)
    parser.add_argument('--scan-only', action='store_true')
    parser.add_argument('--apply', action='store_true')
    parser.add_argument('--data-only', action='store_true')
    parser.add_argument('--report', type=Path, default=ROOT / '.runtime/eplus-runtime-assets.json')
    args = parser.parse_args()
    if args.originals:
        prepare_originals(args.originals)
    assets = Assets()
    entries, problems = scan(assets)
    report = {'version': VERSION, 'entries': len(entries), 'problems': problems,
              'modules': {module: {'bytes': len(image.data), 'sha1': hashlib.sha1(image.data).hexdigest()}
                          for module, image in assets.images.items()},
              'assets': [{'file': str(e['file'].relative_to(ROOT)), 'name': e['match']['name'],
                          'header': e['match']['header'], 'module': e['symbol'].module,
                          'section': e['symbol'].section, 'address': e['symbol'].address,
                          'offset': e['symbol'].offset, 'bytes': e['symbol'].size,
                          'type': e['type'], 'static': e['static'], 'local': e['local_end'] is not None}
                         for e in entries]}
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({'version': VERSION, 'entries': len(entries), 'problems': len(problems), 'report': str(args.report)}, indent=2))
    if problems:
        for problem in problems[:30]:
            print(problem['error'], file=sys.stderr)
        raise SystemExit('Unresolved assets; source was not rewritten')
    if args.apply:
        central, hooks, changed = rewrite_sources(entries, args.data_only)
        if not args.data_only:
            write_runtime(central, hooks, assets)
        report['generated'] = {
            'definitions': [{'name': e['match']['name'], 'file': 'pc/src/pc_assets.c',
                             'original_source': str(e['file'].relative_to(ROOT))} for e in central],
            'hooks': [{'name': function_name(ROOT / path), 'file': path} for path in changed
                      if function_name(ROOT / path) in hooks],
            'source_files': changed,
        }
        args.report.write_text(json.dumps(report, indent=2) + '\n')
        print(json.dumps({'source_files_generated': len(changed), 'central_assets': len(central), 'static_hooks': len(hooks), 'data_only': args.data_only}))


if __name__ == '__main__':
    main()
