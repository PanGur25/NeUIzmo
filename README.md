<picture>
  <source media="(prefers-color-scheme: dark)" srcset="neuizmo-logo-dark.svg">
  <img alt="NeUIzmo" src="neuizmo-logo-light.svg" width="700">
</picture>

**English** · [Українська](README.uk.md)

A collection of [Neuklear](https://github.com/PanGur25/Neuklear) widgets for 3D manipulation and more, in the spirit
of [ImGuizmo](https://github.com/CedricGuillemet/ImGuizmo). Written in plain C.

![Example](images/sample.png)

## Widgets

The gizmo, the view axes, a sequencer, a graph editor, a vector editor, a curve editor and a zoom slider. Each one is
described in [DESCRIPTION.md](_Documents/DESCRIPTION.md). Everything is in this repository, nothing has to be downloaded.

## Build the example

On Windows with MSVC:

```bat
build.bat
```

This makes `build\neuizmo.exe`. The example needs OpenGL 3.3. Its look is the style sheet
`build\styles\renaissance.nks`, a text file that you can change. The language is described in
[Neuklear](https://github.com/PanGur25/Neuklear/blob/main/resource/styles/README.md).

`debug\test.bat` builds and runs the test of the example. It opens no window.

| Key | What it does |
|---|---|
| Left mouse button | Select a cube, drag a handle of the gizmo |
| Wheel | Distance of the camera |
| Held wheel, with `Shift` | Orbit, pan |
| Held right button | Free flight: the mouse looks around, `W` `A` `S` `D` or the arrows fly, `E` `Q` up and down, `Shift` faster, the wheel changes the speed |
| `1` `2` `3` | Translation, rotation, scale on and off |
| `L` | Axes of the object or of the world |
| `Ctrl` | Snap to a step while held |
| `Esc` | Cancel the drag |

A cell of the grid is 1 unit. When the camera goes away, cells of 10 and then 100 units take over, as in Blender.

## What is where

| Folder | What it is |
|---|---|
| `src` | The bridge between Winzigizmo and Neuklear |
| `example` | The example: the scene, the camera, drawing with OpenGL, the panels |
| `debug` | The test of the example |
| `_Documents` | The description of the widgets |
| `libs` | Ready copies of Neuklear and Winzigizmo, see [libs/README.md](libs/README.md) |

The changes are in [CHANGELOG.md](CHANGELOG.md).

## License

Your choice: public domain ([Unlicense](https://unlicense.org)) or the Boost Software License 1.0.
The full text is in [LICENSE](LICENSE).
