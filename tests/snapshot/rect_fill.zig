const std = @import("std");
const helper = @import("helper.zig");
const c = @cImport({
    @cInclude("pdfcanvas.h");
});

test "snapshot: rect_fill.pdf" {
    const path = "zig-out/test-artifacts/generated_rect_fill.pdf";
    const allocator = std.testing.allocator;
    const io = std.testing.io;
    try helper.ensureDir(io, "zig-out/test-artifacts/");
    try generate_rect_fill(path);
    try helper.expectFileEquals(allocator, io, path, "tests/golden/rect_fill.pdf");
}

fn generate_rect_fill(path: []const u8) !void {
    const pdf = c.pdfcanvas_create(path.ptr);
    c.pdfcanvas_begin_page(pdf, 600, 400);

    c.pdfcanvas_set_fill_rgb(pdf, 1, 0, 0); //red stroke
    c.pdfcanvas_set_line_width(pdf, 2);

    c.pdfcanvas_rect(pdf, 0, 0, 300, 200);
    c.pdfcanvas_fill(pdf);

    c.pdfcanvas_end_page(pdf);
    c.pdfcanvas_destroy(pdf);
}
