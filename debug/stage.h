/* stage - the example with a mouse that is only numbers: one frame, moves, clicks. Part of
 * test_example.c.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef STAGE_H
#define STAGE_H

enum { LEFT = 1, RIGHT = 2 };

static struct nk_context ctx;
static struct nk_user_font font;
static winzigizmo gizmo;
static settings chosen;
static camera cam;
static view shown;
static graph_editor graph;
static struct nk_rect graph_place;
static int escape;

static float letter_width(nk_handle handle, float height, const char *text, int length)
{
    NK_UNUSED(handle); NK_UNUSED(text);
    return (float)length * height * 0.5f;
}

/* The mouse goes to a place; the buttons in "held" are down */
static void go(float x, float y, int held)
{
    struct nk_mouse *mouse = &ctx.input.mouse;
    nk_input_begin(&ctx);
    nk_input_motion(&ctx, (int)x, (int)y);
    if (mouse->grabbed) mouse->pos = mouse->prev; /* as the window layer does it */
    nk_input_button(&ctx, NK_BUTTON_LEFT, (int)mouse->pos.x, (int)mouse->pos.y, (held & LEFT) != 0);
    nk_input_button(&ctx, NK_BUTTON_RIGHT, (int)mouse->pos.x, (int)mouse->pos.y, (held & RIGHT) != 0);
    nk_input_end(&ctx);
    ctx.delta_time_seconds = 1 / 60.0f;
    draw_view(&ctx, &shown, &chosen, &gizmo, &cam, 1, nk_rect(372, 16, 892, 424), 1280, 800, 0, escape);
    draw_graph_editor(&ctx, &graph, graph_place);
    nk_clear(&ctx);
}

static void click(float x, float y)
{
    go(x, y, 0);
    go(x, y, LEFT);
    go(x, y, 0);
}

static void start(void)
{
    font.height = 17;
    font.width = letter_width;
    nk_init_default(&ctx, &font);
    memset(&shown, 0, sizeof shown);
    memset(&graph, 0, sizeof graph);
    shown.navigation.speed = 4;
    shown.axes.hot = -1;
    winzigizmo_init(&gizmo);
    settings_reset(&chosen);
    reset_scene();
    camera_reset(&cam);
    graph_editor_create(&graph);
    graph_place = nk_rect(928, 456, 336, 328);
    go(5, 5, 0);
    go(5, 5, 0);
}

static void finish(void)
{
    winzigizmo_free(&gizmo);
    nk_free(&ctx);
}

#endif /* STAGE_H */
