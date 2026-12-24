/* picture - a picture with two zoom sliders that choose which part of it is seen.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef PICTURE_H
#define PICTURE_H

#define NK_ZOOM_SLIDER_IMPLEMENTATION
#include "modules/zoom_slider/nk_zoom_slider.h"

#define PICTURE_SIZE 256

typedef struct picture {
    struct nk_image image;
    struct nk_zoom_slider across, down;
} picture;

static void picture_create(picture *v, struct nk_system *p)
{
    static unsigned char pixels[PICTURE_SIZE * PICTURE_SIZE * 4];
    int x, y, i;
    for (y = 0; y < PICTURE_SIZE; ++y)
        for (x = 0; x < PICTURE_SIZE; ++x) {
            float from_middle = hypotf((float)x - PICTURE_SIZE / 2, (float)y - PICTURE_SIZE / 2);
            unsigned char *pixel = &pixels[(y * PICTURE_SIZE + x) * 4];
            float light = (x / 16 + y / 16) % 2 ? 1.0f : 0.7f; /* squares, to see how large it is */
            for (i = 0; i < 3; ++i)
                pixel[i] = (unsigned char)(light * (140 + 100 * sinf(from_middle * 0.06f + (float)i * 2.1f)));
            pixel[3] = 255;
        }
    v->image = nk_system_add_image(p, pixels, PICTURE_SIZE, PICTURE_SIZE);
    nk_zoom_slider_init(&v->across);
    nk_zoom_slider_init(&v->down);
    v->across.smallest = v->down.smallest = 0.05f;
}

static void picture_row(struct nk_context *ctx, float height, float bar)
{
    nk_layout_row_template_begin(ctx, height);
    nk_layout_row_template_push_dynamic(ctx);
    nk_layout_row_template_push_static(ctx, bar);
    nk_layout_row_template_end(ctx);
}

static void draw_picture(struct nk_context *ctx, picture *v)
{
    const float bar = 16;
    struct nk_image *image = &v->image;
    image->w = image->h = PICTURE_SIZE;
    image->region[0] = (nk_ushort)(v->across.begin * PICTURE_SIZE);
    image->region[1] = (nk_ushort)(v->down.begin * PICTURE_SIZE);
    image->region[2] = (nk_ushort)((v->across.end - v->across.begin) * PICTURE_SIZE);
    image->region[3] = (nk_ushort)((v->down.end - v->down.begin) * PICTURE_SIZE);
    picture_row(ctx, 180, bar);
    nk_image(ctx, *image);
    nk_zoom_slider_vertical(ctx, &v->down);
    picture_row(ctx, bar, bar);
    nk_zoom_slider_horizontal(ctx, &v->across);
    nk_spacer(ctx);
}

#endif /* PICTURE_H */
