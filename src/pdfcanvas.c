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

    // text references.
    pdf_text_state_t text;

    //track fonts (font registry).
    int font_count;
    struct {
        char name[32]; //Font name: (eg;)  Helvetica
        char alias[8]; //Font alias: //(eg;) F1
    } fonts[16];
};

static void pdf_write_obj_begin(struct pdfcanvas* ctx, uint32_t obj);
static void pdf_write_obj_end(struct pdfcanvas* ctx);
static uint32_t pdf_new_obj(struct pdfcanvas* ctx);
static void pdf_write_xref_and_trailer(struct pdfcanvas* ctx);

static void pdf_buf_printf(struct pdfcanvas* ctx, const char* fmt, ...);

static char* pdf_escape_string(const char*);

/* ---------------- Internal helpers ---------------- */

static void xref_push(struct pdfcanvas* ctx, long off) {
    if (ctx->xref_len == ctx->xref_cap) {
        ctx->xref_cap = ctx->xref_cap ? ctx->xref_cap * 2 : 64;
        ctx->xref = realloc(ctx->xref, ctx->xref_cap * sizeof(long));
    }
    ctx->xref[ctx->xref_len++] = off;
}

static uint32_t pdf_new_obj(struct pdfcanvas* ctx) {
    return ctx->next_obj++;
}

static void pdf_write_obj_begin(struct pdfcanvas* ctx, uint32_t obj) {
    long off = ftell(ctx->out);
    xref_push(ctx, off);
    fprintf(ctx->out, "%u 0 obj\n", obj);
}

static void pdf_write_obj_end(struct pdfcanvas* ctx) {
    fprintf(ctx->out, "endobj\n");
}

static void pdf_buf_printf(struct pdfcanvas* ctx, const char* fmt, ...) {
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

static void pdf_write_xref_and_trailer(struct pdfcanvas* ctx) {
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


static int pdf_is_base14_font(const char* font_name) {
    static const char* base14_fonts[] = {
        /* Courier */
        "Courier",
        "Courier-Bold",
        "Courier-Oblique",
        "Courier-BoldOblique",

        /* Helvetica */
        "Helvetica",
        "Helvetica-Bold",
        "Helvetica-Oblique",
        "Helvetica-BoldOblique",

        /* Times */
        "Times-Roman",
        "Times-Bold",
        "Times-Italic",
        "Times-BoldItalic",

        /* Symbol and Dingbats */
        "Symbol",
        "ZapfDingbats"
    };
    if (!font_name) return 0;

    const size_t count = sizeof(base14_fonts) / sizeof(base14_fonts[0]);

    for (size_t i = 0; i < count; i++) {
        if (strcmp(font_name, base14_fonts[i]) == 0) return 1;
    }

    return 0;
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
        "   /Resources <<\n",
        ctx->pages_obj,
        ctx->page_width,
        ctx->page_height,
        ctx->current_content_obj
    );

    /* ---- FONT RESOURCES ---- */
    if (ctx->font_count > 0) {
        fprintf(ctx->out, "      /Font <<\n");
        for (int i = 0; i < ctx->font_count; i++) {
            fprintf(ctx->out,
                "         /%s << /Type /Font /Subtype /Type1 /BaseFont /%s >>\n",
                ctx->fonts[i].alias,
                ctx->fonts[i].name
            );
        }

        fprintf(ctx->out, "      >>\n");
    }

    /* Close Resources + Page */
    fprintf(ctx->out, "   >>\n>>\n");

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

static int pdf_is_base14_font(const char* font_name) {
    static const char* base14_fonts[] = {
        /* Courier */
        "Courier",
        "Courier-Bold",
        "Courier-Oblique",
        "Courier-BoldOblique",

        /* Helvetica */
        "Helvetica",
        "Helvetica-Bold",
        "Helvetica-Oblique",
        "Helvetica-BoldOblique",

        /* Times */
        "Times-Roman",
        "Times-Bold",
        "Times-Italic",
        "Times-BoldItalic",

        /* Symbol and Dingbats */
        "Symbol",
        "ZapfDingbats"
    };
    if (!font_name)
        return 0;

    const size_t count =
        sizeof(base14_fonts) / sizeof(base14_fonts[0]);

    for (size_t i = 0; i < count; i++) {
        if (strcmp(font_name, base14_fonts[i]) == 0)
            return 1;
    }

    return 0;
}

/**
Stores the font name and,
Creates an alias (eg; F1, F2 etc) foreach font name registered inside pdfcanvas context.
struct {
    char name[32]; //Font name: (eg;)  Helvetica
    char alias[8]; //Font alias: F1
} fonts[16];
The newly created font alias gets stored inside text state machine (pdf_text_state) (via `current_font` field).
*/
int pdfcanvas_set_font(pdfcanvas_t* ctx, const char* font_name) {
    //check if font exists on the registry or not.
    for (int i = 0; i < ctx->font_count; i++) {
        if (strcmp(ctx->fonts[i].name, font_name) == 0) {
            strcpy(ctx->text.current_font, ctx->fonts[i].alias);
            return 0;
        }
    }
    if (!pdf_is_base14_font(font_name))
        return -1;

    if (ctx->font_count >= 16)
        return -1;

    //register new font.
    int id = ctx->font_count++;
    snprintf(ctx->fonts[id].alias, sizeof(ctx->fonts[id].alias), "F%d", id + 1);
    strcpy(ctx->fonts[id].name, font_name);

    strcpy(ctx->text.current_font, ctx->fonts[id].alias);

    return 0;
}

/**
Begin text marker.
Updates the text state machine to
 - indicate beginning of text rendering context.
 */
void pdfcanvas_begin_text(pdfcanvas_t* ctx) {
    if (ctx->text.in_text_object) return;
    pdf_buf_printf(ctx, "BT\n");
    ctx->text.in_text_object = 1;
}

/**
End text marker.
Updates the text state machine
 - to indicate end of text rendering context.
*/
void pdfcanvas_end_text(pdfcanvas_t* ctx) {
    if (!ctx->text.in_text_object) return;
    pdf_buf_printf(ctx, "ET\n");
    ctx->text.in_text_object = 0;
}
/**
Set the font size from this point onwards unless erased to default.
 */
void pdfcanvas_text_set_font_size(pdfcanvas_t* ctx, float size) {
    ctx->text.font_size = size;
    pdf_buf_printf(ctx, "/%s %.2f Tf\n", ctx->text.current_font, size);
}
/**
Sets the position where text is rendered.
*/
void pdfcanvas_text_set_position(pdfcanvas_t* ctx, float x, float y) {
    ctx->text.text_x = x;
    ctx->text.text_y = y;

    pdf_buf_printf(ctx, "%.2f %.2f Td\n", x, y);
}
/**
Sets the leading (the vertical space between adjacent lines of text).
*/
void pdfcanvas_text_set_leading(pdfcanvas_t* ctx, float leading) {
    ctx->text.leading = leading;

    pdf_buf_printf(ctx, "%.2f TL\n", leading);
}
/**
Adds a line break, starts after gutter left size offset.
*/
void pdfcanvas_text_new_line(pdfcanvas_t* ctx) {
    pdf_buf_printf(ctx, "T*\n");
}

void pdfcanvas_show_text(pdfcanvas_t* ctx, const char* text) {
    char* escaped = escape_pdf_string(text);
    pdf_buf_printf(ctx, "(%s) Tj\n", escaped);
    free(escaped);
}
/**
Draws text at the provided position (x, y).
*/
void pdfcanvas_draw_text(pdfcanvas_t* ctx, const char* text, float x, float y) {
    pdfcanvas_begin_text(ctx);
    pdfcanvas_text_set_position(ctx, x, y);
    pdfcanvas_show_text(ctx, text);
    pdfcanvas_end_text(ctx);
}

/**
Escape string characters that matches with PDF operators like (, ), \ and escape sequences.
*/
static char* pdf_escape_string(const char* str) {
    if (!str) return NULL;

    size_t len = strlen(str);
    size_t max_len = len * 2 + 1;

    char* out = (char*)malloc(max_len);
    if (!out) return NULL;

    size_t j = 0;

    for (size_t i = 0; i < len; i++) {
        char c = str[i];

        switch (c) {
            case '(':
            case ')':
            case '\\':
                out[j++] = '\\';
                out[j++] = c;
                break;

            case '\n':
                out[j++] = '\\';
                out[j++] = 'n';
                break;

            case '\r':
                out[j++] = '\\';
                out[j++] = 'r';
                break;

            case '\t':
                out[j++] = '\\';
                out[j++] = 't';
                break;

            default:
                out[j++] = c;
        }
    }

    out[j] = '\0';
    return out;
}
