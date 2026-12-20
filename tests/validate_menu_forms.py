#!/usr/bin/env python3
"""Static validation of NCAD's Designer-authored menus and their icon resources."""
from pathlib import Path
import re
import struct
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
QRC = ROOT / "resources/menu_icons.qrc"
assets = {}
for section in ET.parse(QRC).getroot().findall("qresource"):
    for entry in section.findall("file"):
        file = QRC.parent / entry.text
        assert file.is_file(), file
        data = file.read_bytes()
        assert data[:8] == b"\x89PNG\r\n\x1a\n", file
        assert struct.unpack(">II", data[16:24]) == (64, 64), file
        assets[":" + section.get("prefix") + "/" + entry.get("alias")] = file

forms = {
    "src/ui/topbar/TopBarWidget.ui": 6,
    "src/ui/bottombar/ViewportNavBar.ui": 6,
    "src/ui/ribbon/RibbonWidget.ui": 1,
    "src/ui/ribbon/RibbonCustomizeMenu.ui": 4,
    "src/ui/icons/MenuIconCatalog.ui": 0,
}
all_actions = 0
for relative, menu_count in forms.items():
    path = ROOT / relative
    form = ET.parse(path).getroot()
    assert len(form.findall(".//widget[@class='QMenu']")) == menu_count, path
    actions = form.findall(".//action")
    widgets = form.findall(".//widget")
    names = {x.get("name") for x in actions + widgets}
    assert len(names) == len(actions) + len(widgets), path
    for ref in form.findall(".//addaction"):
        assert ref.get("name") == "separator" or ref.get("name") in names, (path, ref.attrib)
    for action in actions:
        assert action.find("./property[@name='iconVisibleInMenu']/bool").text == "true", action.attrib
        icon = action.find("./property[@name='icon']/iconset")
        assert icon is not None, (path, action.attrib)
        assert (path.parent / icon.get("resource")).resolve() == QRC.resolve(), icon.attrib
        assert icon.findtext("normaloff") in assets, icon.findtext("normaloff")
    for icon in form.findall(".//widget[@class='QMenu']/property[@name='icon']/iconset"):
        assert icon.findtext("normaloff") in assets, icon.findtext("normaloff")
    all_actions += len(actions)
    print(f"{relative}: {len(actions)} actions, {menu_count} menus")

catalog = ET.parse(ROOT / "src/ui/icons/MenuIconCatalog.ui").getroot()
catalog_keys = {a.get("name").removeprefix("icon_") for a in catalog.findall(".//action")}
assert catalog_keys == {p.stem for p in assets.values()}
for path in ROOT.glob("**/*.ui"):
    ET.parse(path)
for relative in ["src/ui/ribbon/RibbonWidget.cpp", "src/ui/icons/MenuIcons.cpp"]:
    code = (ROOT / relative).read_text()
    for key in re.findall(r'menu_icons::iconFor\(QStringLiteral\("([^"]+)"\)\)', code):
        assert key in catalog_keys, key
assert "resources/menu_icons.qrc" in (ROOT / "CMakeLists.txt").read_text()
print(f"PASS: {len(assets)} PNGs, {all_actions} action declarations and all .ui XML files validated.")
