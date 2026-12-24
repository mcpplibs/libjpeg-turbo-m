#!/usr/bin/env python3
"""Vendors the files libjpeg-turbo's TurboJPEG static library is built from (WITH_SIMD off, system zlib and libspng) and records them."""
import hashlib, json, re, shutil, sys
from pathlib import Path

up, out, tarball = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
VERSION = '3.2.1'
cmake = (up / 'CMakeLists.txt').read_text()
block = cmake[cmake.index('set(JPEG_SOURCES src/jcapimin.c'):]
block = block[:block.index(')')]
compiled = re.findall(r'src/[\w/.-]+\.c', block)
compiled += ['src/jaricom.c', 'src/jcarith.c', 'src/jdarith.c']
turbo = cmake[cmake.index('src/turbojpeg.c src/transupp.c'):]
turbo = turbo[:turbo.index(')')]
compiled += re.findall(r'src/[\w/.-]+\.c', turbo)
seen, queue = set(), list(compiled)
while queue:
    rel = queue.pop()
    if rel in seen:
        continue
    seen.add(rel)
    here = (up / rel).parent
    for name in re.findall(r'^\s*#\s*include\s+"([^"]+)"', (up / rel).read_text(errors='replace'), flags=re.M):
        for base in (here, up / 'src'):
            found = (base / name)
            if found.is_file():
                queue.append(str(found.resolve().relative_to(up.resolve())))
                break
templates = ['src/jconfig.h.in', 'src/jconfigint.h.in', 'src/jversion.h.in', 'testimages/testorig.jpg']
documents = ['LICENSE.md', 'README.md', 'README.ijg', 'src/spng/LICENSE', 'src/spng/libpng-LICENSE.txt']
root = out / 'upstream/libjpeg-turbo'
if root.exists():
    shutil.rmtree(root)
def put(rel):
    (root / rel).parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(up / rel, root / rel)
    return {'path': f'upstream/libjpeg-turbo/{rel}', 'source': f'https://github.com/libjpeg-turbo/libjpeg-turbo/blob/{VERSION}/{rel}',
            'sha256': hashlib.sha256((up / rel).read_bytes()).hexdigest()}
record = {
    'upstream': f'https://github.com/libjpeg-turbo/libjpeg-turbo/releases/download/{VERSION}/libjpeg-turbo-{VERSION}.tar.gz',
    'upstream_sha256': hashlib.sha256(tarball.read_bytes()).hexdigest(),
    'pruning': "What upstream's TurboJPEG static library is built from with WITH_SIMD off, the system's zlib and compat.libspng: the libjpeg and TurboJPEG sources and their headers, the precision wrappers, the image-file readers and writers tj3LoadImage and tj3SaveImage use, and the header of the in-tree libspng, with the three templates the configuration headers under port/include are made from and one of upstream's test images. Not vendored: the SIMD extensions, the in-tree zlib, the in-tree spng.c (compat.libspng builds it), the command-line programs, the Java bindings, the tests and the other test images, the build system.",
    'documents': [put(rel) for rel in documents],
    'sources': [put(rel) for rel in sorted(seen) + templates],
    'compiled': sorted(compiled),
}
(out / 'upstream/documents.json').write_text(json.dumps(record, indent=2) + '\n')
print(len(seen), 'files,', len(compiled), 'compiled')
