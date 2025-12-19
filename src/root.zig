const std = @import("std");
const c = @cImport(@cInclude("eigen_c.h"));

fn castPtr(comptime T: type, ptr: anytype) T {
    return @ptrCast(ptr);
}

pub const Matrix2f = extern struct {
    data: [4]f32,

    pub const zero: Matrix2f = .{ .data = .{ 0, 0, 0, 0 } };
    pub const identity: Matrix2f = .{ .data = .{ 1, 0, 0, 1 } };

    pub fn init(m00: f32, m01: f32, m10: f32, m11: f32) Matrix2f {
        return .{ .data = .{ m00, m10, m01, m11 } };
    }

    pub fn get(self: *const Matrix2f, row: usize, col: usize) f32 {
        return self.data[col * 2 + row];
    }

    pub fn set(self: *Matrix2f, row: usize, col: usize, value: f32) void {
        self.data[col * 2 + row] = value;
    }

    pub fn add(self: *const Matrix2f, other: *const Matrix2f) Matrix2f {
        var result: Matrix2f = undefined;
        c.eigen_matrix2f_add(castPtr([*c]const c.EigenMatrix2f, self), castPtr([*c]const c.EigenMatrix2f, other), castPtr([*c]c.EigenMatrix2f, &result));
        return result;
    }

    pub fn sub(self: *const Matrix2f, other: *const Matrix2f) Matrix2f {
        var result: Matrix2f = undefined;
        c.eigen_matrix2f_sub(castPtr([*c]const c.EigenMatrix2f, self), castPtr([*c]const c.EigenMatrix2f, other), castPtr([*c]c.EigenMatrix2f, &result));
        return result;
    }

    pub fn mul(self: *const Matrix2f, other: *const Matrix2f) Matrix2f {
        var result: Matrix2f = undefined;
        c.eigen_matrix2f_mul(castPtr([*c]const c.EigenMatrix2f, self), castPtr([*c]const c.EigenMatrix2f, other), castPtr([*c]c.EigenMatrix2f, &result));
        return result;
    }

    pub fn scale(self: *const Matrix2f, s: f32) Matrix2f {
        var result: Matrix2f = undefined;
        c.eigen_matrix2f_scale(castPtr([*c]const c.EigenMatrix2f, self), s, castPtr([*c]c.EigenMatrix2f, &result));
        return result;
    }

    pub fn transpose(self: *const Matrix2f) Matrix2f {
        var result: Matrix2f = undefined;
        c.eigen_matrix2f_transpose(castPtr([*c]const c.EigenMatrix2f, self), castPtr([*c]c.EigenMatrix2f, &result));
        return result;
    }

    pub fn inverse(self: *const Matrix2f) ?Matrix2f {
        var result: Matrix2f = undefined;
        if (c.eigen_matrix2f_inverse(castPtr([*c]const c.EigenMatrix2f, self), castPtr([*c]c.EigenMatrix2f, &result))) {
            return result;
        }
        return null;
    }

    pub fn determinant(self: *const Matrix2f) f32 {
        return c.eigen_matrix2f_determinant(castPtr([*c]const c.EigenMatrix2f, self));
    }

    pub fn norm(self: *const Matrix2f) f32 {
        return c.eigen_matrix2f_norm(castPtr([*c]const c.EigenMatrix2f, self));
    }

    pub fn mulVector(self: *const Matrix2f, v: *const Vector2f) Vector2f {
        var result: Vector2f = undefined;
        c.eigen_matrix2f_mul_vector(castPtr([*c]const c.EigenMatrix2f, self), castPtr([*c]const c.EigenVector2f, v), castPtr([*c]c.EigenVector2f, &result));
        return result;
    }
};

pub const Matrix3f = extern struct {
    data: [9]f32,

    pub const zero: Matrix3f = .{ .data = .{ 0, 0, 0, 0, 0, 0, 0, 0, 0 } };
    pub const identity: Matrix3f = .{ .data = .{ 1, 0, 0, 0, 1, 0, 0, 0, 1 } };

    pub fn get(self: *const Matrix3f, row: usize, col: usize) f32 {
        return self.data[col * 3 + row];
    }

    pub fn set(self: *Matrix3f, row: usize, col: usize, value: f32) void {
        self.data[col * 3 + row] = value;
    }

    pub fn add(self: *const Matrix3f, other: *const Matrix3f) Matrix3f {
        var result: Matrix3f = undefined;
        c.eigen_matrix3f_add(castPtr([*c]const c.EigenMatrix3f, self), castPtr([*c]const c.EigenMatrix3f, other), castPtr([*c]c.EigenMatrix3f, &result));
        return result;
    }

    pub fn sub(self: *const Matrix3f, other: *const Matrix3f) Matrix3f {
        var result: Matrix3f = undefined;
        c.eigen_matrix3f_sub(castPtr([*c]const c.EigenMatrix3f, self), castPtr([*c]const c.EigenMatrix3f, other), castPtr([*c]c.EigenMatrix3f, &result));
        return result;
    }

    pub fn mul(self: *const Matrix3f, other: *const Matrix3f) Matrix3f {
        var result: Matrix3f = undefined;
        c.eigen_matrix3f_mul(castPtr([*c]const c.EigenMatrix3f, self), castPtr([*c]const c.EigenMatrix3f, other), castPtr([*c]c.EigenMatrix3f, &result));
        return result;
    }

    pub fn scale(self: *const Matrix3f, s: f32) Matrix3f {
        var result: Matrix3f = undefined;
        c.eigen_matrix3f_scale(castPtr([*c]const c.EigenMatrix3f, self), s, castPtr([*c]c.EigenMatrix3f, &result));
        return result;
    }

    pub fn transpose(self: *const Matrix3f) Matrix3f {
        var result: Matrix3f = undefined;
        c.eigen_matrix3f_transpose(castPtr([*c]const c.EigenMatrix3f, self), castPtr([*c]c.EigenMatrix3f, &result));
        return result;
    }

    pub fn inverse(self: *const Matrix3f) ?Matrix3f {
        var result: Matrix3f = undefined;
        if (c.eigen_matrix3f_inverse(castPtr([*c]const c.EigenMatrix3f, self), castPtr([*c]c.EigenMatrix3f, &result))) {
            return result;
        }
        return null;
    }

    pub fn determinant(self: *const Matrix3f) f32 {
        return c.eigen_matrix3f_determinant(castPtr([*c]const c.EigenMatrix3f, self));
    }

    pub fn norm(self: *const Matrix3f) f32 {
        return c.eigen_matrix3f_norm(castPtr([*c]const c.EigenMatrix3f, self));
    }

    pub fn mulVector(self: *const Matrix3f, v: *const Vector3f) Vector3f {
        var result: Vector3f = undefined;
        c.eigen_matrix3f_mul_vector(castPtr([*c]const c.EigenMatrix3f, self), castPtr([*c]const c.EigenVector3f, v), castPtr([*c]c.EigenVector3f, &result));
        return result;
    }
};

pub const Matrix4f = extern struct {
    data: [16]f32,

    pub const zero: Matrix4f = .{ .data = .{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } };
    pub const identity: Matrix4f = .{ .data = .{ 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 } };

    pub fn get(self: *const Matrix4f, row: usize, col: usize) f32 {
        return self.data[col * 4 + row];
    }

    pub fn set(self: *Matrix4f, row: usize, col: usize, value: f32) void {
        self.data[col * 4 + row] = value;
    }

    pub fn add(self: *const Matrix4f, other: *const Matrix4f) Matrix4f {
        var result: Matrix4f = undefined;
        c.eigen_matrix4f_add(castPtr([*c]const c.EigenMatrix4f, self), castPtr([*c]const c.EigenMatrix4f, other), castPtr([*c]c.EigenMatrix4f, &result));
        return result;
    }

    pub fn sub(self: *const Matrix4f, other: *const Matrix4f) Matrix4f {
        var result: Matrix4f = undefined;
        c.eigen_matrix4f_sub(castPtr([*c]const c.EigenMatrix4f, self), castPtr([*c]const c.EigenMatrix4f, other), castPtr([*c]c.EigenMatrix4f, &result));
        return result;
    }

    pub fn mul(self: *const Matrix4f, other: *const Matrix4f) Matrix4f {
        var result: Matrix4f = undefined;
        c.eigen_matrix4f_mul(castPtr([*c]const c.EigenMatrix4f, self), castPtr([*c]const c.EigenMatrix4f, other), castPtr([*c]c.EigenMatrix4f, &result));
        return result;
    }

    pub fn scale(self: *const Matrix4f, s: f32) Matrix4f {
        var result: Matrix4f = undefined;
        c.eigen_matrix4f_scale(castPtr([*c]const c.EigenMatrix4f, self), s, castPtr([*c]c.EigenMatrix4f, &result));
        return result;
    }

    pub fn transpose(self: *const Matrix4f) Matrix4f {
        var result: Matrix4f = undefined;
        c.eigen_matrix4f_transpose(castPtr([*c]const c.EigenMatrix4f, self), castPtr([*c]c.EigenMatrix4f, &result));
        return result;
    }

    pub fn inverse(self: *const Matrix4f) ?Matrix4f {
        var result: Matrix4f = undefined;
        if (c.eigen_matrix4f_inverse(castPtr([*c]const c.EigenMatrix4f, self), castPtr([*c]c.EigenMatrix4f, &result))) {
            return result;
        }
        return null;
    }

    pub fn determinant(self: *const Matrix4f) f32 {
        return c.eigen_matrix4f_determinant(castPtr([*c]const c.EigenMatrix4f, self));
    }

    pub fn norm(self: *const Matrix4f) f32 {
        return c.eigen_matrix4f_norm(castPtr([*c]const c.EigenMatrix4f, self));
    }

    pub fn mulVector(self: *const Matrix4f, v: *const Vector4f) Vector4f {
        var result: Vector4f = undefined;
        c.eigen_matrix4f_mul_vector(castPtr([*c]const c.EigenMatrix4f, self), castPtr([*c]const c.EigenVector4f, v), castPtr([*c]c.EigenVector4f, &result));
        return result;
    }
};

pub const Vector2f = extern struct {
    data: [2]f32,

    pub const zero: Vector2f = .{ .data = .{ 0, 0 } };

    pub fn init(vx: f32, vy: f32) Vector2f {
        return .{ .data = .{ vx, vy } };
    }

    pub fn x(self: *const Vector2f) f32 {
        return self.data[0];
    }

    pub fn y(self: *const Vector2f) f32 {
        return self.data[1];
    }

    pub fn dot(self: *const Vector2f, other: *const Vector2f) f32 {
        return c.eigen_vector2f_dot(castPtr([*c]const c.EigenVector2f, self), castPtr([*c]const c.EigenVector2f, other));
    }

    pub fn norm(self: *const Vector2f) f32 {
        return c.eigen_vector2f_norm(castPtr([*c]const c.EigenVector2f, self));
    }

    pub fn squaredNorm(self: *const Vector2f) f32 {
        return c.eigen_vector2f_squared_norm(castPtr([*c]const c.EigenVector2f, self));
    }

    pub fn normalized(self: *const Vector2f) Vector2f {
        var result: Vector2f = undefined;
        c.eigen_vector2f_normalize(castPtr([*c]const c.EigenVector2f, self), castPtr([*c]c.EigenVector2f, &result));
        return result;
    }

    pub fn add(self: *const Vector2f, other: *const Vector2f) Vector2f {
        var result: Vector2f = undefined;
        c.eigen_vector2f_add(castPtr([*c]const c.EigenVector2f, self), castPtr([*c]const c.EigenVector2f, other), castPtr([*c]c.EigenVector2f, &result));
        return result;
    }

    pub fn sub(self: *const Vector2f, other: *const Vector2f) Vector2f {
        var result: Vector2f = undefined;
        c.eigen_vector2f_sub(castPtr([*c]const c.EigenVector2f, self), castPtr([*c]const c.EigenVector2f, other), castPtr([*c]c.EigenVector2f, &result));
        return result;
    }

    pub fn scale(self: *const Vector2f, s: f32) Vector2f {
        var result: Vector2f = undefined;
        c.eigen_vector2f_scale(castPtr([*c]const c.EigenVector2f, self), s, castPtr([*c]c.EigenVector2f, &result));
        return result;
    }
};

pub const Vector3f = extern struct {
    data: [3]f32,

    pub const zero: Vector3f = .{ .data = .{ 0, 0, 0 } };
    pub const unit_x: Vector3f = .{ .data = .{ 1, 0, 0 } };
    pub const unit_y: Vector3f = .{ .data = .{ 0, 1, 0 } };
    pub const unit_z: Vector3f = .{ .data = .{ 0, 0, 1 } };

    pub fn init(vx: f32, vy: f32, vz: f32) Vector3f {
        return .{ .data = .{ vx, vy, vz } };
    }

    pub fn x(self: *const Vector3f) f32 {
        return self.data[0];
    }

    pub fn y(self: *const Vector3f) f32 {
        return self.data[1];
    }

    pub fn z(self: *const Vector3f) f32 {
        return self.data[2];
    }

    pub fn dot(self: *const Vector3f, other: *const Vector3f) f32 {
        return c.eigen_vector3f_dot(castPtr([*c]const c.EigenVector3f, self), castPtr([*c]const c.EigenVector3f, other));
    }

    pub fn cross(self: *const Vector3f, other: *const Vector3f) Vector3f {
        var result: Vector3f = undefined;
        c.eigen_vector3f_cross(castPtr([*c]const c.EigenVector3f, self), castPtr([*c]const c.EigenVector3f, other), castPtr([*c]c.EigenVector3f, &result));
        return result;
    }

    pub fn norm(self: *const Vector3f) f32 {
        return c.eigen_vector3f_norm(castPtr([*c]const c.EigenVector3f, self));
    }

    pub fn squaredNorm(self: *const Vector3f) f32 {
        return c.eigen_vector3f_squared_norm(castPtr([*c]const c.EigenVector3f, self));
    }

    pub fn normalized(self: *const Vector3f) Vector3f {
        var result: Vector3f = undefined;
        c.eigen_vector3f_normalize(castPtr([*c]const c.EigenVector3f, self), castPtr([*c]c.EigenVector3f, &result));
        return result;
    }

    pub fn add(self: *const Vector3f, other: *const Vector3f) Vector3f {
        var result: Vector3f = undefined;
        c.eigen_vector3f_add(castPtr([*c]const c.EigenVector3f, self), castPtr([*c]const c.EigenVector3f, other), castPtr([*c]c.EigenVector3f, &result));
        return result;
    }

    pub fn sub(self: *const Vector3f, other: *const Vector3f) Vector3f {
        var result: Vector3f = undefined;
        c.eigen_vector3f_sub(castPtr([*c]const c.EigenVector3f, self), castPtr([*c]const c.EigenVector3f, other), castPtr([*c]c.EigenVector3f, &result));
        return result;
    }

    pub fn scale(self: *const Vector3f, s: f32) Vector3f {
        var result: Vector3f = undefined;
        c.eigen_vector3f_scale(castPtr([*c]const c.EigenVector3f, self), s, castPtr([*c]c.EigenVector3f, &result));
        return result;
    }
};

pub const Vector4f = extern struct {
    data: [4]f32,

    pub const zero: Vector4f = .{ .data = .{ 0, 0, 0, 0 } };

    pub fn init(vx: f32, vy: f32, vz: f32, vw: f32) Vector4f {
        return .{ .data = .{ vx, vy, vz, vw } };
    }

    pub fn x(self: *const Vector4f) f32 {
        return self.data[0];
    }

    pub fn y(self: *const Vector4f) f32 {
        return self.data[1];
    }

    pub fn z(self: *const Vector4f) f32 {
        return self.data[2];
    }

    pub fn w(self: *const Vector4f) f32 {
        return self.data[3];
    }

    pub fn dot(self: *const Vector4f, other: *const Vector4f) f32 {
        return c.eigen_vector4f_dot(castPtr([*c]const c.EigenVector4f, self), castPtr([*c]const c.EigenVector4f, other));
    }

    pub fn norm(self: *const Vector4f) f32 {
        return c.eigen_vector4f_norm(castPtr([*c]const c.EigenVector4f, self));
    }

    pub fn squaredNorm(self: *const Vector4f) f32 {
        return c.eigen_vector4f_squared_norm(castPtr([*c]const c.EigenVector4f, self));
    }

    pub fn normalized(self: *const Vector4f) Vector4f {
        var result: Vector4f = undefined;
        c.eigen_vector4f_normalize(castPtr([*c]const c.EigenVector4f, self), castPtr([*c]c.EigenVector4f, &result));
        return result;
    }

    pub fn add(self: *const Vector4f, other: *const Vector4f) Vector4f {
        var result: Vector4f = undefined;
        c.eigen_vector4f_add(castPtr([*c]const c.EigenVector4f, self), castPtr([*c]const c.EigenVector4f, other), castPtr([*c]c.EigenVector4f, &result));
        return result;
    }

    pub fn sub(self: *const Vector4f, other: *const Vector4f) Vector4f {
        var result: Vector4f = undefined;
        c.eigen_vector4f_sub(castPtr([*c]const c.EigenVector4f, self), castPtr([*c]const c.EigenVector4f, other), castPtr([*c]c.EigenVector4f, &result));
        return result;
    }

    pub fn scale(self: *const Vector4f, s: f32) Vector4f {
        var result: Vector4f = undefined;
        c.eigen_vector4f_scale(castPtr([*c]const c.EigenVector4f, self), s, castPtr([*c]c.EigenVector4f, &result));
        return result;
    }
};

pub const Quaternionf = extern struct {
    data: [4]f32,

    pub const identity: Quaternionf = .{ .data = .{ 0, 0, 0, 1 } };

    pub fn init(vx: f32, vy: f32, vz: f32, vw: f32) Quaternionf {
        return .{ .data = .{ vx, vy, vz, vw } };
    }

    pub fn x(self: *const Quaternionf) f32 {
        return self.data[0];
    }

    pub fn y(self: *const Quaternionf) f32 {
        return self.data[1];
    }

    pub fn z(self: *const Quaternionf) f32 {
        return self.data[2];
    }

    pub fn w(self: *const Quaternionf) f32 {
        return self.data[3];
    }

    pub fn fromAxisAngle(axis: *const Vector3f, angle: f32) Quaternionf {
        var result: Quaternionf = undefined;
        c.eigen_quaternionf_from_axis_angle(castPtr([*c]const c.EigenVector3f, axis), angle, castPtr([*c]c.EigenQuaternionf, &result));
        return result;
    }

    pub fn fromRotationMatrix(m: *const Matrix3f) Quaternionf {
        var result: Quaternionf = undefined;
        c.eigen_quaternionf_from_rotation_matrix(castPtr([*c]const c.EigenMatrix3f, m), castPtr([*c]c.EigenQuaternionf, &result));
        return result;
    }

    pub fn toRotationMatrix(self: *const Quaternionf) Matrix3f {
        var result: Matrix3f = undefined;
        c.eigen_quaternionf_to_rotation_matrix(castPtr([*c]const c.EigenQuaternionf, self), castPtr([*c]c.EigenMatrix3f, &result));
        return result;
    }

    pub fn mul(self: *const Quaternionf, other: *const Quaternionf) Quaternionf {
        var result: Quaternionf = undefined;
        c.eigen_quaternionf_mul(castPtr([*c]const c.EigenQuaternionf, self), castPtr([*c]const c.EigenQuaternionf, other), castPtr([*c]c.EigenQuaternionf, &result));
        return result;
    }

    pub fn conjugate(self: *const Quaternionf) Quaternionf {
        var result: Quaternionf = undefined;
        c.eigen_quaternionf_conjugate(castPtr([*c]const c.EigenQuaternionf, self), castPtr([*c]c.EigenQuaternionf, &result));
        return result;
    }

    pub fn inverse(self: *const Quaternionf) Quaternionf {
        var result: Quaternionf = undefined;
        c.eigen_quaternionf_inverse(castPtr([*c]const c.EigenQuaternionf, self), castPtr([*c]c.EigenQuaternionf, &result));
        return result;
    }

    pub fn normalized(self: *const Quaternionf) Quaternionf {
        var result: Quaternionf = undefined;
        c.eigen_quaternionf_normalize(castPtr([*c]const c.EigenQuaternionf, self), castPtr([*c]c.EigenQuaternionf, &result));
        return result;
    }

    pub fn rotateVector(self: *const Quaternionf, v: *const Vector3f) Vector3f {
        var result: Vector3f = undefined;
        c.eigen_quaternionf_rotate_vector(castPtr([*c]const c.EigenQuaternionf, self), castPtr([*c]const c.EigenVector3f, v), castPtr([*c]c.EigenVector3f, &result));
        return result;
    }

    pub fn slerp(self: *const Quaternionf, other: *const Quaternionf, t: f32) Quaternionf {
        var result: Quaternionf = undefined;
        c.eigen_quaternionf_slerp(castPtr([*c]const c.EigenQuaternionf, self), castPtr([*c]const c.EigenQuaternionf, other), t, castPtr([*c]c.EigenQuaternionf, &result));
        return result;
    }
};

fn expectApprox(expected: f32, actual: f32) !void {
    try std.testing.expectApproxEqAbs(expected, actual, 0.0001);
}

test "matrix2f identity" {
    const m = Matrix2f.identity;
    try expectApprox(1.0, m.get(0, 0));
    try expectApprox(0.0, m.get(0, 1));
    try expectApprox(0.0, m.get(1, 0));
    try expectApprox(1.0, m.get(1, 1));
}

test "matrix2f determinant" {
    const m = Matrix2f.init(1, 2, 3, 4);
    try expectApprox(-2.0, m.determinant());
}

test "matrix2f inverse" {
    const m = Matrix2f.init(1, 2, 3, 4);
    const inv = m.inverse() orelse return error.NotInvertible;
    const product = m.mul(&inv);
    try expectApprox(1.0, product.get(0, 0));
    try expectApprox(0.0, product.get(0, 1));
    try expectApprox(0.0, product.get(1, 0));
    try expectApprox(1.0, product.get(1, 1));
}

test "matrix2f transpose" {
    const m = Matrix2f.init(1, 2, 3, 4);
    const t = m.transpose();
    try expectApprox(1.0, t.get(0, 0));
    try expectApprox(3.0, t.get(0, 1));
    try expectApprox(2.0, t.get(1, 0));
    try expectApprox(4.0, t.get(1, 1));
}

test "matrix2f add sub" {
    const a = Matrix2f.init(1, 2, 3, 4);
    const b = Matrix2f.init(5, 6, 7, 8);
    const sum = a.add(&b);
    try expectApprox(6.0, sum.get(0, 0));
    try expectApprox(8.0, sum.get(0, 1));

    const diff = b.sub(&a);
    try expectApprox(4.0, diff.get(0, 0));
    try expectApprox(4.0, diff.get(1, 1));
}

test "matrix3f identity" {
    const m = Matrix3f.identity;
    try expectApprox(1.0, m.get(0, 0));
    try expectApprox(1.0, m.get(1, 1));
    try expectApprox(1.0, m.get(2, 2));
    try expectApprox(0.0, m.get(0, 1));
    try expectApprox(0.0, m.get(1, 2));
}

test "matrix3f mul vector" {
    var m = Matrix3f.identity;
    m.set(0, 0, 2);
    m.set(1, 1, 3);
    m.set(2, 2, 4);

    const v = Vector3f.init(1, 1, 1);
    const result = m.mulVector(&v);

    try expectApprox(2.0, result.x());
    try expectApprox(3.0, result.y());
    try expectApprox(4.0, result.z());
}

test "matrix4f identity" {
    const m = Matrix4f.identity;
    try expectApprox(1.0, m.get(0, 0));
    try expectApprox(1.0, m.get(1, 1));
    try expectApprox(1.0, m.get(2, 2));
    try expectApprox(1.0, m.get(3, 3));
    try expectApprox(0.0, m.get(0, 3));
}

test "vector2f operations" {
    const a = Vector2f.init(3, 4);
    try expectApprox(5.0, a.norm());
    try expectApprox(25.0, a.squaredNorm());

    const b = Vector2f.init(1, 0);
    try expectApprox(3.0, a.dot(&b));

    const sum = a.add(&b);
    try expectApprox(4.0, sum.x());
    try expectApprox(4.0, sum.y());
}

test "vector3f dot product" {
    const a = Vector3f.init(1, 0, 0);
    const b = Vector3f.init(0, 1, 0);
    try expectApprox(0.0, a.dot(&b));

    const cv = Vector3f.init(1, 2, 3);
    const d = Vector3f.init(4, 5, 6);
    try expectApprox(32.0, cv.dot(&d));
}

test "vector3f cross product" {
    const x = Vector3f.unit_x;
    const y = Vector3f.unit_y;
    const z = x.cross(&y);

    try expectApprox(0.0, z.x());
    try expectApprox(0.0, z.y());
    try expectApprox(1.0, z.z());

    const neg_z = y.cross(&x);
    try expectApprox(-1.0, neg_z.z());
}

test "vector3f norm" {
    const v = Vector3f.init(3, 4, 0);
    try expectApprox(5.0, v.norm());

    const normalized = v.normalized();
    try expectApprox(0.6, normalized.x());
    try expectApprox(0.8, normalized.y());
    try expectApprox(0.0, normalized.z());
}

test "vector3f arithmetic" {
    const a = Vector3f.init(1, 2, 3);
    const b = Vector3f.init(4, 5, 6);

    const sum = a.add(&b);
    try expectApprox(5.0, sum.x());
    try expectApprox(7.0, sum.y());
    try expectApprox(9.0, sum.z());

    const diff = b.sub(&a);
    try expectApprox(3.0, diff.x());
    try expectApprox(3.0, diff.y());
    try expectApprox(3.0, diff.z());

    const scaled = a.scale(2);
    try expectApprox(2.0, scaled.x());
    try expectApprox(4.0, scaled.y());
    try expectApprox(6.0, scaled.z());
}

test "vector4f operations" {
    const v = Vector4f.init(1, 2, 3, 4);
    try expectApprox(1.0, v.x());
    try expectApprox(2.0, v.y());
    try expectApprox(3.0, v.z());
    try expectApprox(4.0, v.w());

    const a = Vector4f.init(1, 0, 0, 0);
    const b = Vector4f.init(0, 1, 0, 0);
    try expectApprox(0.0, a.dot(&b));
}

test "quaternion identity" {
    const q = Quaternionf.identity;
    try expectApprox(0.0, q.x());
    try expectApprox(0.0, q.y());
    try expectApprox(0.0, q.z());
    try expectApprox(1.0, q.w());
}

test "quaternion from axis angle" {
    const axis = Vector3f.unit_z;
    const angle: f32 = std.math.pi / 2.0;
    const q = Quaternionf.fromAxisAngle(&axis, angle);

    try expectApprox(0.0, q.x());
    try expectApprox(0.0, q.y());
    try expectApprox(0.7071, q.z());
    try expectApprox(0.7071, q.w());
}

test "quaternion rotation" {
    const axis = Vector3f.unit_z;
    const angle: f32 = std.math.pi / 2.0;
    const q = Quaternionf.fromAxisAngle(&axis, angle);

    const v = Vector3f.unit_x;
    const rotated = q.rotateVector(&v);

    try expectApprox(0.0, rotated.x());
    try expectApprox(1.0, rotated.y());
    try expectApprox(0.0, rotated.z());
}

test "quaternion 180 degree rotation" {
    const axis = Vector3f.unit_y;
    const angle: f32 = std.math.pi;
    const q = Quaternionf.fromAxisAngle(&axis, angle);

    const v = Vector3f.unit_x;
    const rotated = q.rotateVector(&v);

    try expectApprox(-1.0, rotated.x());
    try expectApprox(0.0, rotated.y());
    try expectApprox(0.0, rotated.z());
}

test "quaternion multiplication" {
    const axis = Vector3f.unit_z;
    const angle: f32 = std.math.pi / 4.0;
    const q1 = Quaternionf.fromAxisAngle(&axis, angle);
    const q2 = q1.mul(&q1);

    const v = Vector3f.unit_x;
    const rotated = q2.rotateVector(&v);

    try expectApprox(0.0, rotated.x());
    try expectApprox(1.0, rotated.y());
    try expectApprox(0.0, rotated.z());
}

test "quaternion inverse" {
    const axis = Vector3f.unit_z;
    const angle: f32 = std.math.pi / 2.0;
    const q = Quaternionf.fromAxisAngle(&axis, angle);
    const q_inv = q.inverse();

    const product = q.mul(&q_inv);
    try expectApprox(0.0, product.x());
    try expectApprox(0.0, product.y());
    try expectApprox(0.0, product.z());
    try expectApprox(1.0, product.w());
}

test "quaternion slerp" {
    const axis = Vector3f.unit_z;
    const q1 = Quaternionf.identity;
    const q2 = Quaternionf.fromAxisAngle(&axis, std.math.pi / 2.0);

    const q_mid = q1.slerp(&q2, 0.5);
    const v = Vector3f.unit_x;
    const rotated = q_mid.rotateVector(&v);

    try expectApprox(0.7071, rotated.x());
    try expectApprox(0.7071, rotated.y());
    try expectApprox(0.0, rotated.z());
}

test "quaternion to rotation matrix" {
    const axis = Vector3f.unit_z;
    const angle: f32 = std.math.pi / 2.0;
    const q = Quaternionf.fromAxisAngle(&axis, angle);
    const m = q.toRotationMatrix();

    const v = Vector3f.unit_x;
    const rotated = m.mulVector(&v);

    try expectApprox(0.0, rotated.x());
    try expectApprox(1.0, rotated.y());
    try expectApprox(0.0, rotated.z());
}
