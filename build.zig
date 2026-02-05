const std = @import("std");

pub fn build(b: *std.Build) void {
    const optimize = b.standardOptimizeOption(.{});
    const libpdfcanvas = b.addLibrary(.{
        .name = "pdfcanvas",
        .linkage = .static,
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

    const exe = b.addExecutable(.{ .name = "basic", .root_module = b.createModule(.{
        .target = b.graph.host,
        .optimize = optimize,
        .link_libc = true,
    }) });

    const exe_source_files = [_][]const u8{
        "examples/basic.c",
    };
    exe.root_module.addCSourceFiles(.{
        .files = &exe_source_files,
    });
    exe.root_module.addIncludePath(b.path("include"));
    exe.root_module.linkLibrary(libpdfcanvas);
    b.installArtifact(exe); //
}
