# Changelog

**English** · [Українська](_Documents/CHANGELOG.ukr.md)

All notable changes of NeUIzmo. The form follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), the version numbers follow
[Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.2] - 2026-12-24

### Fixed

- The example: the switch between the right-handed and the left-handed coordinate system now changes the picture. In the
  left-handed one Z goes the other way, as in Direct3D. Before, only the matrices changed and nothing was seen.

## [1.0.1] - 2026-12-24

### Changed

- The size of the grid cells depends on the distance of the camera: 1, 10 or 100 units, as in Blender.

### Fixed

- The grid in the distance: lines of both directions now fade together towards the horizon. Before, the lines running
  away from the camera stayed longer and formed a peak.

## [1.0.0] - 2026-12-24

The first edition of NeUIzmo: a collection of Neuklear widgets for 3D manipulation and more, in the spirit of ImGuizmo.

### Added

- Gizmo: translation, rotation and scale, made with Winzigizmo 1.1.0.
- View axes in the corner of the view, as in Blender.
- Sequencer with curves inside of a row.
- Graph editor, vector editor, curve editor and zoom slider.
- An example with all of them: a scene with cubes, orbit and free flight of the camera.
- Ready copies of Neuklear and Winzigizmo, nothing else is needed for the build.

[1.0.2]: https://github.com/PanGur25/NeUIzmo/releases/tag/v1.0.2
[1.0.1]: https://github.com/PanGur25/NeUIzmo/releases/tag/v1.0.1
[1.0.0]: https://github.com/PanGur25/NeUIzmo/releases/tag/v1.0.0
