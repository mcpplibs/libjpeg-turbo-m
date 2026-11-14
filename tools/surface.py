#!/usr/bin/env python3
"""The public names of upstream/libjpeg-turbo/src/turbojpeg.h, as the module exports them.

`surface()` reads the header: the enumerations and their enumerators, the
structures and the handle, the functions, and what a module cannot export as
it stands — the constants the header defines with internal linkage (`static
const`) and its macros. Those are adapted under their own names in
`mcpplibs::mwrap::libjpeg_turbo`, with the values the header gives them.
`python3 tools/surface.py --write` writes src/libjpeg_turbo.cppm.
"""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / 'upstream/libjpeg-turbo/src/turbojpeg.h'
MODULE = ROOT / 'src/libjpeg_turbo.cppm'
# Macros that are the header's own machinery, not part of what it offers.
MACHINERY = {'__TURBOJPEG_H__', 'DLLEXPORT', 'DLLCALL'}
# Macros that take arguments, as the functions they are adapted to (checked against the header's text below).
CALLED = {
    'TJSCALED': ('(dimension, scalingFactor)',
                 'constexpr int TJSCALED(int dimension, tjscalingfactor scalingFactor) {\n'
                 '    return (dimension * scalingFactor.num + scalingFactor.denom - 1) / scalingFactor.denom;\n}'),
    'tj3Init': ('(initType)', 'inline tjhandle tj3Init(int initType) { return ::tj3InitVersion(initType, TURBOJPEG_VERSION_NUMBER); }'),
    'TJPAD': ('(width)', 'constexpr int TJPAD(int width) { return (width + 3) & (~3); }'),
}


def plain(text: str) -> str:
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    text = text.replace('\\\n', ' ')
    # What only documentation tools are shown is not declared.
    return re.sub(r'#ifdef __DOXYGEN__.*?#else', '', text, flags=re.S)


def surface():
    text = plain(HEADER.read_text(encoding='utf-8'))
    enums, enumerators = [], []
    for name, body in re.findall(r'^enum\s+(\w+)\s*\{(.*?)\}\s*;', text, flags=re.S | re.M):
        enums.append(name)
        enumerators += re.findall(r'^\s*(\w+)\s*(?:=[^,]*)?,?\s*$', body, flags=re.M)
    types = re.findall(r'^\}\s*(\w+)\s*;', text, flags=re.M) + re.findall(r'^typedef\s+[^;{}()]*?\b(\w+)\s*;', text, flags=re.M)
    functions = re.findall(r'^DLLEXPORT\s+[^;(]*?\b(\w+)\s*\(', text, flags=re.M)
    tables = re.findall(r'^static\s+const\s+int\s+(\w+)\[(\w+)\]\s*=\s*\{([^}]*)\}\s*;', text, flags=re.M)
    values = re.findall(r'^static\s+const\s+(tj\w+)\s+(\w+)\s*=\s*(\{[^}]*\})\s*;', text, flags=re.M)
    constants, called = {}, []
    for name, arguments, value in re.findall(r'^#define\s+(\w+)(\([^)]*\))?[ \t]*(.*)$', text, flags=re.M):
        if name in MACHINERY:
            continue
        if arguments:
            assert name in CALLED and CALLED[name][0] == arguments, (name, arguments)
            called.append(name)
        else:
            constants[name] = value.strip()
    assert sorted(called) == sorted(CALLED), called
    # A constant named by another's value is written before it.
    ordered = []

    def place(name):
        if name in ordered:
            return
        for other in re.findall(r'\b[A-Za-z_]\w*\b', constants[name]):
            if other in constants:
                place(other)
        ordered.append(name)

    for name in constants:
        place(name)
    return {'enums': enums, 'enumerators': enumerators, 'types': types, 'functions': functions,
            'tables': [(name, size, ' '.join(body.split())) for name, size, body in tables],
            'values': values, 'constants': [(name, constants[name]) for name in ordered], 'called': called}


def module_text() -> str:
    found = surface()
    adapted = [name for name, _ in found['constants']] + [name for name, _, _ in found['tables']] + [name for _, name, _ in found['values']] + found['called']
    out = ['// mcpplibs.mwrap.libjpeg_turbo — libjpeg-turbo\'s TurboJPEG API (<turbojpeg.h>) as a C++ module.',
           '// Every exported global is the upstream name, unchanged. What the header gives as a macro or as a',
           '// constant with internal linkage cannot be exported as it stands; each is adapted under its own',
           '// name in mcpplibs::mwrap::libjpeg_turbo, with the header\'s value.',
           '// Written by tools/surface.py from the header (tools/check_exports.py holds the two together).',
           'module;', '#include <turbojpeg.h>', '',
           '// The macros adapted below, out of the way of the names they are adapted under.']
    out += [f'#undef {name}' for name in adapted if name not in {table for table, _, _ in found['tables']} and name not in {value for _, value, _ in found['values']}]
    out += ['', 'export module mcpplibs.mwrap.libjpeg_turbo;', '', '// enumerations']
    out += [f'export using ::{name};' for name in found['enums']]
    out += ['', '// enumerators']
    out += [f'export using ::{name};' for name in found['enumerators']]
    out += ['', '// structures and the handle']
    out += [f'export using ::{name};' for name in found['types']]
    out += ['', '// functions']
    out += [f'export using ::{name};' for name in found['functions']]
    out += ['', 'export namespace mcpplibs::mwrap::libjpeg_turbo {', '', '// the header\'s constant macros']
    out += [f'inline constexpr int {name} = {value};' for name, value in found['constants']]
    out += ['', '// the header\'s tables (static const there)']
    out += [f'inline constexpr int {name}[{size}] = {{ {body} }};' for name, size, body in found['tables']]
    out += [f'inline constexpr {kind} {name} = {value};' for kind, name, value in found['values']]
    out += ['', '// the header\'s macros that take arguments']
    out += [CALLED[name][1] for name in found['called']]
    out += ['', '}  // namespace mcpplibs::mwrap::libjpeg_turbo']
    return '\n'.join(out) + '\n'


if __name__ == '__main__':
    if '--write' in sys.argv:
        MODULE.parent.mkdir(exist_ok=True)
        MODULE.write_text(module_text(), encoding='utf-8', newline='\n')
    found = surface()
    print(', '.join(f'{len(found[key])} {key}' for key in found))
