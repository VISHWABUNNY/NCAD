"""Source-only regression checks for the NCAD composited OCCT viewport."""
from pathlib import Path
import xml.etree.ElementTree as ET

root = Path(__file__).resolve().parents[1]
canvas = (root / "src/ui/ViewportCanvasWidget.cpp").read_text(encoding="utf-8")
header = (root / "src/ui/ViewportCanvasWidget.h").read_text(encoding="utf-8")
cmake = (root / "CMakeLists.txt").read_text(encoding="utf-8")
gl_state = (root / "src/ui/ViewportGlState.cpp").read_text(encoding="utf-8")
assert "public QOpenGLWidget" in header
assert "Qt::OpenGLWidgets" in cmake
for old in ("WA_NativeWindow", "WA_PaintOnScreen", "WA_NoSystemBackground", "paintEngine()"):
    assert old not in canvas and old not in header, old
for required in ("buffersNoSwap = true", "SetImmediateUpdate(false)",
                 "defaultFramebufferObject()", "InitWrapper(v.gl)",
                 "SetDefaultFrameBuffer(v.target)", "FlushViewEvents",
                 "aboutToBeDestroyed", "GL_UNPACK_ALIGNMENT"):
    assert required in canvas + gl_state, required
assert "->Redraw()" not in canvas, "Native redraw outside Qt's paintGL()"

ui = ET.parse(root / "mainwindow.ui").getroot()
host = ui.find(".//widget[@name='viewportHost']")
assert host is not None
for name in ("canvas", "timeline", "browser", "properties", "viewHomeButton",
             "navBar", "commentsBar"):
    assert host.find(f"widget[@name='{name}']") is not None, name
assert host.find("widget[@name='canvas']").find("widget[@name='timeline']") is None

for file, scroll, body in (
    ("src/ui/palette/FloatingPalette.ui", "paletteScroll", "paletteBody"),
    ("src/ui/browser/BrowserWidget.ui", "rowsScroll", "rowsHost"),
):
    form = ET.parse(root / file).getroot()
    element = form.find(f".//widget[@name='{scroll}']")
    assert element is not None and element.attrib["class"] == "QScrollArea"
    assert element.find(f"widget[@name='{body}']") is not None

print("PASS: composited OCCT viewport, sibling overlays, scrollable forms, and Qt render lifecycle registered (source-only).")
