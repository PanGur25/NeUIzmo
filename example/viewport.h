/* viewport - the view of the scene: the picture, the camera, the gizmo.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "camera/navigation.h"
#include "camera/view_axes.h"
#include "panels/editor.h"

typedef struct view {
    navigation navigation;
    view_axes axes;
    struct nk_rect area; /* where the scene is; empty if it is not seen */
} view;

static void view_content(struct nk_context *ctx, view *v, settings *s, winzigizmo *g, camera *cam, unsigned picture,
                         float wheel, int cancel)
{
    const struct nk_input *in = &ctx->input;
    struct nk_rect area = v->area;
    struct nk_image image = nk_image_id((int)picture);
    int over = nk_gizmo_window_under_mouse(ctx) && nk_input_is_mouse_hovering_rect(in, area), taken, i;

    /* Camera first, so that the gizmo and the scene use the same matrices */
    navigate(ctx, &v->navigation, cam, over, wheel, area.h);
    taken = view_axes_input(ctx, &v->axes, cam, area, over) || v->navigation.fly || v->navigation.orbit;
    camera_update(cam, area.w / area.h);

    nk_draw_image(nk_window_get_canvas(ctx), area, &image, nk_rgb(255, 255, 255));
    nk_gizmo_begin(ctx, g, cam->view, cam->proj, area, taken, cancel);
    for (i = 0; i < s->count; ++i) {
        uint32_t id = winzigizmo_id(objects[i].name);
        winzigizmo_manipulate(g, id, gizmo_ops(s), s->mode, &objects[i].transform);
        if (winzigizmo_is_using_id(g, id)) s->selected = i;
    }
    nk_gizmo_end(ctx, g);
    view_axes_draw(ctx, &v->axes, cam, g->style.axis);

    if (over && !taken && !winzigizmo_is_over(g) && nk_input_is_mouse_pressed(in, NK_BUTTON_LEFT)) {
        i = pick_object(cam, s->count, in->mouse.pos.x - area.x, in->mouse.pos.y - area.y, area.w, area.h);
        if (i >= 0) s->selected = i;
    }
}

/* picture: number of the texture with the scene, place: of the window at first, w and h: size of the whole window */
static void draw_view(struct nk_context *ctx, view *v, settings *s, winzigizmo *g, camera *cam, unsigned picture,
                      struct nk_rect place, float w, float h, float wheel, int cancel)
{
    struct nk_rect whole = nk_rect(0, 0, w, h);
    int open;
    v->area = nk_rect(0, 0, 0, 0);
    nk_style_push_vec2(ctx, &ctx->style.window.padding, nk_vec2(0, 0));
    if (s->full_view) {
        open = nk_begin(ctx, "view", whole, NK_WINDOW_BACKGROUND | NK_WINDOW_NO_SCROLLBAR);
        nk_window_set_bounds(ctx, "view", whole); /* follow the size of the window */
        if (open) v->area = whole;
    } else {
        open = nk_begin(ctx, "Gizmo", place, NK_WINDOW_BORDER | NK_WINDOW_MOVABLE |
            NK_WINDOW_SCALABLE | NK_WINDOW_TITLE | NK_WINDOW_MINIMIZABLE | NK_WINDOW_NO_SCROLLBAR);
        if (open) v->area = nk_window_get_content_region(ctx);
    }
    if (open && v->area.w >= 1 && v->area.h >= 1) view_content(ctx, v, s, g, cam, picture, wheel, cancel);
    nk_end(ctx);
    nk_style_pop_vec2(ctx);
}

#endif /* VIEWPORT_H */
