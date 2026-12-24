/* Example: a few cubes, the gizmo, a panel with settings and a node editor. Window, input, files and the OpenGL
 * context come from Neuklear. All libraries are in the folder libs.
 *
 * Mouse and keys for the camera: see camera/navigation.h.
 * 1-3: translation, rotation, scale on and off, L: axes of the object or the world,
 * hold Ctrl: snap, Esc during a drag: cancel.
 *
 * Public domain <http://unlicense.org>
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_IO
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT
#define NK_INCLUDE_CYRILLIC
/* These two let the graphics card draw the interface */
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_UINT_DRAW_INDEX
#define NK_IMPLEMENTATION
#define NK_SYSTEM_IMPLEMENTATION
#include "neuklear_all.h" /* the interface and the window */

#define NK_GIZMO_IMPLEMENTATION
#include "nk_gizmo.h"

#include "viewport.h"
#include "panels/graph_editor.h"
#include "panels/look.h"
#include "panels/other_controls/other_controls.h"
#include "render/render.h"
#include "render/render_grid.h"

/* Keys by their place, so that they also work with a Ukrainian layout */
static void shortcuts(const struct nk_context *ctx, settings *s)
{
    const struct nk_input *in = &ctx->input;
    if (nk_input_is_scan_pressed(in, NK_SCAN_1)) s->move = !s->move;
    if (nk_input_is_scan_pressed(in, NK_SCAN_2)) s->rotate = !s->rotate;
    if (nk_input_is_scan_pressed(in, NK_SCAN_3)) s->scale = !s->scale;
    if (nk_input_is_scan_pressed(in, NK_SCAN_L)) s->mode = !s->mode;
}

/* Shows why the example cannot start */
static void complain(const char *text)
{
    static const char *const buttons[] = { "Close" };
    if (nk_system_ask(NULL, "NeUIzmo", text, buttons, 1) < 0) fprintf(stderr, "%s\n", text);
}

int main(void)
{
    static winzigizmo g;
    static graph_editor graph;
    static other_controls other;
    settings s;
    camera cam;
    view v;
    renderer render;
    grid_renderer grid;
    struct nk_context *ctx;
    struct nk_system *p = nk_system_open_gl("NeUIzmo", 1280, 800, 3, 3);
    if (!p) {
        complain("There is no OpenGL 3.3 here.");
        return EXIT_FAILURE;
    }
    if (!render_create(&render) || !render_grid_create(&grid, &render)) {
        nk_system_close(p);
        complain("The scene cannot be drawn with this OpenGL.");
        return EXIT_FAILURE;
    }
    ctx = nk_system_context(p);
    settings_reset(&s);
    if (!nk_system_set_font(p, NULL, 17)) fprintf(stderr, "cannot use the font\n"); /* the built in one */
    if (!load_style(ctx, "renaissance")) fprintf(stderr, "cannot load styles/renaissance.nks\n");

    winzigizmo_init(&g);
    reset_scene();
    graph_editor_create(&graph);
    other_controls_create(&other, p);
    camera_reset(&cam);
    memset(&v, 0, sizeof v);
    v.navigation.speed = 4;
    v.axes.hot = -1;

    while (nk_system_begin_frame(p)) {
        int w, h, snap, cancel = 0;
        float wheel = ctx->input.mouse.scroll_delta.y;
        nk_system_get_size(p, &w, &h);

        if (!nk_wants_text_input(ctx)) {
            if (!v.navigation.fly) shortcuts(ctx, &s); /* in flight the letters steer */
            cancel = nk_input_is_scan_pressed(&ctx->input, NK_SCAN_ESCAPE);
        }
        snap = s.snap || nk_input_is_key_down(&ctx->input, NK_KEY_CTRL);
        g.snap.translate = snap ? s.snap_move : 0;
        g.snap.rotate = snap ? RAD(s.snap_angle) : 0;
        g.snap.scale = snap ? s.snap_scale : 0;

        if (w > 0 && h > 0) { /* not minimised */
            draw_editor(ctx, &s, &cam, v.navigation.speed, (float)h);
            draw_view(ctx, &v, &s, &g, &cam, render.picture, nk_rect(372, 16, (float)w - 388, (float)h - 376),
                      (float)w, (float)h, wheel, cancel);
            draw_other_controls(ctx, &other, &graph.graph, nk_rect(372, (float)h - 344, 540, 328));
            draw_graph_editor(ctx, &graph, nk_rect(928, (float)h - 344, (float)w - 944, 328));
            render_background(&render, w, h);
            if (v.area.w >= 1 && v.area.h >= 1) {
                render_begin(&render, &cam, (int)v.area.w, (int)v.area.h);
                render_cubes(&render, &cam, s.count, s.selected);
                render_grid(&grid, &render, &cam);
                render_end(&render);
            }
        }
        nk_system_end_frame(p, nk_rgba(0, 0, 0, 0)); /* the background stays visible */
    }

    render_grid_destroy(&grid, &render);
    render_destroy(&render);
    winzigizmo_free(&g);
    nk_system_close(p);
    return EXIT_SUCCESS;
}
