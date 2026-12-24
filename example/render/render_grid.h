/* render_grid - the endless grid on the ground, one unit per cell.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef RENDER_GRID_H
#define RENDER_GRID_H

#include "render.h"

typedef struct grid_renderer { unsigned program; int view, proj, middle; } grid_renderer;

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

static const char grid_fragment_shader[] =
    "#version 330\n"
    "in vec2 v_at;\n"
    "uniform vec3 middle;\n"
    "out vec4 result;\n"
    "void main() {\n"
    "    vec2 pixel = max(fwidth(v_at), 1e-6);\n" /* units */
    "    vec2 thin = 1.0 - min(abs(fract(v_at - 0.5) - 0.5) / pixel, 1.0);\n"
    "    vec2 main_line = 1.0 - min(max(abs(v_at) / pixel - 0.5, 0.0), 1.0);\n"
    "    thin *= 1.0 - smoothstep(0.15, 0.6, pixel);\n" /* too many lines become a grey area */
    "    float fade = 1.0 - smoothstep(0.3, 0.95, distance(v_at, middle.xy) / middle.z);\n"
    "    float dark = max(main_line.x, main_line.y), light = max(thin.x, thin.y) * 0.5;\n"
    "    result = vec4(mix(vec3(0.62, 0.60, 0.60), vec3(0.22, 0.20, 0.20), dark), max(light, dark) * fade);\n"
    "}\n";

static int render_grid_create(grid_renderer *r, const renderer *base)
{
    r->program = render_program(base, grid_vertex_shader, grid_fragment_shader);
    if (!r->program) return 0;
    r->view = base->GetUniformLocation(r->program, "view");
    r->proj = base->GetUniformLocation(r->program, "proj");
    r->middle = base->GetUniformLocation(r->program, "middle");
    return 1;
}

/* Between render_begin() and render_end(), after the cubes */
static void render_grid(const grid_renderer *r, const renderer *base, const camera *cam)
{
    const vec3 *at = cam->ortho ? &cam->target : &cam->eye;
    base->UseProgram(r->program);
    base->UniformMatrix4fv(r->view, 1, 0, cam->view);
    base->UniformMatrix4fv(r->proj, 1, 0, base->proj_down);
    base->Uniform3f(r->middle, at->x, at->z, 500);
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
