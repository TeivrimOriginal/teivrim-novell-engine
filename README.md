# Novell Engine

Visual novel editor with timeline, script panel, hierarchy, scene editor, inspector, and asset browser.

## Controls

| Key | Action |
|-----|--------|
| F1 | Toggle debug overlay |
| F5 | Toggle preview mode |
| F11 | Fullscreen |
| Shift+drag | Snap-to-grid (20px) |
| Ctrl+S | Save project |
| Ctrl+O | Open project |
| Scroll wheel | Scroll panels / zoom scene |
| Right-click | Context menu (add objects) |
| Drag files from Explorer | Import assets |

Additional controls:
- `R` / `E` / `T` / `S` — add rectangle / ellipse / text / sprite
- `[` / `]` — decrease / increase snap size
- `Ctrl+Z` / `Ctrl+Y` — undo / redo
- `Del` — delete selected object
- Inspector: click `Vis` to toggle visibility; `[+Text]`/`[-Text]` and `[+Sprite]`/`[-Sprite]` add or remove components
- Script panel: `[BG]` / `[Spr]` buttons on a line pick background / sprite image

## Build

```bat
build.bat
```

Requires: MinGW g++ (14.2.0+), Windows SDK (gdi32, gdiplus, comctl32, comdlg32)

## Package

```bat
package.bat
```

Produces in `dist/`:
- `NovellEngine/` — portable folder with `run.bat`
- `NovellEngine-v0.1.3.zip` — portable archive
- `NovellEngine-Setup-0.1.3.exe` — NSIS installer (per-user, `%LOCALAPPDATA%\Programs\NovellEngine`)

NSIS is optional for packaging, required for the installer (`winget install NSIS.NSIS`).

## Build Status

Working features:
- Drag-and-drop from Windows Explorer
- Editor panels: Hierarchy, Scene, Inspector, Script, Asset Browser, Timeline
- Object lifespan with tick system
- Snap-to-grid while holding Shift
- Color picker in Inspector (RGB fields)
- Script line creation from hierarchy objects
- Save/Load project files (`projects/<name>/project.vne`, per project)
- Preview mode with dialogue playback per tick
- Packaging: portable folder/zip + NSIS installer (per-user)
