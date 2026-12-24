/* other_controls - the window with modules of Neuklear that are not the gizmo, as in the
 * demo of ImGuizmo. The node editor itself has a window of its own, see graph_editor.h.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef OTHER_CONTROLS_H
#define OTHER_CONTROLS_H

#include "picture.h"
#include "timeline.h"

#define NK_VECTOR_EDITOR_IMPLEMENTATION
#include "modules/vector_editor/nk_vector_editor.h"
#define NK_NODE_EDITOR_SETTINGS_IMPLEMENTATION
#include "modules/node_editor/nk_node_editor_settings.h"

typedef struct other_controls {
    picture picture;
    timeline timeline;
    struct nk_vector_editor vectors;
} other_controls;

static void other_controls_create(other_controls *o, struct nk_system *p)
{
    picture_create(&o->picture, p);
    timeline_create(&o->timeline);
    nk_vector_editor_init(&o->vectors);
    nk_vector_editor_seed(&o->vectors);
}

static void draw_vectors(struct nk_context *ctx, struct nk_vector_editor *editor)
{
    nk_vector_editor_tools(ctx, editor);
    nk_layout_row_dynamic(ctx, 260, 1);
    nk_vector_editor_canvas(ctx, editor);
    nk_vector_editor_status(ctx, editor);
}

static void draw_other_controls(struct nk_context *ctx, other_controls *o, struct nk_node_editor *graph,
                                struct nk_rect place)
{
    if (nk_begin(ctx, "Other controls", place, NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_TITLE |
                 NK_WINDOW_MINIMIZABLE | NK_WINDOW_SCALABLE)) {
        if (nk_tree_push(ctx, NK_TREE_TAB, "Zoom Slider", NK_MINIMIZED)) {
            draw_picture(ctx, &o->picture);
            nk_tree_pop(ctx);
        }
        if (nk_tree_push(ctx, NK_TREE_TAB, "Sequencer", NK_MINIMIZED)) {
            draw_sequencer(ctx, &o->timeline);
            nk_tree_pop(ctx);
        }
        if (nk_tree_push(ctx, NK_TREE_TAB, "Curve Editor", NK_MINIMIZED)) {
            draw_curves(ctx, &o->timeline);
            nk_tree_pop(ctx);
        }
        if (nk_tree_push(ctx, NK_TREE_TAB, "Vector Editor", NK_MINIMIZED)) {
            draw_vectors(ctx, &o->vectors);
            nk_tree_pop(ctx);
        }
        if (nk_tree_push(ctx, NK_TREE_TAB, "Graph Editor", NK_MINIMIZED)) {
            nk_node_editor_settings(ctx, graph);
            nk_tree_pop(ctx);
        }
    }
    nk_end(ctx);
}

#endif /* OTHER_CONTROLS_H */
