/* navigation - moves the camera with the mouse and the keyboard.
 *
 * Wheel: distance. Wheel held down: orbit, with Shift: move sideways.
 * Right button held down: free flight. The mouse looks around, W A S D or the arrows
 * fly, E and Q go up and down, Shift is faster, the wheel changes the speed. The pointer
 * is hidden and stays where it was.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef NAVIGATION_H
#define NAVIGATION_H

#include "camera.h"

#define TURN_SPEED 0.006f /* radians per pixel */

typedef struct navigation {
    int orbit, fly;
    float speed; /* of the flight, units per second */
} navigation;

/* 1, -1 or 0: which of two directions is held down */
static float direction(const struct nk_input *in, enum nk_scans more, enum nk_scans less)
{
    return (float)(nk_input_is_scan_down(in, more) - nk_input_is_scan_down(in, less));
}

/* Neuklear hides the pointer and puts it back after every movement, as in its number fields */
static void hide_pointer(struct nk_context *ctx, int hide)
{
    struct nk_mouse *mouse = &ctx->input.mouse;
    mouse->grab = mouse->grabbed = (unsigned char)hide;
    mouse->ungrab = (unsigned char)!hide;
}

/* over: the mouse is on the view. height: of the view, pixels */
static void navigate(struct nk_context *ctx, navigation *n, camera *c, int over, float wheel, float height)
{
    const struct nk_input *in = &ctx->input;
    struct nk_vec2 move = in->mouse.delta;
    int shift = nk_input_is_key_down(in, NK_KEY_SHIFT), flew = n->fly;

    if (nk_input_is_mouse_pressed(in, NK_BUTTON_MIDDLE)) n->orbit = over;
    if (nk_input_is_mouse_pressed(in, NK_BUTTON_RIGHT)) n->fly = over;
    if (!nk_input_is_mouse_down(in, NK_BUTTON_MIDDLE)) n->orbit = 0;
    if (!nk_input_is_mouse_down(in, NK_BUTTON_RIGHT)) n->fly = 0;
    if (n->fly != flew) hide_pointer(ctx, n->fly);

    if (n->fly) {
        float step = n->speed * (shift ? 4 : 1) * NK_MIN(ctx->delta_time_seconds, 0.1f);
        float ahead = direction(in, NK_SCAN_W, NK_SCAN_S) + direction(in, NK_SCAN_UP, NK_SCAN_DOWN);
        float aside = direction(in, NK_SCAN_D, NK_SCAN_A) + direction(in, NK_SCAN_RIGHT, NK_SCAN_LEFT);
        if (move.x != 0 || move.y != 0) camera_look_around(c, -move.x * TURN_SPEED, move.y * TURN_SPEED);
        camera_directions(c);
        c->target = along(c->target, c->back, -step * NK_CLAMP(-1, ahead, 1));
        c->target = along(c->target, c->right, step * NK_CLAMP(-1, aside, 1));
        c->target.y += step * direction(in, NK_SCAN_E, NK_SCAN_Q);
        n->speed = NK_CLAMP(0.2f, n->speed * powf(1.2f, wheel), 100.0f);
    } else if (n->orbit && shift) {
        float k = 2 * c->distance * tanf(c->fov * 0.5f) / height;
        camera_directions(c);
        c->target = along(along(c->target, c->right, -move.x * k), c->up, move.y * k);
    } else if (n->orbit) {
        if (move.x != 0 || move.y != 0) camera_turn(c, -move.x * TURN_SPEED, move.y * TURN_SPEED);
    }
    if (!n->fly && over && wheel != 0) c->distance = NK_CLAMP(0.5f, c->distance * powf(0.88f, wheel), 200.0f);
    camera_animate(c, ctx->delta_time_seconds);
}

#endif /* NAVIGATION_H */
