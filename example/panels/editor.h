/* editor - the settings of the example and the panel that shows them.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef EDITOR_H
#define EDITOR_H

#include "../scene.h"

typedef struct settings {
    int full_view;              /* the scene fills the window, or has a panel of its own */
    int count, selected;        /* cubes */
    int move, rotate, scale;    /* handles */
    int mode;                   /* enum winzigizmo_mode */
    int snap;
    float snap_move, snap_angle, snap_scale;
} settings;

static void settings_reset(settings *s)
{
    memset(s, 0, sizeof *s);
    s->count = 1;
    s->move = 1;
    s->mode = WINZIGIZMO_WORLD;
    s->snap_move = 0.5f; s->snap_angle = 15; s->snap_scale = 0.1f;
}

static int gizmo_ops(const settings *s)
{
    return (s->move ? WINZIGIZMO_TRANSLATE : 0) | (s->scale ? WINZIGIZMO_SCALE : 0) |
           (s->rotate ? WINZIGIZMO_ROTATE : 0);
}

/* A row with a name and three numbers. Returns 1 when one of them was changed. */
static int draw_three(struct nk_context *ctx, const char *name, float low, float *x, float *y, float *z, float high,
                      float step)
{
    float x0 = *x, y0 = *y, z0 = *z, pixel = step * 0.1f;
    nk_layout_row_dynamic(ctx, ctx->style.font->height, 1);
    nk_label(ctx, name, NK_TEXT_LEFT);
    nk_layout_row_dynamic(ctx, ctx->style.font->height + 9, 3);
    nk_property_float(ctx, "#", low, x, high, step, pixel);
    nk_property_float(ctx, "#", low, y, high, step, pixel);
    nk_property_float(ctx, "#", low, z, high, step, pixel);
    return *x != x0 || *y != y0 || *z != z0;
}

static void draw_camera(struct nk_context *ctx, camera *cam, float speed)
{
    float row = ctx->style.font->height + 9, fov = DEG(cam->fov), before = fov;
    nk_layout_row_dynamic(ctx, row, 2);
    if (nk_option_label(ctx, "Perspective", !cam->ortho)) cam->ortho = 0;
    if (nk_option_label(ctx, "Orthographic", cam->ortho)) cam->ortho = 1;
    if (nk_option_label(ctx, "Right-handed", !cam->left_handed)) camera_set_left_handed(cam, 0);
    if (nk_option_label(ctx, "Left-handed", cam->left_handed)) camera_set_left_handed(cam, 1);
    nk_layout_row_dynamic(ctx, row, 1);
    nk_property_float(ctx, "#Fov", 10, &fov, 120, 1, 0.2f);
    if (fov != before) cam->fov = RAD(fov);
    nk_checkbox_label(ctx, "Infinite far plane", &cam->endless);
    nk_labelf(ctx, NK_TEXT_LEFT, "Distance %.2f, flight %.1f", cam->distance, speed);
    if (nk_button_label(ctx, "Reset the camera")) camera_reset(cam);
}

static void draw_object(struct nk_context *ctx, settings *s)
{
    float row = ctx->style.font->height + 9;
    winzigizmo_transform *t;
    vec3 a;
    int i;
    nk_layout_row_dynamic(ctx, row, 1);
    nk_property_int(ctx, "#Cube count", 1, &s->count, MAX_OBJECTS, 1, 0.05f);
    if (s->selected >= s->count) s->selected = s->count - 1;
    if (s->count > 1) {
        nk_layout_row_dynamic(ctx, row, s->count);
        for (i = 0; i < s->count; ++i) {
            char name[2] = { (char)('1' + i), 0 };
            if (nk_option_label(ctx, name, s->selected == i)) s->selected = i;
        }
    }
    t = &objects[s->selected].transform;
    a = angles_of(t->orientation);
    draw_three(ctx, "Translate X, Y, Z", -1000, &t->position.x, &t->position.y, &t->position.z, 1000, 0.1f);
    if (draw_three(ctx, "Rotate X, Y, Z, degrees", -180, &a.x, &a.y, &a.z, 180, 1)) t->orientation = from_angles(a);
    draw_three(ctx, "Scale X, Y, Z", 0.001f, &t->scale.x, &t->scale.y, &t->scale.z, 1000, 0.1f);
    nk_layout_row_dynamic(ctx, row, 1);
    if (nk_button_label(ctx, "Reset the cubes")) reset_scene();
}

static void draw_gizmo(struct nk_context *ctx, settings *s)
{
    static const float widths[3] = { 0.38f, 0.32f, 0.30f };
    float row = ctx->style.font->height + 9;
    nk_layout_row(ctx, NK_DYNAMIC, row, 3, widths);
    nk_checkbox_label(ctx, "1 Translate", &s->move);
    nk_checkbox_label(ctx, "2 Rotate", &s->rotate);
    nk_checkbox_label(ctx, "3 Scale", &s->scale);
    nk_layout_row_dynamic(ctx, row, 2);
    if (nk_option_label(ctx, "Local", s->mode == WINZIGIZMO_LOCAL)) s->mode = WINZIGIZMO_LOCAL;
    if (nk_option_label(ctx, "World", s->mode == WINZIGIZMO_WORLD)) s->mode = WINZIGIZMO_WORLD;
    nk_layout_row_dynamic(ctx, row, 1);
    nk_checkbox_label(ctx, "Use snap (or hold Ctrl)", &s->snap);
    nk_property_float(ctx, "#Translate step", 0.01f, &s->snap_move, 10, 0.05f, 0.01f);
    nk_property_float(ctx, "#Angle step", 1, &s->snap_angle, 90, 1, 0.5f);
    nk_property_float(ctx, "#Scale step", 0.01f, &s->snap_scale, 1, 0.05f, 0.01f);
}

static void draw_editor(struct nk_context *ctx, settings *s, camera *cam, float speed, float height)
{
    if (nk_begin(ctx, "Editor", nk_rect(16, 16, 340, height - 32),
                 NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_TITLE | NK_WINDOW_MINIMIZABLE | NK_WINDOW_SCALABLE)) {
        nk_layout_row_dynamic(ctx, ctx->style.font->height + 9, 2);
        if (nk_option_label(ctx, "Window", !s->full_view)) s->full_view = 0;
        if (nk_option_label(ctx, "Full view", s->full_view)) s->full_view = 1;
        if (nk_tree_push(ctx, NK_TREE_TAB, "Gizmo", NK_MAXIMIZED)) { draw_gizmo(ctx, s); nk_tree_pop(ctx); }
        if (nk_tree_push(ctx, NK_TREE_TAB, "Cubes", NK_MAXIMIZED)) { draw_object(ctx, s); nk_tree_pop(ctx); }
        if (nk_tree_push(ctx, NK_TREE_TAB, "Camera", NK_MINIMIZED)) { draw_camera(ctx, cam, speed); nk_tree_pop(ctx); }
    }
    nk_end(ctx);
}

#endif /* EDITOR_H */
