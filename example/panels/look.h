/* look - the style of the interface, from a file beside the program.
 *
 * Public domain <http://unlicense.org>
 */
#ifndef LOOK_H
#define LOOK_H

#include <stdio.h>

/* Takes the look from styles/NAME.nks beside the program, a style sheet of Neuklear.
   Returns 0 if that failed; the interface then keeps the look it had. */
static int load_style(struct nk_context *ctx, const char *name)
{
    char file[80], *path, *text;
    nk_size size;
    int ok = 0;
    snprintf(file, sizeof file, "styles/%s.nks", name);
    path = nk_system_beside(file);
    text = path ? (char*)nk_system_read_file(path, &size) : NULL;
    if (text) ok = nk_style_load(ctx, text, size);
    nk_system_free(text);
    nk_system_free(path);
    return ok;
}

#endif /* LOOK_H */
