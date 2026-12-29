# NCAD — local top-bar foundation

The existing dark theme, colored resource icons, and top-bar layout are retained.
All fixed menu actions, dialog layouts, tab structure, and styling are in Designer
forms. C++ owns runtime menu entries, connections, document state and file IO.

## Implemented flows

| Control | Behavior |
| --- | --- |
| Home | Show Home without closing documents. |
| Browser | Toggle the workspace browser; disabled on Home, where the browser is not available. Preference persists across restarts. |
| File | New, Open, Open Recent, Import, Save, Save As, Export, Close, Command Search and Recompute Geometry. |
| New tab / document tabs | Create new design, activate existing designs, close with Save/Discard/Cancel, scroll overflow with arrows. |
| Save | Native .ncad persistence, overwrite confirmation for Save As, dirty state tracked against saved revision. |
| Undo / Redo | Per-document named snapshot transactions, multi-step menu history and keyboard shortcuts. |
| Local backup | Save immutable-in-practice copies in a new uniquely named batch folder, including unsaved documents. Restore with Open. No source file, active tab, or dirty marker is modified. |
| File activity | Real completed/failed file operations and timings, stored locally. |
| Notifications | Local file-operation outcomes with a view and clear action. |
| Help | About and keyboard shortcut list. |
| Local profile | Editable local name and avatar initials; no login, passwords, or network calls. |
| Preferences | Default units for new projects, backup folder, browser visibility. Stored via QSettings. |

Import/export delegates to the existing OCCT translators. STEP/STP, IGES/IGS,
STL, OBJ, BREP, and supported ASCII DXF are available; mesh-to-STEP/IGES
reconstruction, full DXF compatibility, and F3D import are not implemented.
Convert F3D to STEP in Fusion. TXT is deliberately omitted.

Recompute rebuilds existing body transforms and validates geometry presence. It
does **not** regenerate a parametric feature tree. Cancel Active Command dismisses the active preview and returns to selection.
Repeat Last Command, Finish Active Edit, and Switch Active Component remain disabled
until the relevant modeling/assembly backends are implemented. Command Search
lists enabled application actions rather than falsely executing unimplemented
CAD commands. The Browser toggle is workspace-only. File operations (including
backup) are synchronous on the GUI thread for this foundation; the clock menu
reports their actual results rather than simulating background tasks.

## Verification

From the source root:
```powershell
python tests/validate_topbar_foundation.py
```

For native verification in Qt Creator, select the MSVC 64-bit kit used by the
OCCT SDK. Add the CMake configuration entry `NCAD_BUILD_HEADER_TESTS:BOOL=ON`,
run CMake, build `NCAD_HeaderTests`, then run the CTest target. For example,
with the Qt/OCCT runtime DLL paths configured:

```powershell
ctest --test-dir "<your MSVC build directory>" --output-on-failure
```

The native test covers OCCT interchange round trips, native save, undo/redo
dirty-state revisions, backup and restore, independent open documents,
persistent settings and activity/notification history. It is optional so the
normal application build does not require the test target.

Manual acceptance in the running Windows application:
1. Start on Home. Create a design from +; check tab and title. Open a second design.
2. Import a STEP/BREP into a workspace and check its body in the viewport/browser.
3. Save, change material or transform, undo back to save (no asterisk), redo (asterisk).
4. Verify multi-step undo/redo menus and Ctrl+Z / Ctrl+Y.
5. Save As and export each supported format. Try corrupt input; the app must preserve existing documents.
6. Close a modified document; verify Save, Discard and Cancel. Close all tabs and return to Home.
7. In profile/preferences, change name, units and backup directory, restart, then create a design.
8. Back up several open documents, including dirty and untitled ones. Ensure originals and dirty markers remain unchanged; open backup .ncad files to restore.
9. Verify job history records success/failure, notifications can be cleared, recent files reopen, and all settings persist.
10. Search for a working application command; execute it. Verify the unimplemented modeling actions are disabled.
