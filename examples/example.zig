const std = @import("std");
const eigen = @import("eigen");

pub fn main() !void {
    var buffer: [4096]u8 = undefined;
    var file_writer = std.fs.File.stdout().writer(&buffer);
    const stdout = &file_writer.interface;

    try stdout.print("=== Eigen Zig Bindings Demo ===\n\n", .{});

    try stdout.print("--- Matrix2f ---\n", .{});
    const m2 = eigen.Matrix2f.init(1, 2, 3, 4);
    try stdout.print("Matrix:\n", .{});
    try stdout.print("  [{d:.2}, {d:.2}]\n", .{ m2.get(0, 0), m2.get(0, 1) });
    try stdout.print("  [{d:.2}, {d:.2}]\n", .{ m2.get(1, 0), m2.get(1, 1) });
    try stdout.print("Determinant: {d:.2}\n", .{m2.determinant()});

    if (m2.inverse()) |inv| {
        try stdout.print("Inverse:\n", .{});
        try stdout.print("  [{d:.2}, {d:.2}]\n", .{ inv.get(0, 0), inv.get(0, 1) });
        try stdout.print("  [{d:.2}, {d:.2}]\n\n", .{ inv.get(1, 0), inv.get(1, 1) });
    }

    try stdout.print("--- Vector3f ---\n", .{});
    const v1 = eigen.Vector3f.init(1, 0, 0);
    const v2 = eigen.Vector3f.init(0, 1, 0);
    try stdout.print("v1 = ({d:.2}, {d:.2}, {d:.2})\n", .{ v1.x(), v1.y(), v1.z() });
    try stdout.print("v2 = ({d:.2}, {d:.2}, {d:.2})\n", .{ v2.x(), v2.y(), v2.z() });
    try stdout.print("v1 dot v2 = {d:.2}\n", .{v1.dot(&v2)});

    const cross_result = v1.cross(&v2);
    try stdout.print("v1 cross v2 = ({d:.2}, {d:.2}, {d:.2})\n", .{ cross_result.x(), cross_result.y(), cross_result.z() });

    const v3 = eigen.Vector3f.init(3, 4, 0);
    try stdout.print("norm of (3, 4, 0) = {d:.2}\n\n", .{v3.norm()});

    try stdout.print("--- Quaternion Rotation ---\n", .{});
    const axis = eigen.Vector3f.unit_z;
    const angle: f32 = std.math.pi / 2.0;
    const q = eigen.Quaternionf.fromAxisAngle(&axis, angle);
    try stdout.print("Quaternion from 90 degree rotation around Z axis:\n", .{});
    try stdout.print("  q = ({d:.4}, {d:.4}, {d:.4}, {d:.4})\n", .{ q.x(), q.y(), q.z(), q.w() });

    const point = eigen.Vector3f.unit_x;
    const rotated = q.rotateVector(&point);
    try stdout.print("Rotating (1, 0, 0) by 90 degrees around Z:\n", .{});
    try stdout.print("  result = ({d:.4}, {d:.4}, {d:.4})\n\n", .{ rotated.x(), rotated.y(), rotated.z() });

    try stdout.print("--- Matrix3f ---\n", .{});
    const identity = eigen.Matrix3f.identity;
    try stdout.print("Identity matrix 3x3:\n", .{});
    var row: usize = 0;
    while (row < 3) : (row += 1) {
        try stdout.print("  [{d:.2}, {d:.2}, {d:.2}]\n", .{
            identity.get(row, 0),
            identity.get(row, 1),
            identity.get(row, 2),
        });
    }

    try stdout.print("\nAll your codebase are belong to Zig!\n", .{});
    try stdout.flush();
}
