#include "pdfcanvas.h"

int main(void) {
    pdfcanvas_t* pdf = pdfcanvas_create("out.pdf");

    pdfcanvas_begin_page(pdf, 600, 400);
    pdfcanvas_end_page(pdf);
    pdfcanvas_begin_page(pdf, 500, 100);
    pdfcanvas_end_page(pdf);
    pdfcanvas_begin_page(pdf, 530, 800);
    pdfcanvas_end_page(pdf);
    pdfcanvas_begin_page(pdf, 600, 400);
    pdfcanvas_end_page(pdf);
    pdfcanvas_begin_page(pdf, 500, 100);
    pdfcanvas_end_page(pdf);

    pdfcanvas_destroy(pdf);
}
