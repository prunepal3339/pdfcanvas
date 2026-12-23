#include "pdfcanvas.h"

int main(void) {
    pdfcanvas_t* pdf = pdfcanvas_create("out.pdf");

    float width = 600;
    float height = 400;

    pdfcanvas_begin_page(pdf, width, height);

    /* --- Text Rendering --- */
    pdfcanvas_set_font(pdf, "Helvetica");
    pdfcanvas_begin_text(pdf);
    pdfcanvas_text_set_font_size(pdf, 24);

    float x = width / 2;
    float y = height / 2;

    pdfcanvas_text_set_position(pdf, x, y);
    pdfcanvas_show_text(pdf, "Hello World");
    pdfcanvas_end_text(pdf);

    pdfcanvas_end_page(pdf);
    pdfcanvas_destroy(pdf);

    return 0;
}