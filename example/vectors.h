/* vectors - small math shared by the example.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef VECTORS_H
#define VECTORS_H

#include "winzigizmo.h"

#include <math.h>

#define DEMO_PI 3.14159265f
#define RAD(d) ((d) * DEMO_PI / 180)
#define DEG(r) ((r) * 180 / DEMO_PI)

typedef winzigizmo_vec3 vec3;

static vec3 vec(float x, float y, float z) { vec3 v; v.x = x; v.y = y; v.z = z; return v; }
static float dot3(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
/* a + b * k */
static vec3 along(vec3 a, vec3 b, float k) { return vec(a.x + b.x * k, a.y + b.y * k, a.z + b.z * k); }

/* Turns around X, then Y, then Z of the world, in degrees */
static vec3 angles_of(winzigizmo_quat q)
{
    float s = 2 * (q.w * q.y - q.z * q.x);
    s = s < -1 ? -1 : s > 1 ? 1 : s;
    return vec(DEG(atan2f(2 * (q.w * q.x + q.y * q.z), 1 - 2 * (q.x * q.x + q.y * q.y))), DEG(asinf(s)),
               DEG(atan2f(2 * (q.w * q.z + q.x * q.y), 1 - 2 * (q.y * q.y + q.z * q.z))));
}
static winzigizmo_quat from_angles(vec3 a)
{
    winzigizmo_quat x = winzigizmo_quat_axis_angle(vec(1, 0, 0), RAD(a.x));
    winzigizmo_quat y = winzigizmo_quat_axis_angle(vec(0, 1, 0), RAD(a.y));
    winzigizmo_quat z = winzigizmo_quat_axis_angle(vec(0, 0, 1), RAD(a.z));
    return winzigizmo_quat_mul(z, winzigizmo_quat_mul(y, x));
}

#endif /* VECTORS_H */
