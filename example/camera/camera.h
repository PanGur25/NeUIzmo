/* camera - looks at a point from a distance; gives the matrices for a frame.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef CAMERA_H
#define CAMERA_H

#include "../vectors.h"

#include <string.h>

typedef struct camera {
    vec3 target;
    float yaw, pitch, distance, fov;      /* radians */
    int ortho, left_handed, endless;      /* endless: no far plane */
    int turning;                          /* on the way to these two angles */
    float to_yaw, to_pitch;
    vec3 right, up, back, eye;            /* the rest comes from camera_update() */
    float view[16], proj[16];
} camera;

static void camera_reset(camera *c)
{
    memset(c, 0, sizeof *c);
    c->yaw = RAD(32); c->pitch = RAD(24); c->distance = 6; c->fov = RAD(40);
    c->target = vec(0, 0.3f, 0);
}

/* In the left-handed system Z goes the other way: away from the viewer, if X goes to the right */
static void camera_directions(camera *c)
{
    float cy = cosf(c->yaw), sy = sinf(c->yaw), cp = cosf(c->pitch), sp = sinf(c->pitch);
    float z = c->left_handed ? -1.0f : 1.0f;
    c->back = vec(sy * cp, sp, z * cy * cp);
    c->right = vec(cy, 0, -z * sy);
    c->up = vec(-sy * sp, cp, -z * cy * sp);
}

/* The target goes to the other side together with Z, so the camera does not jump */
static void camera_set_left_handed(camera *c, int left_handed)
{
    if (c->left_handed == left_handed) return;
    c->left_handed = left_handed;
    c->target.z = -c->target.z;
}

static void camera_turn(camera *c, float yaw, float pitch)
{
    const float limit = DEMO_PI / 2; /* straight from above or below */
    c->turning = 0;
    c->yaw += yaw;
    c->pitch += pitch;
    if (c->pitch > limit) c->pitch = limit;
    if (c->pitch < -limit) c->pitch = -limit;
    camera_directions(c);
}

/* The same turn, but the eye stays where it is and the target moves */
static void camera_look_around(camera *c, float yaw, float pitch)
{
    vec3 eye;
    camera_directions(c);
    eye = along(c->target, c->back, c->distance);
    camera_turn(c, yaw, pitch);
    c->target = along(eye, c->back, -c->distance);
}

/* Goes on with a turn that was started with to_yaw and to_pitch */
static void camera_animate(camera *c, float seconds)
{
    float k = 1 - expf(-14 * seconds), yaw = remainderf(c->to_yaw - c->yaw, 2 * DEMO_PI), pitch = c->to_pitch - c->pitch;
    if (!c->turning) return;
    if (fabsf(yaw) + fabsf(pitch) < 0.002f) {
        c->yaw = c->to_yaw;
        c->pitch = c->to_pitch;
        c->turning = 0;
        return;
    }
    c->yaw += yaw * k;
    c->pitch += pitch * k;
}

static void camera_update(camera *c, float aspect)
{
    float n = 0.05f, f = 1000, k = 1 / tanf(c->fov * 0.5f);
    int i;
    camera_directions(c);
    c->eye = along(c->target, c->back, c->distance);
    memset(c->view, 0, sizeof c->view);
    c->view[0] = c->right.x; c->view[4] = c->right.y; c->view[8]  = c->right.z;
    c->view[1] = c->up.x;    c->view[5] = c->up.y;    c->view[9]  = c->up.z;
    c->view[2] = c->back.x;  c->view[6] = c->back.y;  c->view[10] = c->back.z;
    c->view[12] = -dot3(c->right, c->eye);
    c->view[13] = -dot3(c->up, c->eye);
    c->view[14] = -dot3(c->back, c->eye);
    c->view[15] = 1;
    memset(c->proj, 0, sizeof c->proj);
    if (c->ortho) {
        c->proj[5] = k / c->distance;
        c->proj[10] = -1 / f;                   /* depth range -f..f around the eye */
        c->proj[15] = 1;
    } else {
        c->proj[5] = k;
        c->proj[10] = c->endless ? -1 : -(f + n) / (f - n);
        c->proj[11] = -1;
        c->proj[14] = c->endless ? -2 * n : -2 * f * n / (f - n);
    }
    c->proj[0] = c->proj[5] / aspect;
    if (c->left_handed) /* Z of the view goes the other way too, as in Direct3D */
        for (i = 0; i < 4; ++i) {
            c->view[i * 4 + 2] = -c->view[i * 4 + 2];
            c->proj[8 + i] = -c->proj[8 + i];
        }
}

#endif /* CAMERA_H */
