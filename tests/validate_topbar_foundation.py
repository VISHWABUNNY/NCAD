"""Source/form registration checks. Native functionality must be verified with CTest."""
from pathlib import Path
import re
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
def source(p): return (ROOT / p).read_text(encoding="utf-8-sig")
def xml(p): return ET.fromstring(source(p))
form_path = "src/ui/topbar/TopBarWidget.ui"
form = xml(form_path)
names = {n.get("name") for n in form.iter() if n.tag in {"widget", "layout", "action"}}
actions = {n.get("name"): n for n in form.findall(".//action")}
for reference in form.findall(".//addaction"):
    assert reference.get("name") in names | {"separator"}, reference.attrib
for name in ("actionRecentEmpty", "actionClearRecent", "actionUndo", "actionRedo",
             "actionBackup", "actionActivity", "actionNotificationHistory", "actionClearNotifications",
             "actionHome", "actionHelp"):
    assert name in actions and actions[name].find("property[@name='icon']") is not None, name
for name in ("actionRepeat", "actionFinish", "actionSwitch"):
    assert actions[name].findtext("property[@name='enabled']/bool") == "false", name
for menu, child in (("fileMenu", "recentMenu"), ("jobsMenu", "actionActivity"),
                    ("notificationsMenu", "actionClearNotifications")):
    node = form.find(f".//widget[@name='{menu}']")
    assert node is not None and any(a.get("name") == child for a in node.findall("addaction"))
for member in re.findall(r"\bui->(\w+)", source("src/ui/topbar/TopBarWidget.cpp")):
    assert member == "setupUi" or member in names, member
cmake = source("CMakeLists.txt")
for path in ("src/ui/dialogs/HeaderSettingsDialog.ui", "src/ui/dialogs/HeaderCommandDialog.ui",
             "src/ui/dialogs/HeaderTextDialog.ui", "src/ui/dialogs/LocalBackupDialog.ui",
             "src/ui/topbar/DocumentTabBar.ui", "src/ui/topbar/DocumentTabItem.ui"):
    assert xml(path).tag == "ui" and path in cmake, path
icons = ROOT / "resources/menu_icons.qrc"
if icons.exists():
    aliases = {n.get("alias") for n in ET.parse(icons).getroot().findall(".//file")}
    for n in form.findall(".//normaloff"):
        if n.text and n.text.startswith(":/menu-icons/"):
            assert n.text.split("/")[-1] in aliases, n.text
for path in ("src/services/LocalHeaderService.cpp", "tests/topbar_foundation.cpp"):
    assert path in cmake and (ROOT / path).exists(), path
assert "cancelActiveCommand" in source("src/controllers/ViewportController.cpp")
assert "backupDocument" in source("src/backend/occt/OcctBackend.cpp")
assert "savedRevision" in source("src/backend/occt/OcctBackend.cpp")
assert "m_local.backupAll" in source("src/controllers/HeaderController.cpp")
assert "NCAD_BUILD_HEADER_TESTS" in cmake
print("PASS: top-bar menu/action wiring, icons, Designer forms, local services and native test registration (source checks only).")
