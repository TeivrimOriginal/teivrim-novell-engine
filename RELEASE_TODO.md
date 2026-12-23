# Release TODO

## Critical Bugs
- [x] Fix: objects added via context menu use wrong coordinates (ctxMenu.mx/my)
- [x] Fix: asset drop overlaps with object selection (check existing first)
- [x] Fix: panel click dispatch order (rect vs contentRect)
- [x] Fix: HandleEvents called before Layout (panels had zero size)
- [x] Fix: dragSplitter never reset (stuck on forever)

## Editor Features
- [x] Add "Add Object" button in Hierarchy panel ([R][E][T][+])
- [x] Make top menu File > Import Assets open file dialog
- [x] Proper drag-and-drop from Asset Browser (selectedAsset + click-to-place)
- [x] Undo/Redo system (Ctrl+Z / Ctrl+Y, snapshot stacks)
- [x] Save/Load project scenes (File > Save/Open, project.vne)
- [x] Multiple selection in Hierarchy (Ctrl+click)

## Scene Panel
- [x] Proper ellipse rendering (raster ellipse via horizontal strips)
- [x] Image/sprite rendering from file
- [x] Snap-to-grid option (Shift+drag, [ / ] adjusts size)
- [x] Pan with left-click drag on empty space

## Inspector
- [x] Color picker for objects (RGB fields in Inspector)
- [x] Add/remove components (Inspector: [+Text]/[-Text], [+Sprite]/[-Sprite], click Vis to toggle)

## Script Panel
- [x] Script saving/loading (part of Save/Load project.vne)
- [x] Script line editing (inline text edit)
- [x] Character/sprite/background picker per line ([BG]/[Spr] buttons open image dialog; used in preview)

## Asset Browser
- [x] Folder navigation (subdirectories)
- [x] Image preview thumbnails
- [x] Delete/rename assets
- [x] File drag from Explorer into window

## Stability & Debug
- [x] Debug overlay (F1 toggles bounds/coords/stats/todo)
- [x] Memory leak check (GDI objects released; DC deleted before bitmap; Gdiplus token guarded)
- [x] Handle window resize properly (WM_SIZE rebuilds backbuffer, skips minimized)
- [x] Crash on missing assets/Images folder (created on demand, fs errors handled via error_code)

## Release
- [x] Installer/packaged build (package.bat → dist\NovellEngine + NovellEngine-v0.1.3.zip, portable run.bat)
- [x] Clean up old/unused source files (MainPanel/Interface/Scene/RenderImg/parserImg/Asset/Data/GLFWGraphics, EngineCore.hpp, GLFWGraphics.hpp)
- [x] Build script (build.bat, relative paths — builds in-repo)
- [x] README with controls
