/* render - draws the scene with OpenGL 3.3 core.
 *
 * The window and its context come from Neuklear, which also gives the
 * addresses of the functions, so not even a header of OpenGL is needed.
 *
 * The scene goes into a texture that the interface shows as a picture. The first row of
 * such a texture is the upper one, so everything here is drawn upside down.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef RENDER_H
#define RENDER_H

#include "../scene.h"

#include <stdio.h>

#ifndef APIENTRY /* how the functions are called; Windows has it */
#define APIENTRY
#endif

#define RENDER_SAMPLES 4

#define RENDER_FUNCTIONS(F) \
    F(void, Disable, (unsigned what)) \
    F(void, DepthMask, (unsigned char on)) \
    F(void, BlendFuncSeparate, (unsigned from, unsigned to, unsigned from_alpha, unsigned to_alpha)) \
    F(void, Viewport, (int x, int y, int w, int h)) \
    F(void, ClearColor, (float r, float g, float b, float a)) \
    F(void, Clear, (unsigned what)) \
    F(void, Enable, (unsigned what)) \
    F(unsigned, CreateShader, (unsigned type)) \
    F(void, ShaderSource, (unsigned shader, int count, const char *const *text, const int *lengths)) \
    F(void, CompileShader, (unsigned shader)) \
    F(void, DeleteShader, (unsigned shader)) \
    F(unsigned, CreateProgram, (void)) \
    F(void, DeleteProgram, (unsigned program)) \
    F(void, AttachShader, (unsigned program, unsigned shader)) \
    F(void, LinkProgram, (unsigned program)) \
    F(void, GetProgramiv, (unsigned program, unsigned name, int *value)) \
    F(void, GetProgramInfoLog, (unsigned program, int size, int *length, char *log)) \
    F(void, UseProgram, (unsigned program)) \
    F(int, GetUniformLocation, (unsigned program, const char *name)) \
    F(void, Uniform1f, (int place, float x)) \
    F(void, Uniform2f, (int place, float x, float y)) \
    F(void, Uniform3f, (int place, float x, float y, float z)) \
    F(void, UniformMatrix4fv, (int place, int count, unsigned char transpose, const float *m)) \
    F(void, GenVertexArrays, (int count, unsigned *arrays)) \
    F(void, DeleteVertexArrays, (int count, const unsigned *arrays)) \
    F(void, BindVertexArray, (unsigned array)) \
    F(void, DrawArrays, (unsigned mode, int first, int count)) \
    F(void, GenFramebuffers, (int count, unsigned *names)) \
    F(void, DeleteFramebuffers, (int count, const unsigned *names)) \
    F(void, BindFramebuffer, (unsigned target, unsigned name)) \
    F(unsigned, CheckFramebufferStatus, (unsigned target)) \
    F(void, FramebufferRenderbuffer, (unsigned target, unsigned place, unsigned kind, unsigned name)) \
    F(void, BlitFramebuffer, (int x0, int y0, int x1, int y1, int u0, int v0, int u1, int v1, \
        unsigned what, unsigned filter)) \
    F(void, GenRenderbuffers, (int count, unsigned *names)) \
    F(void, DeleteRenderbuffers, (int count, const unsigned *names)) \
    F(void, BindRenderbuffer, (unsigned target, unsigned name)) \
    F(void, GenTextures, (int count, unsigned *names)) \
    F(void, DeleteTextures, (int count, const unsigned *names)) \
    F(void, BindTexture, (unsigned target, unsigned name)) \
    F(void, TexImage2D, (unsigned target, int level, int inside, int w, int h, int border, unsigned format, \
        unsigned type, const void *data)) \
    F(void, TexParameteri, (unsigned target, unsigned name, int value)) \
    F(void, FramebufferTexture2D, (unsigned target, unsigned place, unsigned kind, unsigned name, int level)) \
    F(void, RenderbufferStorageMultisample, (unsigned target, int samples, unsigned format, int w, int h))

/* The names of OpenGL that are used here */
enum {
    R_TRIANGLES = 0x0004,
    R_COLOR_BUFFER_BIT = 0x4000, R_DEPTH_BUFFER_BIT = 0x0100,
    R_DEPTH_TEST = 0x0B71, R_BLEND = 0x0BE2,
    R_ONE = 1, R_SRC_ALPHA = 0x0302, R_ONE_MINUS_SRC_ALPHA = 0x0303,
    R_NEAREST = 0x2600, R_LINEAR = 0x2601,
    R_TEXTURE_2D = 0x0DE1, R_RGBA = 0x1908, R_UNSIGNED_BYTE = 0x1401,
    R_TEXTURE_MAG_FILTER = 0x2800, R_TEXTURE_MIN_FILTER = 0x2801,
    R_TEXTURE_WRAP_S = 0x2802, R_TEXTURE_WRAP_T = 0x2803, R_CLAMP_TO_EDGE = 0x812F,
    R_RGBA8 = 0x8058, R_DEPTH_COMPONENT24 = 0x81A6,
    R_FRAGMENT_SHADER = 0x8B30, R_VERTEX_SHADER = 0x8B31, R_LINK_STATUS = 0x8B82,
    R_READ_FRAMEBUFFER = 0x8CA8, R_DRAW_FRAMEBUFFER = 0x8CA9,
    R_FRAMEBUFFER_COMPLETE = 0x8CD5, R_FRAMEBUFFER = 0x8D40, R_RENDERBUFFER = 0x8D41,
    R_COLOR_ATTACHMENT0 = 0x8CE0, R_DEPTH_ATTACHMENT = 0x8D00
};

#define RENDER_MEMBER(result, name, arguments) result (APIENTRY *name) arguments;

typedef struct renderer {
    RENDER_FUNCTIONS(RENDER_MEMBER)
    unsigned program, vertices;
    unsigned frame, buffers[2]; /* the picture while it is drawn: colour and depth, smoothed */
    unsigned finished, picture; /* the finished one and its texture */
    int width, height;
    float proj_down[16];        /* the projection upside down */
    int view, proj, model, scale, selected; /* places of the uniforms */
} renderer;

/* The 36 corners of the cube are calculated from their number, so there is no buffer */
static const char render_vertex_shader[] =
    "#version 330\n"
    "uniform mat4 model, view, proj;\n"
    "out vec3 v_local;\n"
    "flat out vec3 v_color;\n"
    "void main() {\n"
    "    int side = gl_VertexID / 6, corner = gl_VertexID % 6;\n"
    "    float out_side = side < 3 ? 1.0 : -1.0;\n"
    "    vec3 at = vec3(corner == 1 || corner == 2 || corner == 4,\n"
    "                   corner == 2 || corner == 4 || corner == 5, 0.5) - 0.5;\n"
    "    v_color = vec3(0.50, 0.50, 0.67);\n"
    "    at.z = 0.5 * out_side;\n"
    "    if (side % 3 == 1) { at = at.yzx; v_color = vec3(0.50, 0.67, 0.50); }\n"
    "    if (side % 3 == 2) { at = at.zxy; v_color = vec3(0.67, 0.50, 0.50); }\n"
    "    v_local = at;\n"
    "    gl_Position = proj * view * model * vec4(at, 1);\n"
    "}\n";

static const char render_fragment_shader[] =
    "#version 330\n"
    "in vec3 v_local;\n"
    "flat in vec3 v_color;\n"
    "uniform vec3 scale;\n"
    "uniform float selected;\n"
    "out vec4 result;\n"
    "void main() {\n"
    "    vec3 edge = (0.5 - abs(v_local)) * abs(scale);\n" /* distance to each face, world units */
    "    float a = min(edge.x, min(edge.y, edge.z));\n"
    "    float b = edge.x + edge.y + edge.z - a - max(edge.x, max(edge.y, edge.z));\n" /* second smallest */
    "    float rim = 1.0 - smoothstep(0.015, 0.015 + fwidth(b), b);\n"
    "    result = vec4(mix(v_color, vec3(1.0, 0.95, 0.8), rim * mix(0.12, 0.75, selected)), 1);\n"
    "}\n";

static void render_add_shader(const renderer *r, unsigned program, unsigned type, const char *text)
{
    unsigned shader = r->CreateShader(type);
    r->ShaderSource(shader, 1, &text, NULL);
    r->CompileShader(shader);
    r->AttachShader(program, shader);
    r->DeleteShader(shader); /* it lives as long as the program */
}

/* Returns 0 on failure */
static unsigned render_program(const renderer *r, const char *vertex, const char *fragment)
{
    unsigned program = r->CreateProgram();
    int linked = 0;
    render_add_shader(r, program, R_VERTEX_SHADER, vertex);
    render_add_shader(r, program, R_FRAGMENT_SHADER, fragment);
    r->LinkProgram(program);
    r->GetProgramiv(program, R_LINK_STATUS, &linked);
    if (!linked) {
        char log[1024] = "";
        r->GetProgramInfoLog(program, sizeof log, NULL, log);
        fprintf(stderr, "%s\n", log);
        r->DeleteProgram(program);
        return 0;
    }
    return program;
}

/* Takes the functions into the structure r */
#define RENDER_LOAD(result, name, arguments) \
    found = nk_system_gl_function("gl" #name); \
    if (!found) { fprintf(stderr, "OpenGL function missing: gl" #name "\n"); return 0; } \
    r->name = (result (APIENTRY *) arguments)found;

/* Call it after nk_system_open_gl(). Returns 0 on failure. */
static int render_create(renderer *r)
{
    nk_system_gl_proc found;
    memset(r, 0, sizeof *r);
    RENDER_FUNCTIONS(RENDER_LOAD)
    r->program = render_program(r, render_vertex_shader, render_fragment_shader);
    if (!r->program) return 0;
    r->view = r->GetUniformLocation(r->program, "view");
    r->proj = r->GetUniformLocation(r->program, "proj");
    r->model = r->GetUniformLocation(r->program, "model");
    r->scale = r->GetUniformLocation(r->program, "scale");
    r->selected = r->GetUniformLocation(r->program, "selected");
    r->GenVertexArrays(1, &r->vertices);
    r->GenFramebuffers(1, &r->frame);
    r->GenFramebuffers(1, &r->finished);
    r->GenTextures(1, &r->picture);
    r->GenRenderbuffers(2, r->buffers);
    r->Enable(R_DEPTH_TEST);
    return 1;
}

static void render_resize(renderer *r, int w, int h)
{
    static const unsigned formats[2] = { R_RGBA8, R_DEPTH_COMPONENT24 };
    static const unsigned places[2] = { R_COLOR_ATTACHMENT0, R_DEPTH_ATTACHMENT };
    int i;
    r->BindFramebuffer(R_FRAMEBUFFER, r->frame);
    for (i = 0; i < 2; ++i) {
        r->BindRenderbuffer(R_RENDERBUFFER, r->buffers[i]);
        r->RenderbufferStorageMultisample(R_RENDERBUFFER, RENDER_SAMPLES, formats[i], w, h);
        r->FramebufferRenderbuffer(R_FRAMEBUFFER, places[i], R_RENDERBUFFER, r->buffers[i]);
    }
    r->BindTexture(R_TEXTURE_2D, r->picture);
    r->TexImage2D(R_TEXTURE_2D, 0, R_RGBA8, w, h, 0, R_RGBA, R_UNSIGNED_BYTE, NULL);
    r->TexParameteri(R_TEXTURE_2D, R_TEXTURE_MIN_FILTER, R_LINEAR);
    r->TexParameteri(R_TEXTURE_2D, R_TEXTURE_MAG_FILTER, R_LINEAR);
    r->TexParameteri(R_TEXTURE_2D, R_TEXTURE_WRAP_S, R_CLAMP_TO_EDGE);
    r->TexParameteri(R_TEXTURE_2D, R_TEXTURE_WRAP_T, R_CLAMP_TO_EDGE);
    r->BindTexture(R_TEXTURE_2D, 0);
    r->BindFramebuffer(R_FRAMEBUFFER, r->finished);
    r->FramebufferTexture2D(R_FRAMEBUFFER, R_COLOR_ATTACHMENT0, R_TEXTURE_2D, r->picture, 0);
    r->BindFramebuffer(R_FRAMEBUFFER, r->frame);
    if (r->CheckFramebufferStatus(R_FRAMEBUFFER) != R_FRAMEBUFFER_COMPLETE)
        fprintf(stderr, "framebuffer is incomplete\n");
    r->width = w;
    r->height = h;
}

/* Opacity on or off. Such things are covered by others, but do not cover any themselves. */
static void render_blend(const renderer *r, int on)
{
    if (on) r->Enable(R_BLEND);
    else r->Disable(R_BLEND);
    r->BlendFuncSeparate(R_SRC_ALPHA, R_ONE_MINUS_SRC_ALPHA, R_ONE, R_ONE_MINUS_SRC_ALPHA);
    r->DepthMask(!on);
}

/* Between nk_system_begin_frame() and nk_system_end_frame(): render_begin(), everything
   that is in the picture, render_end(). */
static void render_begin(renderer *r, const camera *cam, int w, int h)
{
    int i;
    if (w != r->width || h != r->height) render_resize(r, w, h);
    memcpy(r->proj_down, cam->proj, sizeof r->proj_down);
    for (i = 0; i < 4; ++i) r->proj_down[i * 4 + 1] *= -1;
    r->BindFramebuffer(R_FRAMEBUFFER, r->frame);
    r->Viewport(0, 0, w, h);
    r->ClearColor(0.35f, 0.30f, 0.30f, 1);
    r->Clear(R_COLOR_BUFFER_BIT | R_DEPTH_BUFFER_BIT);
}

static void render_cubes(renderer *r, const camera *cam, int count, int selected)
{
    int i;
    r->UseProgram(r->program);
    r->UniformMatrix4fv(r->view, 1, 0, cam->view);
    r->UniformMatrix4fv(r->proj, 1, 0, r->proj_down);
    r->BindVertexArray(r->vertices);
    for (i = 0; i < count; ++i) {
        const winzigizmo_transform *t = &objects[i].transform;
        float model[16];
        winzigizmo_transform_to_matrix(t, model);
        r->UniformMatrix4fv(r->model, 1, 0, model);
        r->Uniform3f(r->scale, t->scale.x, t->scale.y, t->scale.z);
        r->Uniform1f(r->selected, count > 1 && i == selected ? 1.0f : 0.0f);
        r->DrawArrays(R_TRIANGLES, 0, 36);
    }
}

static void render_end(renderer *r)
{
    r->BindFramebuffer(R_READ_FRAMEBUFFER, r->frame);
    r->BindFramebuffer(R_DRAW_FRAMEBUFFER, r->finished);
    r->BlitFramebuffer(0, 0, r->width, r->height, 0, 0, r->width, r->height, R_COLOR_BUFFER_BIT, R_NEAREST);
    r->BindFramebuffer(R_FRAMEBUFFER, 0);
}

/* What is around the picture */
static void render_background(renderer *r, int w, int h)
{
    r->BindFramebuffer(R_FRAMEBUFFER, 0);
    r->Viewport(0, 0, w, h);
    r->ClearColor(0.45f, 0.40f, 0.40f, 1);
    r->Clear(R_COLOR_BUFFER_BIT);
}

static void render_destroy(renderer *r)
{
    r->DeleteRenderbuffers(2, r->buffers);
    r->DeleteFramebuffers(1, &r->frame);
    r->DeleteFramebuffers(1, &r->finished);
    r->DeleteTextures(1, &r->picture);
    r->DeleteVertexArrays(1, &r->vertices);
    r->DeleteProgram(r->program);
}

#endif /* RENDER_H */
