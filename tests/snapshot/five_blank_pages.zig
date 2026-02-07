const std = @import("std");
const helper = @import("helper.zig");
const c = @cImport({
    @cInclude("pdfcanvas.h");
});

test "snapshot: five_blank_pages.pdf" {
    const path = "zig-out/test-artifacts/generated_rect_fill.pdf";
    const allocator = std.testing.allocator;
    const io = std.testing.io;
    try helper.ensureDir(io, "zig-out/test-artifacts/");
    try generate_five_blank_pages(path);
    try helper.expectFileEquals(allocator, io, path, "tests/golden/five_blank_pages.pdf");
}

fn generate_five_blank_pages(path: []const u8) !void {
    const pdf = c.pdfcanvas_create(path.ptr);

    c.pdfcanvas_begin_page(pdf, 600, 400);
    c.pdfcanvas_end_page(pdf);
    c.pdfcanvas_begin_page(pdf, 500, 100);
    c.pdfcanvas_end_page(pdf);
    c.pdfcanvas_begin_page(pdf, 530, 800);
    c.pdfcanvas_end_page(pdf);
    c.pdfcanvas_begin_page(pdf, 600, 400);
    c.pdfcanvas_end_page(pdf);
    c.pdfcanvas_begin_page(pdf, 500, 100);
    c.pdfcanvas_end_page(pdf);

    c.pdfcanvas_destroy(pdf);
}
