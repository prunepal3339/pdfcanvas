const std = @import("std");
const helper = @import("helper.zig");
const c = @cImport({
    @cInclude("pdfcanvas.h");
});

test "snapshot: red_line_stroke.pdf" {
    const path = "zig-out/test-artifacts/generated_red_line_stroke.pdf";
    const allocator = std.testing.allocator;
    const io = std.testing.io;
    try helper.ensureDir(io, "zig-out/test-artifacts/");
    try generate_red_line_stroke(path);
    try helper.expectFileEquals(allocator, io, path, "tests/golden/red_line_stroke.pdf");
}

fn generate_red_line_stroke(path: []const u8) !void {
    const pdf = c.pdfcanvas_create(path.ptr);
    c.pdfcanvas_begin_page(pdf, 600, 400);

    c.pdfcanvas_set_stroke_rgb(pdf, 1, 0, 0); //red stroke
    c.pdfcanvas_set_line_width(pdf, 3);

    c.pdfcanvas_move_to(pdf, 50, 50);
    c.pdfcanvas_line_to(pdf, 300, 300);

    c.pdfcanvas_stroke(pdf);

    c.pdfcanvas_end_page(pdf);
    c.pdfcanvas_destroy(pdf);
}
