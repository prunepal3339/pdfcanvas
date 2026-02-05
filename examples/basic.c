#include "pdfcanvas.h"

int main(void) {
    pdfcanvas_t* pdf = pdfcanvas_create("out.pdf");
    pdfcanvas_begin_page(pdf, 600, 400);
    
    pdfcanvas_set_stroke_rgb(pdf, 1, 0, 0);
    pdfcanvas_set_line_width(pdf, 3);

    pdfcanvas_move_to(pdf, 50, 50);
    pdfcanvas_line_to(pdf, 300, 300);
    pdfcanvas_stroke(pdf);

    pdfcanvas_end_page(pdf);
    pdfcanvas_destroy(pdf);
}