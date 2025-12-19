# eigen

Zig build system integration and bindings for [Eigen](https://eigen.tuxfamily.org/), a C++ template library for linear algebra.

## Features

- Eigen 5.0.0 packaged for the Zig build system
- C wrapper exposing common Eigen operations via `extern "C"`
- Ergonomic Zig bindings for matrices, vectors, and quaternions
- Cross-compilation support via Zig's bundled clang

## Quick Start

Add as a dependency in your `build.zig.zon`:

```sh
zig fetch --save git+https://github.com/thuvasooriya/eigen
```

Then in your `build.zig`:

```zig
const eigen_dep = b.dependency("eigen", .{
    .target = target,
    .optimize = optimize,
});
exe.root_module.addImport("eigen", eigen_dep.module("eigen"));
```

## Usage

```zig
const eigen = @import("eigen");

pub fn main() void {
    // matrices
    const m = eigen.Matrix2f.init(1, 2, 3, 4);
    const det = m.determinant(); // -2.0
    const inv = m.inverse().?;

    // vectors
    const v1 = eigen.Vector3f.init(1, 0, 0);
    const v2 = eigen.Vector3f.init(0, 1, 0);
    const dot = v1.dot(&v2);           // 0.0
    const cross = v1.cross(&v2);       // (0, 0, 1)

    // quaternions
    const axis = eigen.Vector3f.unit_z;
    const angle: f32 = std.math.pi / 2.0;
    const q = eigen.Quaternionf.fromAxisAngle(&axis, angle);
    const rotated = q.rotateVector(&v1); // (0, 1, 0)
}
```

## Current Coverage

### Types

| Type | Status | Description |
|------|--------|-------------|
| `Matrix2f` | done | 2x2 float matrix |
| `Matrix3f` | done | 3x3 float matrix |
| `Matrix4f` | done | 4x4 float matrix |
| `Vector2f` | done | 2D float vector |
| `Vector3f` | done | 3D float vector |
| `Vector4f` | done | 4D float vector |
| `Quaternionf` | done | Float quaternion for rotations |
| `Matrix2d/3d/4d` | C wrapper only | Double precision matrices |
| `Vector2d/3d/4d` | C wrapper only | Double precision vectors |
| `Quaterniond` | C wrapper only | Double precision quaternion |
| `MatrixXf/Xd` | not implemented | Dynamic size matrices |
| `VectorXf/Xd` | not implemented | Dynamic size vectors |

### Matrix Operations

| Operation | Matrix2f | Matrix3f | Matrix4f |
|-----------|----------|----------|----------|
| `add` | done | done | done |
| `sub` | done | done | done |
| `mul` | done | done | done |
| `scale` | done | done | done |
| `transpose` | done | done | done |
| `inverse` | done | done | done |
| `determinant` | done | done | done |
| `norm` | done | done | done |
| `mulVector` | done | done | done |

### Vector Operations

| Operation | Vector2f | Vector3f | Vector4f |
|-----------|----------|----------|----------|
| `add` | done | done | done |
| `sub` | done | done | done |
| `scale` | done | done | done |
| `dot` | done | done | done |
| `cross` | n/a | done | n/a |
| `norm` | done | done | done |
| `squaredNorm` | done | done | done |
| `normalized` | done | done | done |

### Quaternion Operations

| Operation | Status |
|-----------|--------|
| `fromAxisAngle` | done |
| `fromRotationMatrix` | done |
| `toRotationMatrix` | done |
| `mul` | done |
| `conjugate` | done |
| `inverse` | done |
| `normalized` | done |
| `rotateVector` | done |
| `slerp` | done |

### Not Yet Implemented

- Matrix decompositions (LU, Cholesky, SVD, QR, Eigenvalue)
- Sparse matrices
- Geometry utilities (AngleAxis, Transform, Affine)
- SIMD-specific optimizations exposure

## Building

```sh
zig build              # build all
zig build run          # run example
zig build test         # run zig tests
zig build run-cpp      # run c++ example
```

## Project Structure

```
eigen/
├── build.zig          # zig build configuration
├── build.zig.zon      # package manifest (fetches Eigen 5.0.0)
├── src/
│   ├── eigen_c.h      # C header for wrapper
│   ├── eigen_c.cpp    # C++ wrapper instantiating Eigen templates
│   └── root.zig       # zig bindings module (includes tests)
└── examples/
    ├── example.zig    # zig example application
    └── example.cpp    # c++ example (verifies eigen works)
```

## Adding New Functions

Since Eigen is a C++ template library, Zig cannot directly import it. The wrapper works in three layers:

### 1. Add C declaration (`src/eigen_c.h`)

```c
void eigen_matrix3f_trace(const EigenMatrix3f* m, float* result);
```

### 2. Implement in C++ (`src/eigen_c.cpp`)

```cpp
void eigen_matrix3f_trace(const EigenMatrix3f* m, float* result) {
    *result = Map<const Matrix3f>(m->data).trace();
}
```

### 3. Add Zig binding (`src/root.zig`)

```zig
pub fn trace(self: *const Matrix3f) f32 {
    var result: f32 = undefined;
    c.eigen_matrix3f_trace(
        castPtr([*c]const c.EigenMatrix3f, self),
        &result
    );
    return result;
}
```

### 4. Add test (`src/root.zig`)

```zig
test "matrix3f trace" {
    const m = Matrix3f.identity;
    try expectApprox(3.0, m.trace());
}
```

## Technical Notes

- **Data layout**: Column-major (Eigen default)
- **Quaternion layout**: `[x, y, z, w]` (Eigen's internal order)
- **Memory**: All types are `extern struct` for C ABI compatibility
- **No allocations**: All operations use stack memory
- **Thread safety**: Stateless functions, safe for concurrent use

## Requirements

- Zig 0.15.2 or later
- C++17 capable compiler (currently bundled with Zig)

## License

MIT (wrapper code)

Eigen is licensed under MPL 2.0.

## Acknowledgments

- Thanks to the Eigen team for their excellent library!
- Zig is awesome, please consider supporting it!
- Co-authored with Claude
