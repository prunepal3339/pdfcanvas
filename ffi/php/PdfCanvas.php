<?php

final class PdfCanvas
{
    private static ?FFI $ffi = null;
    private FFI\CData $ctx;

    private static function ffi(): FFI
    {
        $declarations = file_get_contents( __DIR__ . '/lib/pdfcanvas.h' );
        if (self::$ffi === null) {
            self::$ffi = FFI::cdef($declarations, __DIR__ . '/lib/libpdfcanvas.so');
        }

        return self::$ffi;
    }

    public function __construct(string $path)
    {
        $ffi = self::ffi();
        $this->ctx = $ffi->pdfcanvas_create($path);

        if ($this->ctx === null) {
            throw new RuntimeException("Failed to create pdfcanvas context");
        }
    }

    public function __destruct()
    {
        if (isset($this->ctx)) {
            self::ffi()->pdfcanvas_destroy($this->ctx);
        }
    }

    public function beginPage(float $w, float $h): void
    {
        self::ffi()->pdfcanvas_begin_page($this->ctx, $w, $h);
    }
    public function endPage(): void
    {
        self::ffi()->pdfcanvas_end_page($this->ctx);
    }
    public function save(): void
    {
        self::ffi()->pdfcanvas_save($this->ctx);
    }
    public function restore(): void
    {
        self::ffi()->pdfcanvas_restore($this->ctx);
    }
    public function translate(float $tx, float $ty): void
    {
        self::ffi()->pdfcanvas_translate($this->ctx, $tx, $ty);
    }
    public function scale(float $sx, float $sy): void
    {
        self::ffi()->pdfcanvas_scale($this->ctx, $sx, $sy);
    }
    public function rotate(float $radian): void
    {
        self::ffi()->pdfcanvas_rotate($this->ctx, $radian);
    }
    public function beginPath(): void
    {
        self::ffi()->pdfcanvas_begin_path($this->ctx);
    }
    public function closePath(): void
    {
        self::ffi()->pdfcanvas_close_path($this->ctx);
    }
    public function moveTo(float $x, float $y): void
    {
        self::ffi()->pdfcanvas_move_to($this->ctx, $x, $y);
    }
    public function lineTo(float $x, float $y): void
    {
        self::ffi()->pdfcanvas_line_to($this->ctx, $x, $y);
    }
    public function curveTo(float $x1, float $y1, float $x2, float $y2, float $x3, float $y3): void
    {
        self::ffi()->pdfcanvas_curve_to($this->ctx, $x1, $y1, $x2, $y2, $x3, $y3);
    }
    public function rect(float $x, float $y, float $w, float $h): void
    {
        self::ffi()->pdfcanvas_rect($this->ctx, $x, $y, $w, $h);
    }

    
    public function setStrokeRGB(float $r, float $g, float $b): void
    {
        self::ffi()->pdfcanvas_set_stroke_rgb($this->ctx, $r, $g, $b);
    }
    public function setFillRGB(float $r, float $g, float $b): void
    {
        self::ffi()->pdfcanvas_set_fill_rgb($this->ctx, $r, $g, $b);
    }
    public function setLineWidth(float $w): void
    {
        self::ffi()->pdfcanvas_set_line_width($this->ctx, $w);
    }

    public function stroke(): void
    {
        self::ffi()->pdfcanvas_stroke($this->ctx);
    }
    public function fill(): void
    {
        self::ffi()->pdfcanvas_fill($this->ctx);
    }
    public function fillStroke(): void
    {
        self::ffi()->pdfcanvas_fill_stroke($this->ctx);
    }

    public function setLineCap(pdfcanvas_linecap_t $cap): void
    {
        self::ffi()->pdfcanvas_set_line_cap($this->ctx, $cap);
    }
    public function setLineJoin(pdfcanvas_linejoin_t $join): void
    {
        self::ffi()->pdfcanvas_set_line_join($this->ctx, $join);
    }
    public function setMiterLimit(float $limit): void
    {
        self::ffi()->pdfcanvas_set_miter_limit($this->ctx, $limit);
    }

    public function emitRaw(string $raw): void
    {
        self::ffi()->pdfcanvas_emit_raw($this->ctx, $raw);
    }
}
