
#include "pdfcanvas.h"

int main(void) {
    pdfcanvas_t* pdf = pdfcanvas_create("text_demo.pdf");

    const float width = 600;
    const float height = 400;

    pdfcanvas_begin_page(pdf, width, height);

    /* -------------------------------------------------
       1. Page border
    ------------------------------------------------- */

    pdfcanvas_set_stroke_rgb(pdf, 0.80f, 0.83f, 0.88f);
    pdfcanvas_set_line_width(pdf, 1.0f);

    pdfcanvas_rect(pdf, 25, 25, 550, 350);
    pdfcanvas_stroke(pdf);


    /* -------------------------------------------------
       2. Main heading
    ------------------------------------------------- */

    pdfcanvas_set_font(pdf, "Helvetica-Bold");
    pdfcanvas_begin_text(pdf);

    pdfcanvas_text_set_font_size(pdf, 28);
    pdfcanvas_set_fill_rgb(pdf, 0.10f, 0.20f, 0.38f);

    pdfcanvas_text_set_position(pdf, 50, 325);
    pdfcanvas_show_text(pdf, "PDF Text Rendering");

    pdfcanvas_end_text(pdf);


    /* -------------------------------------------------
       3. Subtitle
    ------------------------------------------------- */

    pdfcanvas_set_font(pdf, "Times-Roman");
    pdfcanvas_begin_text(pdf);

    pdfcanvas_text_set_font_size(pdf, 15);
    pdfcanvas_set_fill_rgb(pdf, 0.35f, 0.40f, 0.48f);

    pdfcanvas_text_set_position(pdf, 50, 300);
    pdfcanvas_show_text(pdf,
        "Exploring fonts, positioning and text operators.");

    pdfcanvas_end_text(pdf);


    /* -------------------------------------------------
       4. Section heading
    ------------------------------------------------- */

    pdfcanvas_set_font(pdf, "Helvetica-Bold");
    pdfcanvas_begin_text(pdf);

    pdfcanvas_text_set_font_size(pdf, 17);
    pdfcanvas_set_fill_rgb(pdf, 0.12f, 0.48f, 0.55f);

    pdfcanvas_text_set_position(pdf, 50, 255);
    pdfcanvas_show_text(pdf, "Understanding Text State");

    pdfcanvas_end_text(pdf);


    /* -------------------------------------------------
       5. Multiline paragraph
    ------------------------------------------------- */

    pdfcanvas_set_font(pdf, "Times-Roman");
    pdfcanvas_begin_text(pdf);

    pdfcanvas_text_set_font_size(pdf, 13);
    pdfcanvas_text_set_leading(pdf, 20);

    pdfcanvas_set_fill_rgb(pdf, 0.18f, 0.20f, 0.24f);

    pdfcanvas_text_set_position(pdf, 50, 225);

    pdfcanvas_show_text(pdf,
        "PDF text rendering is controlled by a collection");
    pdfcanvas_text_new_line(pdf);

    pdfcanvas_show_text(pdf,
        "of text operators that determine font, size,");
    pdfcanvas_text_new_line(pdf);

    pdfcanvas_show_text(pdf,
        "position and spacing between individual lines.");

    pdfcanvas_end_text(pdf);


    /* -------------------------------------------------
       6. Code example (monospaced font)
    ------------------------------------------------- */

    pdfcanvas_set_font(pdf, "Helvetica-Bold");
    pdfcanvas_begin_text(pdf);

    pdfcanvas_text_set_font_size(pdf, 14);
    pdfcanvas_set_fill_rgb(pdf, 0.10f, 0.20f, 0.38f);

    pdfcanvas_text_set_position(pdf, 50, 145);
    pdfcanvas_show_text(pdf, "Example PDF operators:");

    pdfcanvas_end_text(pdf);

    pdfcanvas_set_font(pdf, "Courier");
    pdfcanvas_begin_text(pdf);

    pdfcanvas_text_set_font_size(pdf, 12);
    pdfcanvas_set_fill_rgb(pdf, 0.25f, 0.30f, 0.36f);

    pdfcanvas_text_set_leading(pdf, 18);
    pdfcanvas_text_set_position(pdf, 65, 120);

    pdfcanvas_show_text(pdf, "BT");
    pdfcanvas_text_new_line(pdf);

    pdfcanvas_show_text(pdf, "/F1 12 Tf");
    pdfcanvas_text_new_line(pdf);

    pdfcanvas_show_text(pdf, "100 200 Td");
    pdfcanvas_text_new_line(pdf);

    pdfcanvas_show_text(pdf, "(Hello World) Tj");
    pdfcanvas_text_new_line(pdf);

    pdfcanvas_show_text(pdf, "ET");

    pdfcanvas_end_text(pdf);


    /* -------------------------------------------------
       7. Footer
    ------------------------------------------------- */

    pdfcanvas_set_font(pdf, "Helvetica");
    pdfcanvas_begin_text(pdf);

    pdfcanvas_text_set_font_size(pdf, 10);
    pdfcanvas_set_fill_rgb(pdf, 0.45f, 0.48f, 0.53f);

    pdfcanvas_text_set_position(pdf, 50, 45);
    pdfcanvas_show_text(pdf,
        "PDFCanvas | Text Rendering Demonstration");

    pdfcanvas_end_text(pdf);


    /* -------------------------------------------------
       Finish document
    ------------------------------------------------- */

    pdfcanvas_end_page(pdf);
    pdfcanvas_destroy(pdf);

    return 0;
}
