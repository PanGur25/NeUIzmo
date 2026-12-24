/* scene - the cubes of the example.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef SCENE_H
#define SCENE_H

#include "camera/camera.h"

typedef struct object { const char *name; winzigizmo_transform transform; } object;

#define MAX_OBJECTS 4
static object objects[MAX_OBJECTS];

static void reset_scene(void)
{
    static const char *names[MAX_OBJECTS] = { "cube 1", "cube 2", "cube 3", "cube 4" };
    int i;
    for (i = 0; i < MAX_OBJECTS; ++i) {
        objects[i].name = names[i];
        objects[i].transform = winzigizmo_transform_identity();
        objects[i].transform.position = vec(i & 1 ? 2.0f : 0, 0, i & 2 ? 2.0f : 0);
    }
}

/* Nearest cube at a point of the view, both in pixels, or -1 */
static int pick_object(const camera *c, int count, float mx, float my, float w, float h)
{
    float x = (mx / w * 2 - 1) / c->proj[0], y = (1 - my / h * 2) / c->proj[5], best = 1e30f;
    vec3 o = c->eye, d = along(vec(0, 0, 0), c->back, -1), side = along(along(vec(0, 0, 0), c->right, x), c->up, y);
    int i, k, found = -1;
    if (c->ortho) o = along(o, side, 1);
    else d = along(d, side, 1);
    for (i = 0; i < count; ++i) {
        const winzigizmo_transform *t = &objects[i].transform;
        vec3 rel = along(o, t->position, -1);
        float scale[3], t0 = 0, t1 = 1e30f;
        scale[0] = t->scale.x; scale[1] = t->scale.y; scale[2] = t->scale.z;
        for (k = 0; k < 3; ++k) { /* slabs of the oriented box */
            vec3 a = winzigizmo_quat_rotate(t->orientation, vec((float)(k == 0), (float)(k == 1), (float)(k == 2)));
            float p = dot3(a, rel), q = dot3(a, d), e = fabsf(scale[k]) * 0.5f, n, f;
            if (fabsf(q) < 1e-7f) { if (fabsf(p) > e) t1 = -1; continue; }
            n = (-e - p) / q; f = (e - p) / q;
            if (n > f) { float s = n; n = f; f = s; }
            if (n > t0) t0 = n;
            if (f < t1) t1 = f;
        }
        if (t0 <= t1 && t0 < best) { best = t0; found = i; }
    }
    return found;
}

#endif /* SCENE_H */
