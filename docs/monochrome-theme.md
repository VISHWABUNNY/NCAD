# NCAD monochrome theme

- Main/base background: `#020300` (RGB 2, 3, 0).
- Foreground and primary actions: `#D2D0D1` (RGB 210, 208, 209).
- Hover, focus, selection and disabled states use opacity or interpolation of the same two colors. Model lighting, anti-aliasing and the JPEG splash may produce intermediate pixel values; no independent accent colors are intended.

Keep static layouts and their styles in Qt Designer `.ui` files. Existing object names, resources, command connections, and layout geometry are unchanged. The C++ fallback palette is defined in `src/ui/ThemePalette.h` and applied before creating widgets. The OCCT viewport, ViewCube, grid, model and highlighting, banner and timeline use the same palette. The icon and artwork files keep their existing filenames, dimensions and PNG transparency.

Qt uses its Fusion widget style to obtain a predictable application palette; Qt dialogs use that palette instead of the operating system native file-dialog style. OS-managed window chrome may still follow system settings.

Run `python tests/validate_theme.py` to validate the Designer color values and QRC asset references. Run the native Windows Qt/MSVC/OCCT build and visually inspect Home, Design, the toolbar, dropdowns, right-click menu, file dialogs, and 3D viewer before merging.
