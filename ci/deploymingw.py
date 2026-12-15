#! /usr/bin/env python3

# Gather a cross compiled executable, its Qt plugins and every DLL they load into a zipped folder.
# windeployqt only runs on a Windows host, and CMake runtime dependency sets look DLLs up by
# lowercased name from a Linux host, missing mixed case ones such as Qt6Core.dll.

import argparse
import re
import shutil
import subprocess
from pathlib import Path

# Plugins are loaded at runtime, scanning the executable cannot find them
QT_PLUGINS = [
    'platforms/qwindows.dll',
    'styles/qmodernwindowsstyle.dll',
    'imageformats/qsvg.dll',
    'iconengines/qsvgicon.dll',
]

# Virtual names the loader maps through the API set schema, they never exist as files
API_SET_PREFIXES = ('api-ms-', 'ext-ms-')


def imported_dlls(objdump: str, binary: Path) -> list[str]:
    output = subprocess.check_output([objdump, '-p', binary], text=True)
    return re.findall(r'DLL Name: (\S+)', output)


def available_dlls(dirs: list[Path]) -> dict[str, Path]:
    # DLL names are case insensitive, the file system is not; the first directory wins
    dlls = {}
    for directory in dirs:
        for dll in directory.glob('*.dll'):
            dlls.setdefault(dll.name.lower(), dll)
    return dlls


def is_system_dll(name: str, system_lib_dir: Path) -> bool:
    # Windows provides a DLL when mingw ships its import library
    return name.startswith(API_SET_PREFIXES) or (system_lib_dir / f'lib{Path(name).stem}.a').is_file()


def deploy(executable: Path, qt_dir: Path, search_dirs: list[Path], system_lib_dir: Path, objdump: str,
           output: Path):
    if output.exists():
        shutil.rmtree(output)
    output.mkdir(parents=True)

    pending = [Path(shutil.copy(executable, output))]
    for plugin in QT_PLUGINS:
        destination = output / plugin
        destination.parent.mkdir(exist_ok=True)
        pending.append(Path(shutil.copy(qt_dir / 'plugins' / plugin, destination)))

    dlls = available_dlls([qt_dir / 'bin', *search_dirs])
    visited = set()
    missing = {}
    while pending:
        binary = pending.pop()
        for name in imported_dlls(objdump, binary):
            key = name.lower()
            if key in visited:
                continue
            visited.add(key)

            if key in dlls:
                pending.append(Path(shutil.copy(dlls[key], output)))
            elif not is_system_dll(key, system_lib_dir):
                missing[name] = binary.name

    if missing:
        raise SystemExit('DLLs not found: ' + ', '.join(f'{name} (from {binary})' for name, binary in missing.items()))

    shutil.make_archive(str(output), 'zip', output.parent, output.name)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Package a mingw build of dxfplotter')
    parser.add_argument('--executable', type=Path, required=True)
    parser.add_argument('--qt-dir', type=Path, required=True, help='Target Qt prefix')
    parser.add_argument('--search-dir', type=Path, action='append', default=[],
                        help='Directory holding DLLs to deploy, repeatable')
    parser.add_argument('--system-lib-dir', type=Path, required=True, help='mingw import libraries directory')
    parser.add_argument('--objdump', default='llvm-objdump')
    parser.add_argument('--output', type=Path, required=True, help='Package folder, zipped next to itself')
    args = parser.parse_args()

    deploy(args.executable, args.qt_dir, args.search_dir, args.system_lib_dir, args.objdump, args.output)
