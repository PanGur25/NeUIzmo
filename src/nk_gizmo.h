/* nk_gizmo - draws winzigizmo.h through Neuklear and feeds it Neuklear's mouse input.
 *
 * Include after neuklear.h. In one C file define NK_GIZMO_IMPLEMENTATION first.
 * The shapes are ordinary commands of Neuklear, so every backend can show them.
 * With the window layer of Neuklear, neuklear_system.h:
 *
 *     struct nk_system *p = nk_system_open_gl("Title", 1280, 800, 3, 3);
 *     struct nk_context *ctx = nk_system_context(p);
 *     while (nk_system_begin_frame(p)) {
 *         if (nk_begin(ctx, "viewport", rect, NK_WINDOW_BACKGROUND | NK_WINDOW_NO_SCROLLBAR)) {
 *             nk_gizmo_begin(ctx, &g, view, proj, rect, 0, cancel);
 *             winzigizmo_manipulate(&g, winzigizmo_id("cube"), WINZIGIZMO_TRANSLATE, WINZIGIZMO_LOCAL, &t);
 *             nk_gizmo_end(ctx, &g);
 *         }
 *         nk_end(ctx);
 *         ... draw the scene ...
 *         nk_system_end_frame(p, nk_rgba(0, 0, 0, 0));
 *     }
 *
 * Public domain <http://unlicense.org>
 */
#ifndef NK_GIZMO_H
#define NK_GIZMO_H

#include "winzigizmo.h"

#ifdef __cplusplus
extern "C" {
#endif

/* covered: something of the program is over the gizmo and has the mouse */
NK_API void nk_gizmo_begin(struct nk_context *ctx, winzigizmo *g, const float view[16],
    const float proj[16], struct nk_rect viewport, int covered, int cancel);
NK_API void nk_gizmo_end(struct nk_context *ctx, winzigizmo *g);

/* Is the current window the topmost one under the mouse? */
NK_API int nk_gizmo_window_under_mouse(const struct nk_context *ctx);

#ifdef __cplusplus
}
#endif
#endif /* NK_GIZMO_H */

#ifdef NK_GIZMO_IMPLEMENTATION

NK_API int
nk_gizmo_window_under_mouse(const struct nk_context *ctx)
{
    const struct nk_window *w;
    if (!ctx->current) return 0;
    for (w = ctx->end; w; w = w->prev) { /* front to back */
        struct nk_rect r = w->bounds;
        if (w->flags & NK_WINDOW_HIDDEN) continue;
        if (w->popup.active && w->popup.win &&
            nk_input_is_mouse_hovering_rect(&ctx->input, w->popup.win->bounds))
            return 0;
        if (w->flags & NK_WINDOW_MINIMIZED)
            r.h = ctx->style.font->height + 2 * ctx->style.window.header.padding.y
                + 2 * ctx->style.window.header.label_padding.y;
        if (nk_input_is_mouse_hovering_rect(&ctx->input, r)) return w == ctx->current;
    }
    return 0;
}

NK_API void
nk_gizmo_begin(struct nk_context *ctx, winzigizmo *g, const float view[16],
    const float proj[16], struct nk_rect viewport, int covered, int cancel)
{
    const struct nk_mouse *mouse = &ctx->input.mouse;
    winzigizmo_frame f;
    f.view = view;
    f.proj = proj;
    f.x = viewport.x; f.y = viewport.y; f.w = viewport.w; f.h = viewport.h;
    f.mouse_x = mouse->pos.x;
    f.mouse_y = mouse->pos.y;
    f.mouse_down = mouse->buttons[NK_BUTTON_LEFT].down;
    f.mouse_over = !covered && nk_gizmo_window_under_mouse(ctx) &&
        nk_input_is_mouse_hovering_rect(&ctx->input, viewport);
    f.cancel = cancel;
    winzigizmo_begin(g, &f);
}

NK_API void
nk_gizmo_end(struct nk_context *ctx, winzigizmo *g)
{
    struct nk_command_buffer *canvas = nk_window_get_canvas(ctx);
    const struct nk_user_font *font = ctx->style.font;
    int i;
    for (i = 0; i < g->cmd_count; ++i) {
        const winzigizmo_cmd *c = &g->cmds[i];
        const float *points = &g->points[c->first].x; /* x and y in turn */
        struct nk_color color = nk_rgba_f(c->color.r, c->color.g, c->color.b, c->color.a);
        float thickness = c->thickness < 1 ? 1 : (float)(int)(c->thickness + 0.5f); /* Neuklear has whole pixels */
        if (c->type == WINZIGIZMO_CMD_POLYGON) {
            nk_fill_polygon(canvas, points, c->count, color);
        } else if (c->type == WINZIGIZMO_CMD_POLYLINE) {
            if (c->closed) nk_stroke_polygon(canvas, points, c->count, thickness, color);
            else nk_stroke_polyline(canvas, points, c->count, thickness, color);
        } else {
            int len = nk_strlen(c->text);
            struct nk_rect r;
            r.x = points[0];
            r.y = points[1];
            r.w = font->width(font->userdata, font->height, c->text, len) + 2;
            r.h = font->height;
            nk_draw_text(canvas, r, c->text, len, font, nk_rgba(0,0,0,0), color);
        }
    }
}

#endif /* NK_GIZMO_IMPLEMENTATION */
