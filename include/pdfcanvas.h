#ifndef PDFCANVAS_H
#define PDFCANVAS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct pdfcanvas pdfcanvas_t;

/* Lifecycle */
pdfcanvas_t* pdfcanvas_create(const char* path);
void pdfcanvas_destroy(pdfcanvas_t* ctx);

/* Document */
void pdfcanvas_begin_page(pdfcanvas_t* ctx, float width, float height);
void pdfcanvas_end_page(pdfcanvas_t* ctx);

/* State */
void pdfcanvas_save(pdfcanvas_t* ctx);
void pdfcanvas_restore(pdfcanvas_t* ctx);

/* Transforms */
void pdfcanvas_translate(pdfcanvas_t* ctx, float tx, float ty);
void pdfcanvas_scale(pdfcanvas_t* ctx, float sx, float sy);
void pdfcanvas_rotate(pdfcanvas_t* ctx, float radians);

/* Path */
void pdfcanvas_begin_path(pdfcanvas_t* ctx);
void pdfcanvas_move_to(pdfcanvas_t* ctx, float x, float y);
void pdfcanvas_line_to(pdfcanvas_t* ctx, float x, float y);
void pdfcanvas_curve_to(pdfcanvas_t* ctx,
                         float x1, float y1,
                         float x2, float y2,
                         float x3, float y3);
void pdfcanvas_close_path(pdfcanvas_t* ctx);

/* Paint */
void pdfcanvas_set_stroke_rgb(pdfcanvas_t* ctx, float r, float g, float b);
void pdfcanvas_set_fill_rgb(pdfcanvas_t* ctx, float r, float g, float b);
void pdfcanvas_set_line_width(pdfcanvas_t* ctx, float w);

void pdfcanvas_stroke(pdfcanvas_t* ctx);
void pdfcanvas_fill(pdfcanvas_t* ctx);
void pdfcanvas_fill_stroke(pdfcanvas_t* ctx);

#ifdef __cplusplus
}
#endif

#endif
