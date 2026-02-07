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

    const snapshot_tests = b.addTest(.{ .root_module = b.createModule(.{ .link_libc = true, .optimize = optimize, .target = b.graph.host, .root_source_file = b.path("tests/snapshot/test.zig") }) });
    snapshot_tests.root_module.addIncludePath(b.path("include"));
    snapshot_tests.root_module.linkLibrary(libpdfcanvas);

    const run_snapshot_tests = b.addRunArtifact(snapshot_tests);
    const test_step = b.step("test-snapshot", "Run snapshot tests");
    test_step.dependOn(&run_snapshot_tests.step);
}
