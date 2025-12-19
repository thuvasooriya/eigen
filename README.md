# eigen

Zig build system integration and bindings for [Eigen](https://eigen.tuxfamily.org/), a C++ template library for linear algebra.

## Features

- Eigen 5.0.0 packaged for the Zig build system
- Config-driven code generator for bindings
- C wrapper exposing Eigen operations via `extern "C"`
- Ergonomic Zig bindings for matrices, vectors, quaternions, and angle-axis
- Cross-compilation support via Zig's bundled clang

## Quick Start

Add as a dependency in your `build.zig.zon`:

```sh
zig fetch --save git+https://github.com/yourusername/eigen-zig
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

    // angle-axis
    const aa = eigen.AngleAxisf.fromAngleAxis(std.math.pi / 4.0, &axis);
    const q2 = aa.toQuaternion();

    // linear solvers
    const a = eigen.Matrix3f.identity;
    const b = eigen.Vector3f.init(1, 2, 3);
    const x = a.luSolve(&b);              // direct solve
    const x2 = a.choleskySolve(&b).?;     // for SPD matrices (returns optional)

    // decompositions
    var u: eigen.Matrix2f = undefined;
    var s: eigen.Vector2f = undefined;
    var vt: eigen.Matrix2f = undefined;
    m.svd(&u, &s, &vt);                   // full SVD

    const eigs = m.eigenvalues().?;       // eigenvalues for symmetric matrices

    // dynamic matrices
    var dm = eigen.MatrixXf.initC(3, 3);
    defer dm.deinitC();
    dm.setIdentity();
    dm.set(0, 1, 2.5);
}
```

## Current Coverage

### Types

| Type                 | Variants | Description                                |
| -------------------- | -------- | ------------------------------------------ |
| `Matrix{2,3,4}{f,d}` | 6        | Fixed-size square matrices                 |
| `Vector{2,3,4}{f,d}` | 6        | Fixed-size vectors                         |
| `MatrixX{f,d}`       | 2        | Dynamic-size matrices (runtime dimensions) |
| `VectorX{f,d}`       | 2        | Dynamic-size vectors (runtime size)        |
| `Quaternion{f,d}`    | 2        | Rotation quaternions (x,y,z,w layout)      |
| `AngleAxis{f,d}`     | 2        | Angle-axis rotation representation         |

**Total: 20 type variants**

### Operations

| Type       | Count | Operations                                                                                                                                                                                       |
| ---------- | ----- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Matrix     | 20    | setZero, setIdentity, add, sub, mul, scale, transpose, inverse, determinant, norm, trace, mulVector, coeff, setCoeff, luSolve, choleskySolve, ldltSolve, qrSolve, svd, eigenvalues, eigenvectors |
| Vector     | 11    | setZero, add, sub, scale, dot, norm, squaredNorm, normalize, cross (3D only), coeff, setCoeff                                                                                                    |
| MatrixX    | 15    | create, destroy, rows, cols, coeff, setCoeff, setZero, setIdentity, add, sub, mul, scale, transpose, norm, determinant, trace, mulVector                                                         |
| VectorX    | 13    | create, destroy, size, coeff, setCoeff, setZero, add, sub, scale, dot, norm, squaredNorm, normalize                                                                                              |
| Quaternion | 16    | setIdentity, fromAxisAngle, fromRotationMatrix, toRotationMatrix, mul, conjugate, inverse, normalize, rotateVector, slerp, norm, dot, w, x, y, z                                                 |
| AngleAxis  | 8     | fromAngleAxis, fromQuaternion, fromRotationMatrix, toQuaternion, toRotationMatrix, angle, axis, inverse                                                                                          |

### Matrix Decompositions

| Method                     | Returns   | Description                                         |
| -------------------------- | --------- | --------------------------------------------------- |
| `luSolve(b)`               | `Vector`  | Solve Ax=b using LU with partial pivoting           |
| `choleskySolve(b)`         | `?Vector` | Solve Ax=b for symmetric positive definite (LLT)    |
| `ldltSolve(b)`             | `?Vector` | Solve Ax=b using LDLT for symmetric matrices        |
| `qrSolve(b)`               | `Vector`  | Least squares solution using Householder QR         |
| `svd(u, s, v)`             | `void`    | Compute full SVD: A = U _ diag(S) _ V^T             |
| `eigenvalues()`            | `?Vector` | Eigenvalues for symmetric matrices                  |
| `eigenvectors(vals, vecs)` | `bool`    | Eigenvalues and eigenvectors for symmetric matrices |

### Test Coverage

**54 tests** covering all operations across type variants.

| Type       | Tests                                                                                                                                              |
| ---------- | -------------------------------------------------------------------------------------------------------------------------------------------------- |
| Matrix     | identity, determinant, inverse, add, transpose, mulVector, trace, coeff, setCoeff, luSolve, choleskySolve, qrSolve, svd, eigenvalues, eigenvectors |
| Vector     | dot, cross, norm, normalize, operations, add_sub, scale, coeff, setCoeff                                                                           |
| MatrixX    | initC, set_get, identity, add, determinant, mulVector                                                                                              |
| VectorX    | initC, set_get, dot, norm, add                                                                                                                     |
| Quaternion | identity, rotation, mul, conjugate, normalize, to_from_matrix, slerp, accessors                                                                    |
| AngleAxis  | basic, toQuaternion, toMatrix, fromQuaternion, inverse                                                                                             |

### Not Yet Implemented

- Sparse matrices
- Transform (affine transformations)

## Building

```sh
zig build              # build all
zig build run          # run zig example
zig build run-cpp      # run c++ example
zig build test         # run tests (54 tests)
```

## Project Structure

```
eigen/
├── build.zig          # build configuration
├── build.zig.zon      # package manifest (Eigen 5.0.0 dependency)
├── generator/
│   ├── config.json    # defines types, operations (with inline cpp), and tests
│   └── generate.py    # generates all bindings
├── src/
│   ├── bindings.h     # [generated] C header
│   ├── bindings.cpp   # [generated] C++ implementation
│   ├── bindings.zig   # [generated] Zig bindings
│   └── tests.zig      # [generated] Zig tests
└── examples/
    ├── example.zig    # zig example
    └── example.cpp    # c++ example
```

## Generator Workflow

The bindings are generated from `generator/config.json`:

```sh
python3 generator/generate.py
```

This produces four files:

- `src/bindings.h` - C declarations
- `src/bindings.cpp` - C++ implementations using `Eigen::Map`
- `src/bindings.zig` - Zig bindings with extern fn declarations
- `src/tests.zig` - Zig tests

### Config Structure

```json
{
  "scalar_types": { "f": {...}, "d": {...} },
  "types": {
    "Matrix": { "sizes": [2,3,4], "scalars": ["f","d"], ... }
  },
  "operations": {
    "Matrix": [
      { "name": "add", "args": ["self","other","out"], "ret": "void", "cpp": "{out} = {self} + {other};" }
    ]
  },
  "tests": {
    "Matrix": [
      { "name": "add", "for": ["2f"], "body": "..." }
    ]
  }
}
```

### Adding New Operations

1. Edit `generator/config.json` - add operation with `cpp` template
2. Run `python3 generator/generate.py`
3. Run `zig build test`

## Technical Notes

- **Data layout**: Column-major (Eigen default)
- **Quaternion layout**: `[x, y, z, w]`
- **AngleAxis layout**: `[angle, axis_x, axis_y, axis_z]`
- **Memory**: All types are `extern struct`, stack-allocated
- **Thread safety**: Stateless functions, safe for concurrent use
- **No @cImport**: Uses explicit `extern fn` declarations for better control

## Requirements

- Zig 0.15.2+
- Python 3 (for generator)

## License

MIT (wrapper code), MPL 2.0 (Eigen)

## Ack

- Thanks to the Eigen team for their excellent library!
- Zig is awesome, please consider supporting it!
- Co-authored with Claude
