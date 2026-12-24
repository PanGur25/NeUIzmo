/* timeline - the sequencer, with curves inside of a row, and the curve editor alone.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef TIMELINE_H
#define TIMELINE_H

#define NK_SEQUENCER_IMPLEMENTATION
#include "modules/sequencer/nk_sequencer.h"

#define TIMELINE_KINDS 4

typedef struct timeline {
    struct nk_sequence_item kinds[TIMELINE_KINDS]; /* what the button + offers */
    struct nk_sequencer sequencer;
    struct nk_curve curves[3];
    struct nk_curve_editor editor;
} timeline;

/* Three curves with something to see */
static void timeline_fill(struct nk_curve *x, struct nk_curve *y, struct nk_curve *z)
{
    nk_curve_add(x, nk_vec2(0, 0.1f)); nk_curve_add(x, nk_vec2(25, 0.8f)); nk_curve_add(x, nk_vec2(60, 0.4f));
    nk_curve_add(y, nk_vec2(0, 0.5f)); nk_curve_add(y, nk_vec2(35, 0.2f)); nk_curve_add(y, nk_vec2(60, 0.7f));
    nk_curve_add(z, nk_vec2(0, 0.9f)); nk_curve_add(z, nk_vec2(15, 0.3f)); nk_curve_add(z, nk_vec2(60, 0.1f));
}

static void timeline_create(timeline *t)
{
    static const struct { const char *name; int start, end; } rows[TIMELINE_KINDS] = {
        { "Camera", 5, 30 }, { "Cube", 0, 60 }, { "Light", 30, 45 }, { "Sound", 20, 55 }
    };
    static const char *names[3] = { "X", "Y", "Z" };
    const struct nk_color colors[3] = { nk_rgb(235, 80, 95), nk_rgb(135, 210, 55), nk_rgb(70, 140, 245) };
    struct nk_curve *inside[3];
    int i, k;

    nk_sequencer_init(&t->sequencer, 0, 500);
    for (i = 0; i < TIMELINE_KINDS; ++i) {
        struct nk_sequence_item *item;
        nk_sequence_item_init(&t->kinds[i], rows[i].name, 0, 20);
        item = nk_sequencer_add(&t->sequencer, &t->kinds[i]);
        item->start = rows[i].start;
        item->end = rows[i].end;
        if (i != 1) continue;
        for (k = 0; k < 3; ++k) inside[k] = nk_sequence_item_curve(item, names[k], colors[k]);
        timeline_fill(inside[0], inside[1], inside[2]);
        nk_curve_editor_fit(&item->editor, item->curves, item->curve_count);
    }
    t->sequencer.kinds = t->kinds;
    t->sequencer.kind_count = TIMELINE_KINDS;
    t->sequencer.frame = 15;
    nk_sequencer_look_at(&t->sequencer, 0, 70);

    for (k = 0; k < 3; ++k) nk_curve_init(&t->curves[k], names[k], colors[k], (enum nk_curve_kind)k);
    timeline_fill(&t->curves[0], &t->curves[1], &t->curves[2]);
    nk_curve_editor_init(&t->editor);
    nk_curve_editor_fit(&t->editor, t->curves, 3);
}

static void draw_sequencer(struct nk_context *ctx, timeline *t)
{
    nk_sequencer_frames(ctx, &t->sequencer);
    nk_layout_row_dynamic(ctx, 220, 1);
    nk_sequencer_show(ctx, "sequencer", &t->sequencer);
}

static void draw_curves(struct nk_context *ctx, timeline *t)
{
    nk_layout_row_dynamic(ctx, 220, 1);
    nk_curve_editor_show(ctx, &t->editor, t->curves, 3);
}

#endif /* TIMELINE_H */
