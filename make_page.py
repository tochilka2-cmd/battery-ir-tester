#!/usr/bin/env python3
"""web/index.html -> battery_ir_tester/page.h (PROGMEM-строка для прошивки)."""
from pathlib import Path

root = Path(__file__).resolve().parent
html = (root / "web" / "index.html").read_text(encoding="utf-8")
assert ')PAGE"' not in html, "в странице встретился разделитель )PAGE\""
out = root / "battery_ir_tester" / "page.h"
out.write_text(
    "// Создано make_page.py из web/index.html — не править вручную\n"
    "#pragma once\n#include <pgmspace.h>\n"
    f'static const char PAGE_HTML[] PROGMEM = R"PAGE({html})PAGE";\n',
    encoding="utf-8",
)
print(f"{out.relative_to(root)}: {len(html.encode('utf-8'))} байт")
