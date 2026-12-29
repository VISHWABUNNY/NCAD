"""Check NCAD's two-color Designer theme without requiring Qt or OCCT."""
from pathlib import Path
import re
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
ALLOWED_HEX = {"#020300", "#d2d0d1"}
ALLOWED_RGB = {(2, 3, 0), (210, 208, 209)}

forms = sorted(p for p in ROOT.rglob("*.ui")
               if not any(part.startswith(("build", ".git")) for part in p.relative_to(ROOT).parts))
assert forms, "No Qt Designer forms found"
for path in forms:
    root = ET.parse(path).getroot()
    for prop in root.findall(".//property[@name='styleSheet']"):
        css = "".join(prop.itertext())
        for color in re.findall(r"#[0-9a-fA-F]{6}\b", css):
            assert color.lower() in ALLOWED_HEX, (path, color)
        for match in re.finditer(r"rgba?\(\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)(?:\s*,\s*\d+)?\s*\)", css):
            assert tuple(map(int, match.groups())) in ALLOWED_RGB, (path, match.group())
    for color in root.findall(".//color"):
        channels = tuple(int(color.findtext(channel)) for channel in ("red", "green", "blue"))
        assert channels in ALLOWED_RGB, (path, channels)

resources = set()
for qrc in (ROOT / "resources").glob("*.qrc"):
    for entry in ET.parse(qrc).getroot().iter("file"):
        asset = (qrc.parent / (entry.text or "")).resolve()
        assert asset.is_file(), asset
        resources.add(asset)

palette = (ROOT / "src/ui/ThemePalette.h").read_text(encoding="utf-8")
assert "QColor(2, 3, 0)" in palette
assert "QColor(210, 208, 209, alpha)" in palette
print(f"PASS: {len(forms)} Designer forms and {len(resources)} QRC references use the NCAD theme/resource structure.")
