const std = @import("std");

pub fn expectFileEquals(allocator: std.mem.Allocator, io: std.Io, generatedFilePath: []const u8, goldenFilePath: []const u8) !void {
    const generated = try readFileAlloc(allocator, io, generatedFilePath);
    defer allocator.free(generated);

    const expected = try readFileAlloc(allocator, io, goldenFilePath);
    defer allocator.free(expected);

    try std.testing.expect(std.mem.eql(u8, generated, expected));
}
pub fn ensureDir(io: std.Io, path: []const u8) !void {
    std.Io.Dir.cwd().createDirPath(io, path) catch |err| switch (err) {
        error.PathAlreadyExists => {}, //good for us.
        else => return err,
    };
}

fn readFileAlloc(allocator: std.mem.Allocator, io: std.Io, path: []const u8) ![]u8 {
    var file = try std.Io.Dir.cwd().openFile(io, path, .{});
    defer file.close(io);

    const stat = try file.stat(io); //must exists.
    const buf = try allocator.alloc(u8, stat.size);
    errdefer allocator.free(buf); //deallocation shall never fail.

    _ = try file.readPositionalAll(io, buf, 0);

    return buf;
}
