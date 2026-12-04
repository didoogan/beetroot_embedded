#!/usr/bin/env python3
"""Fix the ESP32 IntelliSense error 'cannot open source file "mach-o/getsect.h"'.

VS Code's C/C++ extension treats ESP32 code as macOS code, so ESP-IDF headers try to
include macOS-only files. This script:
  1. writes ~/.platformio/intellisense_fix.h, which undefines __APPLE__/__MACH__ for
     IntelliSense only (the real compiler never sees it);
  2. patches PlatformIO's VS Code template so every generated c_cpp_properties.json
     force-includes that header and has no empty "" in compilerArgs;
  3. applies the same fix to existing projects next to this script.

Safe to run repeatedly. A launchd agent (com.doogan.fix-intellisense) runs it at login and
every 5 minutes, which re-applies the template patch after PlatformIO updates.
Restore the original template with: --restore-template
"""

import re
import shutil
import sys
from pathlib import Path

PIO_HOME = Path.home() / ".platformio"
FIX_HEADER_PATH = PIO_HOME / "intellisense_fix.h"
FIX_HEADER = """\
// Editor-only: stops IntelliSense from treating ESP32 code as macOS code.
#ifdef __INTELLISENSE__
#undef __APPLE__
#undef __MACH__
#endif
"""
MARKER = "intellisense_fix.h"

TEMPLATE_TAIL = f"""\
            "forcedInclude": [
% for include in forced_includes or []:
                "{{{{ include }}}}",
% end
                "{FIX_HEADER_PATH}"
            ],
            "compilerPath": "{{{{ cc_path }}}}",
            "compilerArgs": [
% compiler_args = filter_args(cc_flags, ["-m", "-i", "@"], ["-include", "-imacros"])
% for index, flag in enumerate(compiler_args):
                "{{{{ flag }}}}"{{{{ "," if index < len(compiler_args) - 1 else "" }}}}
% end
            ]
"""


def write_if_changed(path: Path, text: str) -> bool:
    if path.exists() and path.read_text() == text:
        return False
    path.write_text(text)
    return True


def find_templates() -> list[Path]:
    return list(
        (PIO_HOME / "penv").glob(
            "lib/python*/site-packages/platformio/project/integration/tpls/vscode/.vscode/"
            "c_cpp_properties.json.tpl"
        )
    )


def patch_template(template: Path) -> str:
    text = template.read_text()
    if MARKER in text:
        return "already patched"

    pattern = re.compile(
        r'^% if forced_includes:\n.*?^\s*"compilerArgs": \[\n.*?^\s*""\n\s*\]\n',
        re.MULTILINE | re.DOTALL,
    )
    if not pattern.search(text):
        return "failed (template layout changed; fix not applied)"

    backup = template.with_name(template.name + ".orig")
    if not backup.exists():
        shutil.copy2(template, backup)
    template.write_text(pattern.sub(lambda _: TEMPLATE_TAIL, text, count=1))
    return "patched"


def restore_templates() -> None:
    for template in find_templates():
        backup = template.with_name(template.name + ".orig")
        if backup.exists():
            shutil.copy2(backup, template)
            print(f"restored {template}")


def fix_project(project: Path) -> str:
    props_file = project / ".vscode" / "c_cpp_properties.json"
    if not props_file.exists():
        return "skipped (open it in VS Code first)"

    text = props_file.read_text()
    original = text

    text = re.sub(r',\s*""(\s*\])', r"\1", text)

    if MARKER not in text:
        text, count = re.subn(
            r'^(\s*)"compilerPath":',
            lambda m: f'{m.group(1)}"forcedInclude": ["{FIX_HEADER_PATH}"],\n{m.group(0)}',
            text,
            count=1,
            flags=re.MULTILINE,
        )
        if count == 0:
            return "failed (no compilerPath found)"

    if text == original:
        return "already fixed"
    props_file.write_text(text)
    return "fixed"


def main() -> None:
    if "--restore-template" in sys.argv:
        restore_templates()
        return

    PIO_HOME.mkdir(exist_ok=True)
    write_if_changed(FIX_HEADER_PATH, FIX_HEADER)

    for template in find_templates():
        print(f"PlatformIO template: {patch_template(template)}")

    if "--template-only" in sys.argv:
        return

    root = Path(__file__).resolve().parent
    for project in sorted(p.parent for p in root.glob("*/platformio.ini")):
        print(f"{project.name}: {fix_project(project)}")


if __name__ == "__main__":
    main()
