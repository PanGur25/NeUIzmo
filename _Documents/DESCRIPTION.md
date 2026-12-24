# Widgets of NeUIzmo

**English** · [Українська](DESCRIPTION.ukr.md)

What each widget is for. How to use it in code is described at the beginning of its header.

The sequencer and the editors take their colors from the style. A style sheet can change each of them in a block of its
own:

```
module curve_editor {
    point_border  #4080ff
}
```

The blocks are `sequencer`, `curve_editor`, `vector_editor` and `node_editor`, their values are listed in
[Neuklear](https://github.com/PanGur25/Neuklear/blob/main/resource/styles/README.md#programs-and-modules).

## Gizmo

Moves, rotates and scales objects, as `winzigizmo_transform` or as a 4x4 matrix. The gizmo itself is
[Winzigizmo](https://github.com/PanGur25/Winzigizmo), [nk_gizmo.h](../src/nk_gizmo.h) connects it to Neuklear.

![Translation, rotation, scale](../images/gizmo.png)

## View axes

The axes in the corner of the view, as in Blender. A click on a ball looks along that axis, dragging turns the camera.
A part of the example: [view_axes.h](../example/camera/view_axes.h).

![View axes](../images/view_axes.png)

## Sequencer

A timeline: bars with a first and a last frame that are moved and resized, copying, curves inside of a row.
[nk_sequencer.h](../libs/neuklear/modules/sequencer/nk_sequencer.h)

![Sequencer](../images/sequencer.png)

## Graph Editor

Nodes with your own widgets inside, connected by links, with zoom and a small map.
[nk_node_editor.h](../libs/neuklear/modules/node_editor/nk_node_editor.h)

![Graph Editor](../images/graph_editor.png)

## Vector Editor

An editor for 2D paths: a pen, anchors and handles, open and closed paths, undo.
[nk_vector_editor.h](../libs/neuklear/modules/vector_editor/nk_vector_editor.h)

![Vector Editor](../images/vector_editor.png)

## Curve Editor

Values that change along an axis: curves in steps, straight or smooth.
[nk_curve_editor.h](../libs/neuklear/modules/curve_editor/nk_curve_editor.h)

![Curve Editor](../images/curve_editor.png)

## Zoom Slider

A scrollbar whose ends change how much is seen.
[nk_zoom_slider.h](../libs/neuklear/modules/zoom_slider/nk_zoom_slider.h)

![Zoom Slider](../images/zoom_slider.png)
