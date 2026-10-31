#!/usr/bin/env python3
"""List upstream compilation units without executing its build configuration."""
import argparse
import ast
from pathlib import Path


def configured_sources(root):
    tree = ast.parse((root / 'configure.py').read_text(encoding='utf-8'))
    result = set()
    for node in ast.walk(tree):
        if (isinstance(node, ast.Call) and isinstance(node.func, ast.Name)
                and node.func.id == 'Object' and len(node.args) >= 2
                and isinstance(node.args[1], ast.Constant)
                and isinstance(node.args[1].value, str)):
            result.add(root / 'src' / node.args[1].value)
    return sorted(result)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--data-only', action='store_true')
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[2]
    paths = configured_sources(root)
    if args.data_only:
        paths = [p for p in paths if p.is_relative_to(root / 'src/data')]
    print(';'.join(str(p) for p in paths if p.is_file()))
