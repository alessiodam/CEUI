import pathlib
import re
import sys

docs = pathlib.Path(__file__).resolve().parent
root = docs.parent
header = (root / "include" / "ui.h").read_text()
functions = set(re.findall(r"^[a-z][\w ]*?\**\b(ui_\w+)\(", header, re.M))
known = set(re.findall(r"\b(?:ui|UI)_\w+", header + (root / "include" / "ui_theme.h").read_text()))

headings = set()
for page in sorted((docs / "api").glob("*.md")):
    headings.update(re.findall(r"^#+ `(ui_\w+)`", page.read_text(), re.M))

problems = [f"function not in the API reference: {name}" for name in sorted(functions - headings)]
problems += [f"API reference names an unknown symbol: {name}" for name in sorted(headings - known)]
for line in problems:
    print(line)
print(f"{len(functions & headings)} of {len(functions)} functions documented")
sys.exit(1 if problems else 0)
