/* render_grid - the endless grid on the ground, as in Blender. A cell is one unit; when the camera
 * goes away, cells of 10, 100 units and so on take over.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef RENDER_GRID_H
#define RENDER_GRID_H

#include "render.h"

typedef struct grid_renderer { unsigned program; int view, proj, middle, cell; } grid_renderer;

static const char grid_vertex_shader[] =
    "#version 330\n"
    "uniform mat4 view, proj;\n"
    "uniform vec3 middle;\n" /* under the camera, z: how far the ground goes */
    "out vec2 v_at;\n"
    "void main() {\n"
    "    vec2 corner = vec2(gl_VertexID == 1 || gl_VertexID == 2 || gl_VertexID == 4,\n"
    "                       gl_VertexID == 2 || gl_VertexID == 4 || gl_VertexID == 5) * 2.0 - 1.0;\n"
    "    v_at = middle.xy + corner * middle.z;\n"
    "    gl_Position = proj * view * vec4(v_at.x, 0, v_at.y, 1);\n"
    "}\n";

/* All cells of a picture have the same size, far away they fade. Lines of both directions fade
   together, by the row of the picture: if each direction faded alone, those that run away from
   the viewer would stay longer and form a peak. */
static const char grid_fragment_shader[] =
    "#version 330\n"
    "in vec2 v_at;\n"
    "uniform mat4 proj;\n"
    "uniform vec3 middle;\n"
    "uniform vec2 cell;\n" /* units of the small cells, how strong they are; the large ones are 10 times larger */
    "out vec4 result;\n"
    "float lines(vec2 pixel, float size) {\n"
    "    vec2 p = pixel / size;\n"
    "    vec2 line = 1.0 - min(abs(fract(v_at / size - 0.5) - 0.5) / p, 1.0);\n"
    "    line = mix(line, min(p, 0.5), smoothstep(0.2, 0.5, p));\n" /* too dense to tell apart: an even tone */
    "    return max(line.x, line.y);\n"
    "}\n"
    "void main() {\n"
    "    vec2 pixel = max(fwidth(v_at), 1e-6);\n" /* units */
    "    vec2 main_line = 1.0 - min(max(abs(v_at) / pixel - 0.5, 0.0), 1.0);\n"
    "    float along = proj[3][3] > 0.5 ? length(dFdy(v_at)) : max(fwidth(1.0 / gl_FragCoord.w), length(dFdx(v_at)));\n"
    "    float dense = along / (cell.x * mix(10.0, 1.0, cell.y));\n" /* a pixel in cells, away from the viewer */
    "    float light = max(lines(pixel, cell.x) * cell.y, lines(pixel, cell.x * 10.0)) * 0.5;\n"
    "    float axis = max(main_line.x, main_line.y), far = sqrt(dense);\n" /* grows evenly with the distance */
    "    light *= min(1.25 * exp(-1.5 * far), 1.0) * (1.0 - axis);\n"
    "    float dark = axis * min(1.25 * exp(-1.2 * far), 1.0);\n"
    "    float fade = 1.0 - smoothstep(0.3, 0.95, distance(v_at, middle.xy) / middle.z);\n"
    "    result = vec4(mix(vec3(0.62, 0.60, 0.60), vec3(0.22, 0.20, 0.20), axis), max(light, dark) * fade);\n"
    "}\n";

static int render_grid_create(grid_renderer *r, const renderer *base)
{
    r->program = render_program(base, grid_vertex_shader, grid_fragment_shader);
    if (!r->program) return 0;
    r->view = base->GetUniformLocation(r->program, "view");
    r->proj = base->GetUniformLocation(r->program, "proj");
    r->middle = base->GetUniformLocation(r->program, "middle");
    r->cell = base->GetUniformLocation(r->program, "cell");
    return 1;
}

/* Up to this distance of the camera a cell is one unit */
#define GRID_NEAR 15.0f

/* Between render_begin() and render_end(), after the cubes */
static void render_grid(const grid_renderer *r, const renderer *base, const camera *cam)
{
    const vec3 *at = cam->ortho ? &cam->target : &cam->eye;
    float away = fmaxf(cam->distance, fabsf(cam->eye.y)), level = fmaxf(log10f(away / GRID_NEAR), 0);
    float small = 1 - fminf((level - floorf(level)) / 0.6f, 1);
    base->UseProgram(r->program);
    base->UniformMatrix4fv(r->view, 1, 0, cam->view);
    base->UniformMatrix4fv(r->proj, 1, 0, base->proj_down);
    base->Uniform3f(r->middle, at->x, at->z, 500);
    base->Uniform2f(r->cell, powf(10, floorf(level)), small);
    base->BindVertexArray(base->vertices);
    render_blend(base, 1);
    base->DrawArrays(R_TRIANGLES, 0, 6);
    render_blend(base, 0);
}

static void render_grid_destroy(grid_renderer *r, const renderer *base)
{
    base->DeleteProgram(r->program);
}

#endif /* RENDER_GRID_H */
