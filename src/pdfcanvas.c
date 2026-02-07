#define _CRT_SECURE_NO_WARNINGS
#include "pdfcanvas.h"

#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>

#include <stdio.h>
#include <stdint.h>


/* internal definitions */

struct pdfcanvas {
    FILE* out;

    uint32_t next_obj;

    long* xref;
    size_t xref_len;
    size_t xref_cap;

    /* Page state */
    char* content;
    size_t content_len;
    size_t content_cap;

    uint32_t pages_obj;
    uint32_t catalog_obj;

    uint32_t current_page_obj;
    uint32_t current_content_obj;

    float page_width;
    float page_height;

    /* Page references */
    uint32_t* page_refs;
    size_t page_refs_len;
    size_t page_refs_cap;
};

void pdf_write_obj_begin(struct pdfcanvas* ctx, uint32_t obj);
void pdf_write_obj_end(struct pdfcanvas* ctx);
uint32_t pdf_new_obj(struct pdfcanvas* ctx);
void pdf_write_xref_and_trailer(struct pdfcanvas* ctx);

void pdf_buf_printf(struct pdfcanvas* ctx, const char* fmt, ...);


/* ---------------- Internal helpers ---------------- */

static void xref_push(struct pdfcanvas* ctx, long off) {
    if (ctx->xref_len == ctx->xref_cap) {
        ctx->xref_cap = ctx->xref_cap ? ctx->xref_cap * 2 : 64;
        ctx->xref = realloc(ctx->xref, ctx->xref_cap * sizeof(long));
    }
    ctx->xref[ctx->xref_len++] = off;
}

uint32_t pdf_new_obj(struct pdfcanvas* ctx) {
    return ctx->next_obj++;
}

void pdf_write_obj_begin(struct pdfcanvas* ctx, uint32_t obj) {
    long off = ftell(ctx->out);
    xref_push(ctx, off);
    fprintf(ctx->out, "%u 0 obj\n", obj);
}

void pdf_write_obj_end(struct pdfcanvas* ctx) {
    fprintf(ctx->out, "endobj\n");
}

void pdf_buf_printf(struct pdfcanvas* ctx, const char* fmt, ...) {
    char tmp[512];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(tmp, sizeof(tmp), fmt, ap);
    va_end(ap);

    if (ctx->content_len + (size_t)n + 1 > ctx->content_cap) {
        ctx->content_cap = (ctx->content_cap + n) * 2 + 1024;
        ctx->content = realloc(ctx->content, ctx->content_cap);
    }

    memcpy(ctx->content + ctx->content_len, tmp, (size_t)n);
    ctx->content_len += (size_t)n;
    ctx->content[ctx->content_len] = 0;
}

void pdf_write_xref_and_trailer(struct pdfcanvas* ctx) {
    long xref_pos = ftell(ctx->out);

    fprintf(ctx->out, "xref\n");
    fprintf(ctx->out, "0 %zu\n", ctx->xref_len + 1);
    fprintf(ctx->out, "0000000000 65535 f \n");

    for (size_t i = 0; i < ctx->xref_len; i++) {
        fprintf(ctx->out, "%010ld 00000 n \n", ctx->xref[i]);
    }

    fprintf(ctx->out,
        "trailer\n"
        "<< /Size %zu\n"
        "   /Root %u 0 R >>\n"
        "startxref\n"
        "%ld\n"
        "%%%%EOF\n",
        ctx->xref_len + 1,
        ctx->catalog_obj,
        xref_pos);
}

/* ---------------- Public API ---------------- */

pdfcanvas_t* pdfcanvas_create(const char* path) {
    struct pdfcanvas* ctx = calloc(1, sizeof(*ctx));

    if(ctx == NULL){
        fprintf(stderr, "Failed to create pdf context.\n");
        exit(-1);
    }
    ctx->out = fopen(path, "wb");
    ctx->next_obj = 1;

    if (ctx->out == NULL) {
        fprintf(stderr, "Failed to open file: %s\n", path);
        exit(-1);
    }

    fprintf(ctx->out, "%%PDF-1.7\n");

    ctx->pages_obj = pdf_new_obj(ctx);
    ctx->catalog_obj = pdf_new_obj(ctx);

    ctx->page_refs = NULL;
    ctx->page_refs_len = 0;
    ctx->page_refs_cap = 0;

    return ctx;
}

void pdfcanvas_destroy(pdfcanvas_t* ctx) {
    /* Write Pages object */
    pdf_write_obj_begin(ctx, ctx->pages_obj);
    fprintf(ctx->out,
        "<< /Type /Pages\n"
        "   /Kids [");
    for (size_t i = 0; i < ctx->page_refs_len; i++) {
        fprintf(ctx->out, "%u 0 R ", ctx->page_refs[i]);
    }
    fprintf(ctx->out,
        "]\n"
        "   /Count %zu >>\n",
        ctx->page_refs_len);
    pdf_write_obj_end(ctx);

    /* Write Catalog */
    pdf_write_obj_begin(ctx, ctx->catalog_obj);
    fprintf(ctx->out,
        "<< /Type /Catalog\n"
        "   /Pages %u 0 R >>\n",
        ctx->pages_obj);
    pdf_write_obj_end(ctx);

    pdf_write_xref_and_trailer(ctx);

    fclose(ctx->out);
    free(ctx->content);
    free(ctx->xref);
    free(ctx->page_refs);
    free(ctx);
}

void pdfcanvas_begin_page(pdfcanvas_t* ctx, float w, float h) {
    ctx->page_width = w;
    ctx->page_height = h;
    ctx->content_len = 0;

    ctx->current_page_obj = pdf_new_obj(ctx);
    ctx->current_content_obj = pdf_new_obj(ctx);
}

void pdfcanvas_end_page(pdfcanvas_t* ctx) {
    /* Content stream */
    pdf_write_obj_begin(ctx, ctx->current_content_obj);
    fprintf(ctx->out,
        "<< /Length %zu >>\n"
        "stream\n", ctx->content_len);
    fwrite(ctx->content, 1, ctx->content_len, ctx->out);
    fprintf(ctx->out, "\nendstream\n");
    pdf_write_obj_end(ctx);

    /* Page object */
    pdf_write_obj_begin(ctx, ctx->current_page_obj);
    fprintf(ctx->out,
        "<< /Type /Page\n"
        "   /Parent %u 0 R\n"
        "   /MediaBox [0 0 %.2f %.2f]\n"
        "   /Contents %u 0 R\n"
        "   /Resources << >> >>\n",
        ctx->pages_obj,
        ctx->page_width,
        ctx->page_height,
        ctx->current_content_obj);
    pdf_write_obj_end(ctx);

    /* Store page reference */
    if (ctx->page_refs_len == ctx->page_refs_cap) {
        ctx->page_refs_cap = ctx->page_refs_cap ? ctx->page_refs_cap * 2 : 4;
        ctx->page_refs = realloc(ctx->page_refs, ctx->page_refs_cap * sizeof(uint32_t));
    }
    ctx->page_refs[ctx->page_refs_len++] = ctx->current_page_obj;
}

/* State */
void pdfcanvas_save(pdfcanvas_t* ctx) { pdf_buf_printf(ctx, "q\n"); }
void pdfcanvas_restore(pdfcanvas_t* ctx) { pdf_buf_printf(ctx, "Q\n"); }

/* Transforms */
void pdfcanvas_translate(pdfcanvas_t* ctx, float tx, float ty) {
    pdf_buf_printf(ctx, "1 0 0 1 %.3f %.3f cm\n", tx, ty);
}
void pdfcanvas_scale(pdfcanvas_t* ctx, float sx, float sy) {
    pdf_buf_printf(ctx, "%.3f 0 0 %.3f 0 0 cm\n", sx, sy);
}
void pdfcanvas_rotate(pdfcanvas_t* ctx, float r) {
    float c = cosf(r), s = sinf(r);
    pdf_buf_printf(ctx, "%.3f %.3f %.3f %.3f 0 0 cm\n", c, s, -s, c);
}

/* Path */
void pdfcanvas_begin_path(pdfcanvas_t* ctx) { (void)ctx; }
void pdfcanvas_move_to(pdfcanvas_t* ctx, float x, float y) {
    pdf_buf_printf(ctx, "%.3f %.3f m\n", x, y);
}
void pdfcanvas_line_to(pdfcanvas_t* ctx, float x, float y) {
    pdf_buf_printf(ctx, "%.3f %.3f l\n", x, y);
}
void pdfcanvas_curve_to(pdfcanvas_t* ctx,
                         float x1,float y1,float x2,float y2,float x3,float y3) {
    pdf_buf_printf(ctx, "%.3f %.3f %.3f %.3f %.3f %.3f c\n",
        x1,y1,x2,y2,x3,y3);
}
void pdfcanvas_close_path(pdfcanvas_t* ctx) {
    pdf_buf_printf(ctx, "h\n");
}
void pdfcanvas_rect(pdfcanvas_t* ctx, float x, float y, float w, float h) {
    pdf_buf_printf(ctx, "%.3f %.3f %.3f %.3f re\n", x, y, w, h);
}

/* Paint */
void pdfcanvas_set_stroke_rgb(pdfcanvas_t* ctx, float r,float g,float b) {
    pdf_buf_printf(ctx, "%.3f %.3f %.3f RG\n", r,g,b);
}
void pdfcanvas_set_fill_rgb(pdfcanvas_t* ctx, float r,float g,float b) {
    pdf_buf_printf(ctx, "%.3f %.3f %.3f rg\n", r,g,b);
}
void pdfcanvas_set_line_width(pdfcanvas_t* ctx, float w) {
    pdf_buf_printf(ctx, "%.3f w\n", w);
}

/* Line properties */
void pdfcanvas_set_line_cap(pdfcanvas_t* ctx, pdfcanvas_linecap_t cap) {
    pdf_buf_printf(ctx, "%d J\n", cap);
}
void pdfcanvas_set_line_join(pdfcanvas_t* ctx, pdfcanvas_linejoin_t join) {
    pdf_buf_printf(ctx, "%d j\n", join);
}
void pdfcanvas_set_miter_limit(pdfcanvas_t* ctx, float limit) {
    pdf_buf_printf(ctx, "%.3f M\n", limit);
}

/* Raw PDF commands */
void pdfcanvas_emit_raw(pdfcanvas_t* ctx, const char* raw) {
    pdf_buf_printf(ctx, "%s\n", raw);
}

void pdfcanvas_stroke(pdfcanvas_t* ctx) { pdf_buf_printf(ctx, "S\n"); }
void pdfcanvas_fill(pdfcanvas_t* ctx) { pdf_buf_printf(ctx, "f\n"); }
void pdfcanvas_fill_stroke(pdfcanvas_t* ctx) { pdf_buf_printf(ctx, "B\n"); }
