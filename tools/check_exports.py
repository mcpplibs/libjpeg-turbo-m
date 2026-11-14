#!/usr/bin/env python3
"""Audit the module surface against the public header.

src/libjpeg_turbo.cppm must be exactly what tools/surface.py writes from
upstream/libjpeg-turbo/src/turbojpeg.h, and nothing the header declares or
defines may be left out: every enumeration, enumerator, structure and function
is exported under its own name, and every macro and internal-linkage constant
is adapted in mcpplibs::mwrap::libjpeg_turbo (tests/header_mix_test.cpp
compares the adapted tables with the header's, element by element).
"""
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import surface  # noqa: E402


def main():
    assert surface.MODULE.read_text(encoding='utf-8') == surface.module_text(), 'src/libjpeg_turbo.cppm is not what tools/surface.py --write gives'
    found = surface.surface()
    text = surface.plain(surface.HEADER.read_text(encoding='utf-8'))
    module = surface.MODULE.read_text(encoding='utf-8')
    exported = set(re.findall(r'^export using ::(\w+);', module, flags=re.M))
    adapted = set(re.findall(r'^(?:inline )?constexpr [\w ]+? (\w+)(?:\[\w+\])?(?: =|\()', module, flags=re.M)) | set(re.findall(r'^inline tjhandle (\w+)\(', module, flags=re.M))
    # Every identifier the header introduces at file scope, found another way than surface.py finds them.
    declared = set(re.findall(r'\b(tj\w+|TJ\w+)\s*\(', re.sub(r'^#define.*$', '', text, flags=re.M)))
    declared = {name for name in declared if re.search(r'^DLLEXPORT[^;]*\b' + name + r'\s*\(', text, flags=re.M)}
    assert declared <= exported, sorted(declared - exported)
    defined = set(re.findall(r'^#define\s+(\w+)', text, flags=re.M)) - surface.MACHINERY
    assert defined <= adapted, sorted(defined - adapted)
    statics = set(re.findall(r'^static\s+const\s+\w+\s+(\w+)', text, flags=re.M))
    assert statics <= adapted, sorted(statics - adapted)
    enumerators = set()
    for body in re.findall(r'^enum\s+\w+\s*\{(.*?)\}\s*;', text, flags=re.S | re.M):
        enumerators |= set(re.findall(r'\b(TJ\w+)\b(?=\s*(?:=|,|$))', body, flags=re.M))
    assert enumerators <= exported, sorted(enumerators - exported)
    assert not exported & adapted
    print(f'{len(exported)} names exported ({len(found["enums"])} enumerations, {len(found["enumerators"])} enumerators, {len(found["types"])} types, {len(found["functions"])} functions), '
          f'{len(adapted)} adapted ({len(found["constants"])} constant macros, {len(found["tables"]) + len(found["values"])} internal-linkage constants, {len(found["called"])} macros with arguments)')


if __name__ == '__main__':
    main()
