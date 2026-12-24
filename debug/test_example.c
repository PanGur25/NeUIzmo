/* Test of the example without a window and without OpenGL: a mouse that is only numbers, as in the
 * tests of Neuklear. Build and run it with debug\test.bat.
 *
 * Public domain <http://unlicense.org>
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NK_IMPLEMENTATION
#define NK_SYSTEM_IMPLEMENTATION
#include "neuklear_all.h"
#define NK_GIZMO_IMPLEMENTATION
#include "nk_gizmo.h"

#include "../example/viewport.h"
#include "../example/panels/graph_editor.h"

static int failures, checks;
#define CHECK(e) do { ++checks; if (!(e)) { ++failures; \
    printf("  FAILED %s:%d: %s\n", __FILE__, __LINE__, #e); } } while (0)
#define CLOSE(a, b) (fabsf((a) - (b)) < 0.001f)

#include "stage.h"

static vec3 place(void) { return objects[0].transform.position; }

/* A point of the view where a handle for X is, found by going away from the middle of the cube */
static struct nk_vec2 find_x_handle(void)
{
    vec3 to = along(along(place(), cam.eye, -1), vec(1, 0, 0), 1); /* from the eye to a point beside the cube */
    vec3 from = along(place(), cam.eye, -1);
    float k = shown.area.h * 0.5f * cam.proj[5];
    float x0 = dot3(from, cam.right) / -dot3(from, cam.back) * k, y0 = dot3(from, cam.up) / -dot3(from, cam.back) * k;
    float x1 = dot3(to, cam.right) / -dot3(to, cam.back) * k, y1 = dot3(to, cam.up) / -dot3(to, cam.back) * k;
    float length = hypotf(x1 - x0, y1 - y0), r;
    struct nk_vec2 at = nk_vec2(0, 0);
    for (r = 60; r < 110; r += 3) {
        at.x = shown.area.x + shown.area.w / 2 + x0 + (x1 - x0) / length * r;
        at.y = shown.area.y + shown.area.h / 2 - y0 - (y1 - y0) / length * r;
        go(at.x, at.y, 0);
        if (winzigizmo_is_over(&gizmo)) return at;
    }
    CHECK(!"no handle for X");
    return at;
}

static void test_drag(void)
{
    struct nk_vec2 at;
    printf("a drag of the gizmo, and Escape\n");
    start();
    at = find_x_handle();
    go(at.x, at.y, LEFT);
    go(at.x, at.y, LEFT); /* the gizmo takes the mouse in the frame after the press */
    CHECK(winzigizmo_is_using(&gizmo));
    go(at.x + 60, at.y + 15, LEFT);
    CHECK(place().x > 0.3f && CLOSE(place().y, 0) && CLOSE(place().z, 0));
    escape = 1;
    go(at.x + 60, at.y + 15, LEFT);
    escape = 0;
    CHECK(CLOSE(place().x, 0) && !winzigizmo_is_using(&gizmo));
    go(at.x + 60, at.y + 15, 0);
    CHECK(CLOSE(place().x, 0));
    finish();
}

/* The mouse is hidden and stays in its place, however far it is moved */
static void test_flight(void)
{
    const struct nk_mouse *mouse = &ctx.input.mouse;
    float x, y, yaw;
    vec3 eye;
    int i;
    printf("free flight\n");
    start();
    x = shown.area.x + 100;
    y = shown.area.y + 60;
    go(x, y, 0);
    go(x, y, RIGHT);
    CHECK(shown.navigation.fly && mouse->grabbed);
    yaw = cam.yaw;
    eye = cam.eye;
    for (i = 0; i < 300; ++i) { /* far more than the view is wide */
        go(x + 5, y, RIGHT);
        CHECK(mouse->grabbed && mouse->pos.x == x && mouse->pos.y == y);
    }
    CHECK(fabsf(cam.yaw - yaw + 300 * 5 * TURN_SPEED) < 0.01f);
    CHECK(CLOSE(cam.eye.x, eye.x) && CLOSE(cam.eye.y, eye.y) && CLOSE(cam.eye.z, eye.z));
    go(x, y, 0);
    go(x, y, 0);
    CHECK(!shown.navigation.fly && !mouse->grabbed && mouse->pos.x == x);
    yaw = cam.yaw;
    go(x + 50, y, 0);
    CHECK(mouse->pos.x == x + 50 && cam.yaw == yaw);
    finish();
}

/* The list with the colours is over the view: what happens in it is not for the gizmo */
static void test_list_over_view(void)
{
    struct nk_rect list;
    const struct nk_window *window;
    int x, y, count = 0;
    printf("an open list over the view\n");
    start();
    graph_place = nk_rect(shown.area.x + shown.area.w / 2 - 60, shown.area.y + 20, 336, 328);
    nk_window_set_bounds(&ctx, "Graph Editor", graph_place);
    go(5, 5, 0);
    window = nk_window_find(&ctx, "Graph Editor");
    CHECK(window != NULL);
    for (y = 60; y < 300 && !window->popup.active; y += 12) /* the list of the first colour */
        click(graph_place.x + 90, graph_place.y + (float)y);
    CHECK(window->popup.active);
    if (window->popup.active) {
        list = window->popup.win->bounds;
        for (y = 10; y < (int)list.h; y += 30)
            for (x = 10; x < (int)list.w; x += 30, ++count) {
                go(list.x + (float)x, list.y + (float)y, 0);
                CHECK(!winzigizmo_is_over(&gizmo));
                go(list.x + (float)x, list.y + (float)y, LEFT);
                go(list.x + (float)x, list.y + (float)y, LEFT);
                CHECK(!winzigizmo_is_using(&gizmo) && !shown.axes.held);
                go(list.x + (float)x, list.y + (float)y, 0);
            }
        CHECK(count > 9 && window->popup.active);
        CHECK(CLOSE(place().x, 0) && CLOSE(place().y, 0) && CLOSE(place().z, 0));
    }
    finish();
}

/* A click on the ball Y looks from above */
static void test_axes(void)
{
    vec3 ball;
    int i;
    printf("the view axes\n");
    start();
    ball = axes_place(&shown.axes, &cam, 1);
    click(ball.x, ball.y);
    for (i = 0; i < 100; ++i) go(5, 5, 0);
    CHECK(CLOSE(cam.pitch, RAD(90)) && !cam.turning);
    finish();
}

int main(void)
{
    test_drag();
    test_flight();
    test_list_over_view();
    test_axes();
    printf("%d checks, %d failed\n", checks, failures);
    return failures != 0;
}
