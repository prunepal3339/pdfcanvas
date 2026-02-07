#include "pdfcanvas.h"

int main(void) {
    pdfcanvas_t* pdf = pdfcanvas_create("out.pdf");
    pdfcanvas_begin_page(pdf, 600, 400);
    
    pdfcanvas_set_fill_rgb(pdf, 1, 0, 0);
    pdfcanvas_set_line_width(pdf, 2);

    pdfcanvas_rect(pdf, 0, 0, 300, 200);
    pdfcanvas_fill(pdf);

    pdfcanvas_end_page(pdf);
    pdfcanvas_destroy(pdf);
}
//zig cc examples/rect_fill.c -Iinclude -Lzig-out/lib -lc -lpdfcanvas -o rect_fill
//./rect_fill
