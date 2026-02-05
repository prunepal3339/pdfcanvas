const std = @import("std");

pub fn build(b: *std.Build) void {
    const optimize = b.standardOptimizeOption(.{});

    const is_shared = b.option(bool, "shared", "Build as a shared library") orelse false;

    const libpdfcanvas = b.addLibrary(.{
        .name = "pdfcanvas",
        .linkage = if (is_shared) .dynamic else .static,
        .root_module = b.createModule(.{ .target = b.graph.host, .optimize = optimize, .link_libc = true }),
    });

    const c_source_files = [_][]const u8{
        "src/pdfcanvas.c",
    };
    const c_flags = [_][]const u8{
        "-std=c11",
    };
    libpdfcanvas.root_module.addCSourceFiles(.{
        .files = &c_source_files,
        .flags = &c_flags,
    });
    libpdfcanvas.root_module.addIncludePath(b.path("include"));
    b.installArtifact(libpdfcanvas);
}
