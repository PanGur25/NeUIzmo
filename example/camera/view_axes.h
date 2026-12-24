/* view_axes - the axes in the corner of the view, as in Blender. A click on a ball
 * looks along this axis, a second click from the other side. Dragging orbits.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef VIEW_AXES_H
#define VIEW_AXES_H

#include "camera.h"
#include "navigation.h"

#define AXES_REACH 40.0f  /* from the middle to a ball, pixels */
#define AXES_BALL  10.0f
#define AXES_DISC  56.0f

typedef struct view_axes {
    int held, dragged, over;
    int hot;            /* ball under the mouse: X Y Z -X -Y -Z, or -1 */
    struct nk_vec2 middle;
} view_axes;

static vec3 axes_direction(int ball)
{
    float s = ball < 3 ? 1.0f : -1.0f;
    return vec(ball % 3 == 0 ? s : 0, ball % 3 == 1 ? s : 0, ball % 3 == 2 ? s : 0);
}

/* Pixels, with the closeness to the viewer in z */
static vec3 axes_place(const view_axes *a, const camera *c, int ball)
{
    vec3 d = axes_direction(ball);
    return vec(a->middle.x + dot3(d, c->right) * AXES_REACH, a->middle.y - dot3(d, c->up) * AXES_REACH, dot3(d, c->back));
}

static void axes_look_from(camera *c, int ball)
{
    static const float yaw[6] = { 90, 0, 0, -90, 0, 180 };
    int pass;
    for (pass = 0; pass < 2; ++pass, ball = (ball + 3) % 6) {
        int vertical = ball % 3 == 1, side = c->left_handed && ball % 3 == 2 ? (ball + 3) % 6 : ball;
        c->to_pitch = vertical ? (ball < 3 ? RAD(90) : -RAD(90)) : 0;
        /* From above and below: turned to the nearest side */
        c->to_yaw = vertical ? RAD(90) * floorf(c->yaw / RAD(90) + 0.5f) : RAD(yaw[side]);
        c->turning = 1;
        if (fabsf(remainderf(c->to_yaw - c->yaw, 2 * DEMO_PI)) + fabsf(c->to_pitch - c->pitch) > 0.01f) return;
    }
}

/* Before the matrices are made. Returns 1 while the axes have the mouse. */
static int view_axes_input(const struct nk_context *ctx, view_axes *a, camera *c, struct nk_rect view, int over)
{
    const struct nk_input *in = &ctx->input;
    struct nk_vec2 mouse = in->mouse.pos, move = in->mouse.delta;
    float closest = -2;
    int i;
    a->middle = nk_vec2(view.x + view.w - AXES_DISC - 12, view.y + AXES_DISC + 12);
    a->over = over && hypotf(mouse.x - a->middle.x, mouse.y - a->middle.y) < AXES_DISC;
    if (a->over && nk_input_is_mouse_pressed(in, NK_BUTTON_LEFT)) { a->held = 1; a->dragged = 0; }

    if (!a->held || !a->dragged) {
        camera_directions(c);
        a->hot = -1;
        for (i = 0; a->over && i < 6; ++i) {
            vec3 p = axes_place(a, c, i);
            if (hypotf(mouse.x - p.x, mouse.y - p.y) < AXES_BALL + 2 && p.z > closest) { a->hot = i; closest = p.z; }
        }
    }
    if (a->held) {
        struct nk_vec2 from = in->mouse.buttons[NK_BUTTON_LEFT].clicked_pos;
        if (hypotf(mouse.x - from.x, mouse.y - from.y) > 4) { a->dragged = 1; a->hot = -1; }
        if (a->dragged && (move.x != 0 || move.y != 0)) camera_turn(c, -move.x * TURN_SPEED * 2, move.y * TURN_SPEED * 2);
        if (!nk_input_is_mouse_down(in, NK_BUTTON_LEFT)) {
            if (!a->dragged && a->hot >= 0) axes_look_from(c, a->hot);
            a->held = 0;
        }
        return 1;
    }
    return a->over;
}

static struct nk_color axes_color(winzigizmo_color c, float light, float alpha)
{
    return nk_rgba_f(c.r * light, c.g * light, c.b * light, alpha);
}

static void view_axes_draw(struct nk_context *ctx, const view_axes *a, const camera *c, const winzigizmo_color colors[3])
{
    static const char *names[6] = { "X", "Y", "Z", "-X", "-Y", "-Z" };
    struct nk_command_buffer *canvas = nk_window_get_canvas(ctx);
    const struct nk_user_font *font = ctx->style.font;
    int order[6] = { 0, 1, 2, 3, 4, 5 }, i, j;

    if (a->over || a->held)
        nk_fill_circle(canvas, nk_rect(a->middle.x - AXES_DISC, a->middle.y - AXES_DISC, 2 * AXES_DISC, 2 * AXES_DISC),
                       nk_rgba(255, 255, 255, 30));
    for (i = 1; i < 6; ++i) /* farthest first */
        for (j = i; j > 0 && axes_place(a, c, order[j]).z < axes_place(a, c, order[j - 1]).z; --j) {
            int t = order[j]; order[j] = order[j - 1]; order[j - 1] = t;
        }
    for (i = 0; i < 6; ++i) {
        int ball = order[i], positive = ball < 3, hot = ball == a->hot, len = nk_strlen(names[ball]);
        vec3 p = axes_place(a, c, ball);
        float light = 0.8f + 0.2f * p.z, width; /* far ones are darker */
        struct nk_rect r = nk_rect(p.x - AXES_BALL, p.y - AXES_BALL, 2 * AXES_BALL, 2 * AXES_BALL);
        winzigizmo_color color = colors[ball % 3];
        if (positive) nk_stroke_line(canvas, a->middle.x, a->middle.y, p.x, p.y, 2, axes_color(color, light, 1));
        nk_fill_circle(canvas, r, positive ? axes_color(color, light, 1) : axes_color(color, light * 0.45f, 0.75f));
        if (hot) nk_stroke_circle(canvas, r, 2, nk_rgb(255, 255, 255));
        else if (!positive) nk_stroke_circle(canvas, r, 1.5f, axes_color(color, light, 1));
        if (!positive && !hot) continue; /* names of the other side only under the mouse */
        width = font->width(font->userdata, font->height, names[ball], len);
        nk_draw_text(canvas, nk_rect(p.x - width / 2, p.y - font->height / 2, width + 2, font->height), names[ball], len,
                     font, nk_rgba(0, 0, 0, 0), hot ? nk_rgb(255, 255, 255) : nk_rgb(20, 20, 20));
    }
}

#endif /* VIEW_AXES_H */
