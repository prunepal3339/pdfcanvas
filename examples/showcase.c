
#include "pdfcanvas.h"
#include <math.h>
#include <stdio.h>

#define PI 3.14159265358979323846f

#define PAGE_W 612.0f
#define PAGE_H 792.0f

static void line(pdfcanvas_t *ctx,
                 float x1, float y1,
                 float x2, float y2)
{
    pdfcanvas_begin_path(ctx);
    pdfcanvas_move_to(ctx, x1, y1);
    pdfcanvas_line_to(ctx, x2, y2);
    pdfcanvas_stroke(ctx);
}

static void rect(pdfcanvas_t *ctx,
                 float x, float y,
                 float w, float h)
{
    pdfcanvas_rect(ctx, x, y, w, h);
    pdfcanvas_fill(ctx);
}

static void circle(pdfcanvas_t *ctx,
                   float x, float y, float r)
{
    const float k = 0.55228475f * r;

    pdfcanvas_begin_path(ctx);

    pdfcanvas_move_to(ctx, x + r, y);

    pdfcanvas_curve_to(ctx,
        x + r, y + k,
        x + k, y + r,
        x, y + r);

    pdfcanvas_curve_to(ctx,
        x - k, y + r,
        x - r, y + k,
        x - r, y);

    pdfcanvas_curve_to(ctx,
        x - r, y - k,
        x - k, y - r,
        x, y - r);

    pdfcanvas_curve_to(ctx,
        x + k, y - r,
        x + r, y - k,
        x + r, y);

    pdfcanvas_close_path(ctx);
    pdfcanvas_fill(ctx);
}

static void setup(pdfcanvas_t *ctx)
{
    pdfcanvas_set_line_cap(ctx, PDFCANVAS_LINECAP_ROUND);
    pdfcanvas_set_line_join(ctx, PDFCANVAS_LINEJOIN_ROUND);
    pdfcanvas_set_miter_limit(ctx, 4.0f);
}

/* --------------------------------------------------
   PAGE 1: MULTI-SERIES LINE CHART
   -------------------------------------------------- */

static void line_chart(pdfcanvas_t *ctx)
{
    pdfcanvas_begin_page(ctx, PAGE_W, PAGE_H);
    setup(ctx);

    const float left = 75.0f;
    const float right = 550.0f;
    const float bottom = 130.0f;
    const float top = 650.0f;

    /* Plot background */
    pdfcanvas_set_fill_rgb(ctx, 1.0f, 1.0f, 1.0f);
    rect(ctx, left, bottom, right - left, top - bottom);

    /* Horizontal grid */
    pdfcanvas_set_stroke_rgb(ctx, 0.82f, 0.85f, 0.89f);
    pdfcanvas_set_line_width(ctx, 0.5f);

    for (int i = 0; i <= 10; i++) {
        float y = bottom + i * (top - bottom) / 10.0f;
        line(ctx, left, y, right, y);
    }

    /* Vertical grid */
    for (int i = 0; i <= 10; i++) {
        float x = left + i * (right - left) / 10.0f;
        line(ctx, x, bottom, x, top);
    }

    /* Axes */
    pdfcanvas_set_stroke_rgb(ctx, 0.09f, 0.17f, 0.30f);
    pdfcanvas_set_line_width(ctx, 1.8f);

    line(ctx, left, bottom, right, bottom);
    line(ctx, left, bottom, left, top);

    /* Sine wave */
    pdfcanvas_set_stroke_rgb(ctx, 0.16f, 0.47f, 0.71f);
    pdfcanvas_set_line_width(ctx, 2.5f);

    pdfcanvas_begin_path(ctx);

    for (int i = 0; i <= 300; i++) {
        float t = (float)i / 300.0f;
        float x = left + t * (right - left);
        float y = bottom + (top - bottom) *
                  (0.5f + 0.35f * sinf(t * 4.0f * PI));

        if (i == 0)
            pdfcanvas_move_to(ctx, x, y);
        else
            pdfcanvas_line_to(ctx, x, y);
    }

    pdfcanvas_stroke(ctx);

    /* Cosine wave */
    pdfcanvas_set_stroke_rgb(ctx, 0.95f, 0.52f, 0.25f);
    pdfcanvas_set_line_width(ctx, 2.5f);

    pdfcanvas_begin_path(ctx);

    for (int i = 0; i <= 300; i++) {
        float t = (float)i / 300.0f;
        float x = left + t * (right - left);
        float y = bottom + (top - bottom) *
                  (0.5f + 0.35f * cosf(t * 4.0f * PI));

        if (i == 0)
            pdfcanvas_move_to(ctx, x, y);
        else
            pdfcanvas_line_to(ctx, x, y);
    }

    pdfcanvas_stroke(ctx);

    pdfcanvas_end_page(ctx);
}

/* --------------------------------------------------
   PAGE 2: GROUPED BAR CHART
   -------------------------------------------------- */

static void bar_chart(pdfcanvas_t *ctx)
{
    pdfcanvas_begin_page(ctx, PAGE_W, PAGE_H);
    setup(ctx);

    const float left = 75.0f;
    const float right = 550.0f;
    const float bottom = 140.0f;
    const float top = 650.0f;

    /* Background */
    pdfcanvas_set_fill_rgb(ctx, 1.0f, 1.0f, 1.0f);
    rect(ctx, left, bottom, right - left, top - bottom);

    /* Grid */
    pdfcanvas_set_stroke_rgb(ctx, 0.82f, 0.85f, 0.89f);
    pdfcanvas_set_line_width(ctx, 0.6f);

    for (int i = 0; i <= 10; i++) {
        float y = bottom + i * (top - bottom) / 10.0f;
        line(ctx, left, y, right, y);
    }

    /* Axes */
    pdfcanvas_set_stroke_rgb(ctx, 0.09f, 0.17f, 0.30f);
    pdfcanvas_set_line_width(ctx, 1.8f);

    line(ctx, left, bottom, right, bottom);
    line(ctx, left, bottom, left, top);

    /* Example data */
    const float a[] = {0.45f, 0.72f, 0.60f, 0.90f, 0.55f};
    const float b[] = {0.65f, 0.48f, 0.82f, 0.68f, 0.88f};

    const float bar_width = 23.0f;
    const float gap = 8.0f;

    for (int i = 0; i < 5; i++) {
        float gx = 105.0f + i * 90.0f;

        float h1 = a[i] * 440.0f;
        float h2 = b[i] * 440.0f;

        /* First series */
        pdfcanvas_set_fill_rgb(ctx, 0.16f, 0.47f, 0.71f);
        rect(ctx, gx, bottom, bar_width, h1);

        /* Second series */
        pdfcanvas_set_fill_rgb(ctx, 0.13f, 0.65f, 0.63f);
        rect(ctx, gx + bar_width + gap, bottom, bar_width, h2);
    }

    pdfcanvas_set_stroke_rgb(ctx, 0.18f, 0.22f, 0.29f);
    pdfcanvas_set_line_width(ctx, 1.2f);
    line(ctx, left, bottom, right, bottom);

    pdfcanvas_end_page(ctx);
}

/* --------------------------------------------------
   PAGE 3: SCATTER PLOT
   -------------------------------------------------- */

static void scatter_plot(pdfcanvas_t *ctx)
{
    pdfcanvas_begin_page(ctx, PAGE_W, PAGE_H);
    setup(ctx);

    const float left = 75.0f;
    const float right = 550.0f;
    const float bottom = 130.0f;
    const float top = 650.0f;

    pdfcanvas_set_fill_rgb(ctx, 1.0f, 1.0f, 1.0f);
    rect(ctx, left, bottom, right - left, top - bottom);

    /* Grid */
    pdfcanvas_set_stroke_rgb(ctx, 0.82f, 0.85f, 0.89f);
    pdfcanvas_set_line_width(ctx, 0.5f);

    for (int i = 0; i <= 10; i++) {
        float x = left + i * (right - left) / 10.0f;
        float y = bottom + i * (top - bottom) / 10.0f;

        line(ctx, x, bottom, x, top);
        line(ctx, left, y, right, y);
    }

    /* Axes */
    pdfcanvas_set_stroke_rgb(ctx, 0.09f, 0.17f, 0.30f);
    pdfcanvas_set_line_width(ctx, 1.8f);

    line(ctx, left, bottom, right, bottom);
    line(ctx, left, bottom, left, top);

    /* Sample data */
    const float points[][2] = {
        {0.08f, 0.18f},
        {0.15f, 0.25f},
        {0.21f, 0.31f},
        {0.28f, 0.27f},
        {0.35f, 0.43f},
        {0.42f, 0.39f},
        {0.48f, 0.52f},
        {0.55f, 0.48f},
        {0.62f, 0.61f},
        {0.70f, 0.58f},
        {0.76f, 0.73f},
        {0.84f, 0.69f},
        {0.91f, 0.85f}
    };

    /* Trend line */
    pdfcanvas_set_stroke_rgb(ctx, 0.95f, 0.52f, 0.25f);
    pdfcanvas_set_line_width(ctx, 2.0f);

    line(ctx,
         left + 0.05f * (right - left),
         bottom + 0.15f * (top - bottom),
         left + 0.95f * (right - left),
         bottom + 0.85f * (top - bottom));

    /* Data points */
    pdfcanvas_set_fill_rgb(ctx, 0.16f, 0.47f, 0.71f);

    for (int i = 0; i < 13; i++) {
        float x = left + points[i][0] * (right - left);
        float y = bottom + points[i][1] * (top - bottom);

        circle(ctx, x, y, 5.5f);
    }

    pdfcanvas_end_page(ctx);
}

/* --------------------------------------------------
   PAGE 4: BEZIER CURVE SHOWCASE
   -------------------------------------------------- */

static void bezier_showcase(pdfcanvas_t *ctx)
{
    pdfcanvas_begin_page(ctx, PAGE_W, PAGE_H);
    setup(ctx);

    pdfcanvas_set_fill_rgb(ctx, 1.0f, 1.0f, 1.0f);
    rect(ctx, 0.0f, 0.0f, PAGE_W, PAGE_H);


    /* Curve 1 */
    pdfcanvas_set_stroke_rgb(ctx, 0.16f, 0.47f, 0.71f);
    pdfcanvas_set_line_width(ctx, 4.0f);

    pdfcanvas_begin_path(ctx);
    pdfcanvas_move_to(ctx, 80.0f, 180.0f);
    pdfcanvas_curve_to(ctx,
                       180.0f, 700.0f,
                       430.0f, 700.0f,
                       530.0f, 180.0f);
    pdfcanvas_stroke(ctx);

    /* Curve 2 */
    pdfcanvas_set_stroke_rgb(ctx, 0.13f, 0.65f, 0.63f);
    pdfcanvas_set_line_width(ctx, 3.0f);

    pdfcanvas_begin_path(ctx);
    pdfcanvas_move_to(ctx, 80.0f, 500.0f);
    pdfcanvas_curve_to(ctx,
                       200.0f, 100.0f,
                       410.0f, 100.0f,
                       530.0f, 500.0f);
    pdfcanvas_stroke(ctx);

    pdfcanvas_end_page(ctx);
}

/* --------------------------------------------------
   MAIN
   -------------------------------------------------- */

int main(void)
{
    pdfcanvas_t *ctx = pdfcanvas_create("showcase.pdf");

    if (ctx == NULL) {
        fprintf(stderr, "Could not create PDF\n");
        return 1;
    }

    line_chart(ctx);
    bar_chart(ctx);
    scatter_plot(ctx);
    bezier_showcase(ctx);

    pdfcanvas_destroy(ctx);

    printf("Generated showcase.pdf\n");

    return 0;
}
