#!/usr/bin/env python3
"""Compare original JP/USA data after exact symbol-target REL normalization.

Only verified original images are read. A match permits native C descriptor
reuse; referenced textures/data still need genuine JP bindings. It does not
establish whole-file or runtime compatibility.
"""
from __future__ import annotations
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import struct
import yaml

from gen_runtime_assets import ROOT, SYMBOL_RE, parse_splits, yaz0_decode


def u32(data, offset):
    return struct.unpack_from('>I', data, offset)[0]


@dataclass(frozen=True)
class Symbol:
    module: str
    name: str
    section: str
    address: int
    size: int
    offset: int | None
    owner: str
    global_scope: bool = False


class Image:
    def __init__(self, root, original, module, config):
        self.module = module
        filename = Path(config['object']).name
        path = original / filename
        if not path.exists(): path = original / (filename + '.szs')
        self.data = yaz0_decode(path.read_bytes())
        actual = hashlib.sha1(self.data).hexdigest()
        if actual.lower() != config['hash'].lower():
            raise ValueError(f'{module}: original hash mismatch {actual}')
        self.sections = {}
        self.section_names = ['none']
        if module != 'static':
            for line in (root / config['splits']).read_text().splitlines()[1:]:
                if not line.strip(): break
                match = re.match(r'\s*\.(\w+)\s+type:', line)
                if match: self.section_names.append(match[1])
            self.id = u32(self.data, 0)
            count, table = u32(self.data, 12), u32(self.data, 16)
            if count < len(self.section_names) or table + count * 8 > len(self.data):
                raise ValueError('REL section map mismatch')
            for index in range(len(self.section_names), count):
                if u32(self.data, table + 8 * index) or u32(self.data, table + 8 * index + 4):
                    raise ValueError('Unmapped nonempty REL section')
                self.section_names.append(f'unused_{index}')
            for index, section in enumerate(self.section_names):
                offset, size = u32(self.data, table + 8 * index) & ~1, u32(self.data, table + 8 * index + 4)
                self.sections[section] = (offset or None, 0, size)
        else:
            self.id = 0
            self.dol_sections = []
            for index in range(18):
                if index < 7:
                    offset, address, size = u32(self.data, 4 * index), u32(self.data, 0x48 + 4 * index), u32(self.data, 0x90 + 4 * index)
                else:
                    i = index - 7
                    offset, address, size = u32(self.data, 0x1C + 4 * i), u32(self.data, 0x64 + 4 * i), u32(self.data, 0xAC + 4 * i)
                if size: self.dol_sections.append((offset, address, size))
        splits = parse_splits(root / config['splits'])
        self.symbols, self.by_section = defaultdict(list), defaultdict(list)
        for line in (root / config['symbols']).read_text().splitlines():
            match = SYMBOL_RE.match(line)
            if not match: continue
            name, section = match['name'], match['section']
            address, size = int(match['address'], 16), int(match['size'], 16)
            if not size: continue
            owners = {owner for lo, hi, owner in splits.get(section, []) if lo <= address < hi}
            symbol = Symbol(module, name, section, address, size, self.offset(section, address, size),
                            next(iter(owners)) if len(owners) == 1 else '', 'scope:global' in line)
            self.symbols[name].append(symbol)
            self.by_section[section].append(symbol)
        self.target_index = {}
        for section, symbols in self.by_section.items():
            values = sorted(symbols, key=lambda s: (s.address, s.size, s.name))
            self.target_index[section] = ([s.address for s in values], values)
        if module == 'static':
            values = sorted((s for values in self.by_section.values() for s in values), key=lambda s: (s.address, s.size, s.name))
            self.target_index['absolute'] = ([s.address for s in values], values)
        self.relocations = defaultdict(list)
        if module != 'static': self.read_relocations()

    def offset(self, section, address, size):
        if self.module == 'static':
            for offset, va, span in self.dol_sections:
                if va <= address and address - va <= span and size <= span - (address - va):
                    return offset + address - va
        elif section in self.sections:
            offset, _, span = self.sections[section]
            if offset is not None and address <= span and size <= span - address:
                return offset + address
        return None

    def read_relocations(self):
        table, size = u32(self.data, 0x28), u32(self.data, 0x2C)
        if size % 8 or table + size > len(self.data): raise ValueError('REL import bounds')
        for at in range(table, table + size, 8):
            target, position = u32(self.data, at), u32(self.data, at + 4)
            source_section, source_offset = None, 0
            while True:
                if position + 8 > len(self.data): raise ValueError('Truncated REL relocations')
                delta, kind, target_section, addend = struct.unpack_from('>HBBI', self.data, position)
                position += 8
                source_offset += delta
                if kind == 202:
                    if target_section >= len(self.section_names): raise ValueError('Invalid REL source section')
                    source_section = self.section_names[target_section]
                    source_offset = 0
                elif kind == 203:
                    break
                elif kind in (0, 201):
                    pass
                else:
                    if source_section is None or source_offset >= self.sections[source_section][2]:
                        raise ValueError('REL relocation outside source section')
                    self.relocations[source_section].append((source_offset, kind, target, target_section, addend))
        for values in self.relocations.values(): values.sort()


class Originals:
    def __init__(self, root, version, original):
        config = yaml.safe_load((root / 'config' / version / 'config.yml').read_text())
        configs = [('static', config)] + [(Path(x['object']).name.split('.')[0], x) for x in config['modules']]
        self.images = {name: Image(root, original, name, item) for name, item in configs}
        self.ids = {image.id: image for image in self.images.values()}
        self.symbols = defaultdict(list)
        for image in self.images.values():
            for name, values in image.symbols.items(): self.symbols[name].extend(values)

    def target(self, module_id, section_index, address, common):
        image = self.ids[module_id]
        if module_id == 0:
            section = 'absolute'
        else:
            if section_index >= len(image.section_names): raise ValueError('Invalid target section')
            section = image.section_names[section_index]
        if section not in image.target_index: raise ValueError('Target section has no symbols')
        addresses, symbols = image.target_index[section]
        end = bisect_right(addresses, address)
        # Named object/function ranges can overlap. Prefer the smallest exact
        # named range; never invent a symbol from a section-relative offset.
        candidates = [symbol for symbol in symbols[max(0, end - 20):end]
                      if symbol.address <= address < symbol.address + symbol.size and symbol.name in common]
        if not candidates: raise ValueError(f'Unresolved relocation target {image.module}/{section}+{address:X}')
        candidate = min(candidates, key=lambda s: (s.size, address - s.address, s.name))
        return candidate.name, address - candidate.address

    def canonical(self, symbol, common):
        if symbol.offset is None: raise ValueError('Symbol is not backed by original bytes')
        image = self.images[symbol.module]
        data = bytearray(image.data[symbol.offset:symbol.offset + symbol.size])
        if len(data) != symbol.size: raise ValueError('Symbol outside original image')
        relocations = []
        for offset, kind, module, section, address in image.relocations.get(symbol.section, []):
            if offset < symbol.address: continue
            if offset >= symbol.address + symbol.size: break
            if kind != 1 or offset + 4 > symbol.address + symbol.size:
                raise ValueError(f'Unsupported non-ADDR32 data relocation {kind}')
            relative = offset - symbol.address
            name, addend = self.target(module, section, address, common)
            data[relative:relative + 4] = bytes(4)
            relocations.append((relative, kind, name, addend))
        return bytes(data), relocations


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--usa-source', type=Path, required=True)
    parser.add_argument('--usa-originals', type=Path, required=True)
    parser.add_argument('--jp-originals', type=Path, required=True)
    parser.add_argument('--missing', type=Path, default=ROOT / '.runtime/undefined7-original-data.json')
    parser.add_argument('--report', type=Path, default=ROOT / '.runtime/jp-usa-rel-comparison.json')
    args = parser.parse_args()
    jp = Originals(ROOT, 'GAEJ01_01', args.jp_originals)
    usa = Originals(args.usa_source, 'GAFE01_00', args.usa_originals)
    common = {name for name in jp.symbols.keys() & usa.symbols.keys()
              if len(jp.symbols[name]) == 1 and len(usa.symbols[name]) == 1 and not name.startswith(('@', '.'))}
    selected = [row for row in json.loads(args.missing.read_text())['symbols']
                if row['module'] in ('foresti', 'foresto')]
    rows, counts = [], Counter()
    for row in selected:
        symbol, = [s for s in jp.symbols[row['name']] if s.module == row['module']]
        result = {'name': symbol.name, 'jp_module': symbol.module, 'jp_size': symbol.size}
        options = usa.symbols.get(symbol.name, [])
        if not options:
            result['status'] = 'usa_symbol_absent'
        elif len(options) != 1:
            result['status'] = 'usa_symbol_ambiguous'
        else:
            original, = options
            result.update({'usa_owner': original.owner, 'usa_size': original.size})
            if symbol.size != original.size:
                result['status'] = 'size_mismatch'
            else:
                try:
                    left, right = jp.canonical(symbol, common), usa.canonical(original, common)
                    if left == right:
                        result['status'] = 'exact_normalized_match'
                        result['canonical_sha256'] = hashlib.sha256(left[0] + json.dumps(left[1]).encode()).hexdigest()
                        result['relocations'] = left[1]
                    else:
                        result['status'] = 'relocation_mismatch' if left[0] == right[0] else 'data_mismatch'
                        result['jp_relocations'], result['usa_relocations'] = left[1], right[1]
                except ValueError as error:
                    result['status'], result['reason'] = 'normalization_unresolved', str(error)
        counts[result['status']] += 1
        rows.append(result)
    report = {'versions': ['GAEJ01_01', 'GAFE01_00'], 'matching_rule': 'same symbol size; exact original bytes with ADDR32 slots zeroed; exact uniquely named target + addend',
              'counts': dict(counts), 'common_unique_symbol_names': len(common), 'symbols': rows}
    args.report.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report['counts'], indent=2))


if __name__ == '__main__': main()
