/* graph_editor - the window with the node editor of Neuklear: two colours and their mix.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef GRAPH_EDITOR_H
#define GRAPH_EDITOR_H

#define NK_NODE_EDITOR_IMPLEMENTATION
#include "modules/node_editor/nk_node_editor.h"

typedef struct graph_editor {
    struct nk_node_editor graph;
    struct nk_colorf colors[NK_NODE_EDITOR_NODES]; /* one for each place in graph.nodes */
} graph_editor;

static struct nk_colorf *graph_color(graph_editor *o, const struct nk_node *node)
{
    return &o->colors[node - o->graph.nodes];
}

/* A node with inputs mixes them, one without inputs is a colour to choose */
static struct nk_node *graph_add(graph_editor *o, struct nk_vec2 at, int inputs, struct nk_colorf color)
{
    struct nk_node *node = nk_node_editor_add(&o->graph, inputs ? "Mix" : "Color", nk_rect(at.x, at.y, 170, 90),
                                              inputs, 1);
    if (node) *graph_color(o, node) = color;
    return node;
}

/* Several nodes may be linked in a circle, so a mix takes what its inputs were a frame ago */
static void graph_mix(graph_editor *o, const struct nk_node *node)
{
    struct nk_colorf sum = { 0, 0, 0, 1 };
    int i, count = 0;
    for (i = 0; i < o->graph.link_count; ++i) {
        const struct nk_node_link *link = &o->graph.links[i];
        const struct nk_colorf *from;
        if (link->to_id != node->id) continue;
        from = graph_color(o, nk_node_editor_find(&o->graph, link->from_id));
        sum.r += from->r; sum.g += from->g; sum.b += from->b;
        ++count;
    }
    if (count) { sum.r /= (float)count; sum.g /= (float)count; sum.b /= (float)count; }
    *graph_color(o, node) = sum;
}

static void graph_node(struct nk_context *ctx, struct nk_node *node, float zoom, void *userdata)
{
    graph_editor *o = (graph_editor*)userdata;
    struct nk_colorf *color = graph_color(o, node);
    nk_layout_row_dynamic(ctx, 40 * zoom, 1);
    if (node->input_count) {
        graph_mix(o, node);
        nk_button_color(ctx, nk_rgb_cf(*color));
    } else if (nk_combo_begin_color(ctx, nk_rgb_cf(*color), nk_vec2(220, 220))) {
        nk_layout_row_dynamic(ctx, 200, 1);
        *color = nk_color_picker(ctx, *color, NK_RGB);
        nk_combo_end(ctx);
    }
}

static void graph_menu(struct nk_context *ctx, struct nk_node_editor *graph, struct nk_vec2 at, void *userdata)
{
    static const struct nk_colorf white = { 1, 1, 1, 1 };
    graph_editor *o = (graph_editor*)userdata;
    if (nk_contextual_item_label(ctx, "New color", NK_TEXT_LEFT)) graph_add(o, at, 0, white);
    if (nk_contextual_item_label(ctx, "New mix", NK_TEXT_LEFT)) graph_add(o, at, 2, white);
    if (graph->selected && nk_contextual_item_label(ctx, "Remove", NK_TEXT_LEFT))
        nk_node_editor_remove(graph, graph->selected->id);
}

static void graph_editor_create(graph_editor *o)
{
    static const struct nk_colorf red = { 0.90f, 0.35f, 0.30f, 1 }, blue = { 0.30f, 0.50f, 0.95f, 1 };
    const struct nk_node *a, *b, *mix;
    nk_node_editor_init(&o->graph);
    a = graph_add(o, nk_vec2(20, 15), 0, red);
    b = graph_add(o, nk_vec2(20, 120), 0, blue);
    mix = graph_add(o, nk_vec2(290, 67), 2, red);
    nk_node_editor_link(&o->graph, a->id, 0, mix->id, 0);
    nk_node_editor_link(&o->graph, b->id, 0, mix->id, 1);
    nk_node_editor_fit(&o->graph);
}

static void draw_graph_editor(struct nk_context *ctx, graph_editor *o, struct nk_rect place)
{
    if (nk_begin(ctx, "Graph Editor", place, NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_TITLE |
                 NK_WINDOW_MINIMIZABLE | NK_WINDOW_SCALABLE | NK_WINDOW_NO_SCROLLBAR)) {
        struct nk_node_program program;
        program.content = graph_node;
        program.menu = graph_menu;
        program.userdata = o;
        nk_layout_row_dynamic(ctx, 26, 1);
        if (nk_button_label(ctx, "Fit all nodes")) nk_node_editor_fit(&o->graph);
        nk_layout_row_dynamic(ctx, NK_MAX(nk_window_get_content_region(ctx).h - 45, 60), 1);
        if (nk_group_begin(ctx, "graph", NK_WINDOW_NO_SCROLLBAR)) {
            nk_node_editor_show(ctx, &o->graph, &program);
            nk_group_end(ctx);
        }
    }
    nk_end(ctx);
}

#endif /* GRAPH_EDITOR_H */
