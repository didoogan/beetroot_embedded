#!/usr/bin/env python3
"""Fix the ESP32 IntelliSense error 'cannot open source file "mach-o/getsect.h"'.

VS Code's C/C++ extension treats ESP32 code as macOS code, so ESP-IDF headers try to
include macOS-only files. For every PlatformIO project next to this script, this:
  1. writes .vscode/intellisense_fix.h, which undefines __APPLE__/__MACH__ for IntelliSense only;
  2. force-includes that header via c_cpp_properties.json;
  3. removes the empty "" PlatformIO adds to compilerArgs.

Re-run it after creating a project or after PlatformIO regenerates c_cpp_properties.json.
Safe to run repeatedly.
"""

import re
from pathlib import Path

FIX_HEADER = """\
// Editor-only: stops IntelliSense from treating ESP32 code as macOS code.
#ifdef __INTELLISENSE__
#undef __APPLE__
#undef __MACH__
#endif
"""


def fix_project(project: Path) -> str:
    vscode = project / ".vscode"
    props_file = vscode / "c_cpp_properties.json"
    if not props_file.exists():
        return "skipped (no .vscode/c_cpp_properties.json yet; open the project in VS Code first)"

    header = vscode / "intellisense_fix.h"
    header.write_text(FIX_HEADER)

    text = props_file.read_text()
    original = text

    text = re.sub(r',\s*""(\s*\])', r"\1", text)

    if "intellisense_fix.h" not in text:
        text, count = re.subn(
            r'^(\s*)"compilerPath":',
            lambda m: f'{m.group(1)}"forcedInclude": ["{header}"],\n{m.group(0)}',
            text,
            flags=re.MULTILINE,
        )
        if count == 0:
            return "failed (no compilerPath found in c_cpp_properties.json)"

    if text == original:
        return "already fixed"
    props_file.write_text(text)
    return "fixed"


def main() -> None:
    root = Path(__file__).resolve().parent
    projects = sorted(p.parent for p in root.glob("*/platformio.ini"))
    if not projects:
        print("No PlatformIO projects found.")
        return
    for project in projects:
        print(f"{project.name}: {fix_project(project)}")


if __name__ == "__main__":
    main()
