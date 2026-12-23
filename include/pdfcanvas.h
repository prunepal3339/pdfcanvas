#ifndef PDFCANVAS_H
#define PDFCANVAS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct pdfcanvas pdfcanvas_t;
typedef struct pdf_text_state pdf_text_state_t;

struct pdf_text_state{
    int in_text_object;
    char current_font[32];
    float font_size;

    float text_x;
    float text_y;

    float leading;
};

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

void pdfcanvas_rect(pdfcanvas_t* ctx, float x, float y, float w, float h);

/* Paint */
void pdfcanvas_set_stroke_rgb(pdfcanvas_t* ctx, float r, float g, float b);
void pdfcanvas_set_fill_rgb(pdfcanvas_t* ctx, float r, float g, float b);
void pdfcanvas_set_line_width(pdfcanvas_t* ctx, float w);

void pdfcanvas_stroke(pdfcanvas_t* ctx);
void pdfcanvas_fill(pdfcanvas_t* ctx);
void pdfcanvas_fill_stroke(pdfcanvas_t* ctx);

/* styles */
typedef enum {
    PDFCANVAS_LINECAP_BUTT = 0,
    PDFCANVAS_LINECAP_ROUND = 1,
    PDFCANVAS_LINECAP_SQUARE = 2
} pdfcanvas_linecap_t;
typedef enum {
    PDFCANVAS_LINEJOIN_MITER = 0,
    PDFCANVAS_LINEJOIN_ROUND = 1,
    PDFCANVAS_LINEJOIN_BEVEL = 2
} pdfcanvas_linejoin_t;

void pdfcanvas_set_line_cap(pdfcanvas_t* ctx, pdfcanvas_linecap_t cap);
void pdfcanvas_set_line_join(pdfcanvas_t* ctx, pdfcanvas_linejoin_t join);
void pdfcanvas_set_miter_limit(pdfcanvas_t* ctx, float limit);

void pdfcanvas_emit_raw(pdfcanvas_t* ctx, const char* raw);


/* Text Rendering Support */

int pdfcanvas_set_font(pdfcanvas_t* ctx, const char* font_name);

void pdfcanvas_begin_text(pdfcanvas_t* ctx);
void pdfcanvas_end_text(pdfcanvas_t* ctx);

void pdfcanvas_text_set_font_size(pdfcanvas_t* ctx, float size);
void pdfcanvas_text_set_position(pdfcanvas_t* ctx, float x, float y);
void pdfcanvas_text_set_leading(pdfcanvas_t* ctx, float leading);
void pdfcanvas_text_new_line(pdfcanvas_t* ctx);

void pdfcanvas_show_text(pdfcanvas_t* ctx, const char* text);

void pdfcanvas_draw_text(pdfcanvas_t* ctx, const char* text, float x, float y);

#ifdef __cplusplus
}
#endif

#endif
