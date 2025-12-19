#!/usr/bin/env python3
"""
Eigen bindings generator.

Reads config.json and generates:
  - src/bindings.h    (C header)
  - src/bindings.cpp  (C++ implementation)
  - src/bindings.zig  (Zig bindings)
  - src/tests.zig     (Zig tests)

Usage:
  cd eigen && python3 generator/generate.py
"""

import json
import os
import re
from dataclasses import dataclass
from pathlib import Path
from typing import Optional

SCRIPT_DIR = Path(__file__).parent
PROJECT_DIR = SCRIPT_DIR.parent
CONFIG_PATH = SCRIPT_DIR / "config.json"
SRC_DIR = PROJECT_DIR / "src"


@dataclass
class GeneratedType:
    base: str
    size: Optional[int]
    scalar: str
    c_name: str
    zig_name: str
    eigen_type: str
    data_len: int  # -1 for dynamic
    scalar_c: str
    scalar_zig: str
    scalar_cpp: str
    category: (
        str  # matrix, vector, quaternion, angle_axis, dynamic_matrix, dynamic_vector
    )


def load_config():
    with open(CONFIG_PATH) as f:
        return json.load(f)


def build_types(config) -> list[GeneratedType]:
    types = []
    scalar_map = config["scalar_types"]

    for base_name, type_def in config["types"].items():
        for size in type_def["sizes"]:
            for scalar in type_def["scalars"]:
                scalar_info = scalar_map[scalar]
                size_str = str(size) if size else ""
                S = "f" if scalar == "f" else "d"
                s = "f" if scalar == "f" else "d"

                c_name = f"Eigen{base_name}{size_str}{scalar}"
                zig_name = f"{base_name}{size_str}{scalar}"

                eigen_tmpl = type_def.get("eigen_type", f"{base_name}{size_str}{{S}}")
                eigen_type = eigen_tmpl.format(
                    size=size_str, S=S, s=s, scalar=scalar_info["cpp"]
                )

                data_size = type_def["data_size"]
                if data_size == "size * size":
                    data_len = size * size
                elif data_size == "size":
                    data_len = size
                elif data_size == "dynamic":
                    data_len = -1  # dynamic allocation
                elif isinstance(data_size, int):
                    data_len = data_size
                else:
                    data_len = 4

                category = type_def.get("category", "matrix")

                types.append(
                    GeneratedType(
                        base=base_name,
                        size=size,
                        scalar=scalar,
                        c_name=c_name,
                        zig_name=zig_name,
                        eigen_type=eigen_type,
                        data_len=data_len,
                        scalar_c=scalar_info["c"],
                        scalar_zig=scalar_info["zig"],
                        scalar_cpp=scalar_info["cpp"],
                        category=category,
                    )
                )

    return types


def get_type(
    types: list[GeneratedType], base: str, size: Optional[int], scalar: str
) -> Optional[GeneratedType]:
    for t in types:
        if t.base == base and t.size == size and t.scalar == scalar:
            return t
    return None


def func_name(t: GeneratedType, op_name: str) -> str:
    size_str = str(t.size) if t.size else ""
    return f"eigen_{t.base.lower()}{size_str}{t.scalar}_{op_name}"


def should_include_op(t: GeneratedType, op: dict) -> bool:
    if "only_sizes" not in op:
        return True
    return t.size in op["only_sizes"]


def parse_arg(arg_str: str) -> tuple[str, str, str]:
    """Parse arg like 'axis:vector3' -> ('axis', 'vector3', 'axis')
    or 'self' -> ('self', 'self', 'self')
    or 'out:self' -> ('out', 'self', 'out')
    """
    if ":" in arg_str:
        name, kind = arg_str.split(":", 1)
        return name, kind, name
    return arg_str, arg_str, arg_str


def get_c_arg(
    t: GeneratedType, arg_str: str, types: list[GeneratedType]
) -> tuple[str, str]:
    """Returns (c_type_decl, param_name)"""
    name, kind, _ = parse_arg(arg_str)

    # out:self means mutable self pointer
    if name == "out" and kind == "self":
        return f"{t.c_name}*", name
    elif kind == "self":
        return f"const {t.c_name}*", name
    elif kind == "other":
        return f"const {t.c_name}*", name
    elif kind == "out":
        return f"{t.c_name}*", name
    elif kind == "scalar":
        return t.scalar_c, name
    elif kind == "int":
        return "int", name
    elif kind == "vector":
        vec = get_type(types, "Vector", t.size, t.scalar)
        return f"const {vec.c_name}*" if vec else f"const {t.c_name}*", name
    elif kind == "out_vector":
        vec = get_type(types, "Vector", t.size, t.scalar)
        return f"{vec.c_name}*" if vec else f"{t.c_name}*", name
    elif kind == "vector3":
        vec = get_type(types, "Vector", 3, t.scalar)
        return f"const {vec.c_name}*" if vec else f"const EigenVector3{t.scalar}*", name
    elif kind == "quaternion":
        q = get_type(types, "Quaternion", None, t.scalar)
        return f"const {q.c_name}*" if q else f"const EigenQuaternion{t.scalar}*", name
    elif kind == "matrix3":
        mat = get_type(types, "Matrix", 3, t.scalar)
        return f"const {mat.c_name}*" if mat else f"const EigenMatrix3{t.scalar}*", name
    elif kind == "vectorx":
        vec = get_type(types, "VectorX", None, t.scalar)
        return f"const {vec.c_name}*" if vec else f"const EigenVectorX{t.scalar}*", name
    elif kind == "out_vectorx":
        vec = get_type(types, "VectorX", None, t.scalar)
        return f"{vec.c_name}*" if vec else f"EigenVectorX{t.scalar}*", name
    elif kind in ("row", "col", "index"):
        return "int", name
    return "void*", name


def get_zig_arg(
    t: GeneratedType, arg_str: str, types: list[GeneratedType], num_outputs: int = 1
) -> tuple[str, str, bool]:
    """Returns (zig_param_decl, call_arg, is_out)

    num_outputs: how many output parameters this operation has
    - If 1 output: use internal result variable, output not exposed as param
    - If >1 outputs: all outputs exposed as explicit params
    """
    name, kind, _ = parse_arg(arg_str)

    # Check if this is an output parameter
    # Output if: name == "out" (covers out:vector3, out:matrix3, out:quaternion, out:self)
    #         or kind starts with "out_" (covers x:out_vector, u:out, etc.)
    #         or kind == "out" (covers just "out" or "name:out")
    is_output = name == "out" or kind.startswith("out_") or kind == "out"

    if name == "out" and kind == "self":
        # Special case: mutable self
        return None, "self", True
    elif is_output and kind == "out":
        # Generic output of same type (matrix) - e.g., "out" or "u:out"
        if num_outputs > 1:
            return f"{name}: *{t.zig_name}", name, True
        else:
            return None, "&result", True
    elif is_output and kind == "out_vector":
        # Vector output - e.g., "x:out_vector"
        vec = get_type(types, "Vector", t.size, t.scalar)
        zig_type = vec.zig_name if vec else f"Vector{t.size}{t.scalar}"
        if num_outputs > 1:
            return f"{name}: *{zig_type}", name, True
        else:
            return None, "&result", True
    elif is_output and kind == "vector3":
        # Output vector3 - e.g., "out:vector3"
        vec = get_type(types, "Vector", 3, t.scalar)
        zig_type = vec.zig_name if vec else f"Vector3{t.scalar}"
        if num_outputs > 1:
            return f"{name}: *{zig_type}", name, True
        else:
            return None, "&result", True
    elif is_output and kind == "matrix3":
        # Output matrix3 - e.g., "out:matrix3"
        mat = get_type(types, "Matrix", 3, t.scalar)
        zig_type = mat.zig_name if mat else f"Matrix3{t.scalar}"
        if num_outputs > 1:
            return f"{name}: *{zig_type}", name, True
        else:
            return None, "&result", True
    elif is_output and kind == "quaternion":
        # Output quaternion - e.g., "out:quaternion"
        q = get_type(types, "Quaternion", None, t.scalar)
        zig_type = q.zig_name if q else f"Quaternion{t.scalar}"
        if num_outputs > 1:
            return f"{name}: *{zig_type}", name, True
        else:
            return None, "&result", True
    elif kind == "self":
        return f"self: *const {t.zig_name}", "self", False
    elif kind == "other":
        return f"other: *const {t.zig_name}", "other", False
    elif kind == "scalar":
        return f"{name}: {t.scalar_zig}", name, False
    elif kind == "int":
        return f"{name}: usize", f"@intCast({name})", False
    elif kind == "vector":
        vec = get_type(types, "Vector", t.size, t.scalar)
        zig_type = vec.zig_name if vec else t.zig_name
        return f"{name}: *const {zig_type}", name, False
    elif kind == "vector3":
        vec = get_type(types, "Vector", 3, t.scalar)
        zig_type = vec.zig_name if vec else f"Vector3{t.scalar}"
        return f"{name}: *const {zig_type}", name, False
    elif kind == "quaternion":
        q = get_type(types, "Quaternion", None, t.scalar)
        zig_type = q.zig_name if q else f"Quaternion{t.scalar}"
        return f"{name}: *const {zig_type}", name, False
    elif kind == "matrix3":
        mat = get_type(types, "Matrix", 3, t.scalar)
        zig_type = mat.zig_name if mat else f"Matrix3{t.scalar}"
        return f"{name}: *const {zig_type}", name, False
    elif kind == "vectorx":
        vec = get_type(types, "VectorX", None, t.scalar)
        zig_type = vec.zig_name if vec else f"VectorX{t.scalar}"
        return f"{name}: *const {zig_type}", name, False
    elif kind == "out_vectorx":
        vec = get_type(types, "VectorX", None, t.scalar)
        zig_type = vec.zig_name if vec else f"VectorX{t.scalar}"
        return f"{name}: *{zig_type}", name, True
    elif kind in ("row", "col", "index"):
        return f"{name}: usize", f"@intCast({name})", False
    return f"{name}: *anyopaque", name, False


def get_zig_extern_arg(
    t: GeneratedType, arg_str: str, types: list[GeneratedType]
) -> str:
    """Returns zig extern fn arg type"""
    name, kind, _ = parse_arg(arg_str)

    if kind == "self":
        return f"*const {t.zig_name}"
    elif kind == "other":
        return f"*const {t.zig_name}"
    elif kind == "out":
        return f"*{t.zig_name}"
    elif kind == "scalar":
        return t.scalar_zig
    elif kind == "int":
        return "c_int"
    elif kind == "vector":
        vec = get_type(types, "Vector", t.size, t.scalar)
        return f"*const {vec.zig_name}" if vec else f"*const {t.zig_name}"
    elif kind == "out_vector":
        vec = get_type(types, "Vector", t.size, t.scalar)
        return f"*{vec.zig_name}" if vec else f"*{t.zig_name}"
    elif kind == "vector3":
        vec = get_type(types, "Vector", 3, t.scalar)
        return f"*const {vec.zig_name}" if vec else f"*const Vector3{t.scalar}"
    elif kind == "quaternion":
        q = get_type(types, "Quaternion", None, t.scalar)
        return f"*const {q.zig_name}" if q else f"*const Quaternion{t.scalar}"
    elif kind == "matrix3":
        mat = get_type(types, "Matrix", 3, t.scalar)
        return f"*const {mat.zig_name}" if mat else f"*const Matrix3{t.scalar}"
    elif kind == "vectorx":
        vec = get_type(types, "VectorX", None, t.scalar)
        return f"*const {vec.zig_name}" if vec else f"*const VectorX{t.scalar}"
    elif kind == "out_vectorx":
        vec = get_type(types, "VectorX", None, t.scalar)
        return f"*{vec.zig_name}" if vec else f"*VectorX{t.scalar}"
    elif kind in ("row", "col", "index"):
        return "c_int"
    return "*anyopaque"


def get_out_type(
    t: GeneratedType, args: list[str], types: list[GeneratedType]
) -> tuple[str, str]:
    """Returns (zig_type, c_type) for out parameter"""
    for arg_str in args:
        name, kind, _ = parse_arg(arg_str)
        if kind == "out":
            return t.zig_name, t.c_name
        elif kind == "out_vector":
            vec = get_type(types, "Vector", t.size, t.scalar)
            return (vec.zig_name, vec.c_name) if vec else (t.zig_name, t.c_name)
        elif kind == "out:vector3":
            vec = get_type(types, "Vector", 3, t.scalar)
            return (
                (vec.zig_name, vec.c_name)
                if vec
                else (f"Vector3{t.scalar}", f"EigenVector3{t.scalar}")
            )
        elif kind == "out:matrix3":
            mat = get_type(types, "Matrix", 3, t.scalar)
            return (
                (mat.zig_name, mat.c_name)
                if mat
                else (f"Matrix3{t.scalar}", f"EigenMatrix3{t.scalar}")
            )
        elif kind == "out:quaternion":
            q = get_type(types, "Quaternion", None, t.scalar)
            return (
                (q.zig_name, q.c_name)
                if q
                else (f"Quaternion{t.scalar}", f"EigenQuaternion{t.scalar}")
            )

    # Check for colon syntax
    for arg_str in args:
        if ":" in arg_str:
            name, kind = arg_str.split(":", 1)
            if name == "out":
                if kind == "vector3":
                    vec = get_type(types, "Vector", 3, t.scalar)
                    return (
                        (vec.zig_name, vec.c_name)
                        if vec
                        else (f"Vector3{t.scalar}", f"EigenVector3{t.scalar}")
                    )
                elif kind == "matrix3":
                    mat = get_type(types, "Matrix", 3, t.scalar)
                    return (
                        (mat.zig_name, mat.c_name)
                        if mat
                        else (f"Matrix3{t.scalar}", f"EigenMatrix3{t.scalar}")
                    )
                elif kind == "quaternion":
                    q = get_type(types, "Quaternion", None, t.scalar)
                    return (
                        (q.zig_name, q.c_name)
                        if q
                        else (f"Quaternion{t.scalar}", f"EigenQuaternion{t.scalar}")
                    )

    return t.zig_name, t.c_name


# C Header Generation


def generate_c_header(config, types: list[GeneratedType]) -> str:
    lines = [
        "// Auto-generated by generator/generate.py - DO NOT EDIT",
        "#ifndef EIGEN_BINDINGS_H",
        "#define EIGEN_BINDINGS_H",
        "",
        "#include <stdbool.h>",
        "",
        "#ifdef __cplusplus",
        'extern "C" {',
        "#endif",
        "",
    ]

    for t in types:
        if t.category == "dynamic_matrix":
            lines.append(
                f"typedef struct {{ {t.scalar_c}* data; int rows; int cols; }} {t.c_name};"
            )
        elif t.category == "dynamic_vector":
            lines.append(
                f"typedef struct {{ {t.scalar_c}* data; int size; }} {t.c_name};"
            )
        else:
            lines.append(
                f"typedef struct {{ {t.scalar_c} data[{t.data_len}]; }} {t.c_name};"
            )
    lines.append("")

    for t in types:
        ops = config["operations"].get(t.base, [])
        for op in ops:
            if not should_include_op(t, op):
                continue
            lines.append(gen_c_decl(t, op, types))
        lines.append("")

    lines.extend(
        [
            "#ifdef __cplusplus",
            "}",
            "#endif",
            "",
            "#endif",
        ]
    )

    return "\n".join(lines)


def gen_c_decl(t: GeneratedType, op: dict, types: list[GeneratedType]) -> str:
    name = func_name(t, op["name"])
    ret = op["ret"]

    if ret == "void":
        ret_type = "void"
    elif ret == "bool":
        ret_type = "bool"
    elif ret == "scalar":
        ret_type = t.scalar_c
    elif ret == "int":
        ret_type = "int"
    else:
        ret_type = "void"

    args = []
    for arg in op["args"]:
        c_type, param_name = get_c_arg(t, arg, types)
        args.append(f"{c_type} {param_name}")

    return f"{ret_type} {name}({', '.join(args)});"


# C++ Implementation Generation


def generate_cpp_impl(config, types: list[GeneratedType]) -> str:
    lines = [
        "// Auto-generated by generator/generate.py - DO NOT EDIT",
        '#include "bindings.h"',
        "#include <Eigen/Core>",
        "#include <Eigen/Dense>",
        "#include <Eigen/Geometry>",
        "",
        "using namespace Eigen;",
        "",
    ]

    for t in types:
        ops = config["operations"].get(t.base, [])
        for op in ops:
            if not should_include_op(t, op):
                continue
            lines.append(gen_cpp_impl(t, op, types))

    return "\n".join(lines)


def gen_cpp_impl(t: GeneratedType, op: dict, types: list[GeneratedType]) -> str:
    fn_name = func_name(t, op["name"])
    ret = op["ret"]

    if ret == "void":
        ret_type = "void"
    elif ret == "bool":
        ret_type = "bool"
    elif ret == "scalar":
        ret_type = t.scalar_c
    elif ret == "int":
        ret_type = "int"
    else:
        ret_type = "void"

    args = []
    for arg in op["args"]:
        c_type, param_name = get_c_arg(t, arg, types)
        args.append(f"{c_type} {param_name}")

    body = gen_cpp_body(t, op, types)

    return f"{ret_type} {fn_name}({', '.join(args)}) {{\n{body}}}\n"


def gen_cpp_body(t: GeneratedType, op: dict, types: list[GeneratedType]) -> str:
    cpp_template = op.get("cpp", "")
    if not cpp_template:
        return "    // TODO\n"

    E = t.eigen_type
    s = t.scalar

    S = "f" if t.scalar == "f" else "d"
    replacements = {
        "{E}": E,
        "{s}": s,
        "{S}": S,
        "{scalar_cpp}": t.scalar_cpp,
    }

    def map_ptr(eigen_t: str, ptr_expr: str, is_const: bool = True) -> str:
        const_str = "const " if is_const else ""
        # Cast array to pointer for Eigen::Map constructor
        return f"Map<{const_str}{eigen_t}>(({const_str}{t.scalar_cpp}*){ptr_expr})"

    for arg_str in op["args"]:
        name, kind, _ = parse_arg(arg_str)

        if name == "out" and kind == "self":
            if t.category in ("dynamic_matrix", "dynamic_vector"):
                # Dynamic types don't need cast, data is already pointer
                replacements["{out}"] = (
                    f"Map<{E}>({name}->data, {name}->rows, {name}->cols)"
                    if t.category == "dynamic_matrix"
                    else f"Map<{E}>({name}->data, {name}->size)"
                )
            else:
                replacements["{out}"] = map_ptr(E, f"{name}->data", is_const=False)
        elif kind == "self":
            if t.category in ("dynamic_matrix", "dynamic_vector"):
                replacements["{self}"] = (
                    f"Map<const {E}>(self->data, self->rows, self->cols)"
                    if t.category == "dynamic_matrix"
                    else f"Map<const {E}>(self->data, self->size)"
                )
            else:
                replacements["{self}"] = map_ptr(E, "self->data", is_const=True)
        elif kind == "other":
            if t.category in ("dynamic_matrix", "dynamic_vector"):
                replacements["{other}"] = (
                    f"Map<const {E}>(other->data, other->rows, other->cols)"
                    if t.category == "dynamic_matrix"
                    else f"Map<const {E}>(other->data, other->size)"
                )
            else:
                replacements["{other}"] = map_ptr(E, "other->data", is_const=True)
        elif kind == "out":
            if t.category in ("dynamic_matrix", "dynamic_vector"):
                map_expr = (
                    f"Map<{E}>({name}->data, {name}->rows, {name}->cols)"
                    if t.category == "dynamic_matrix"
                    else f"Map<{E}>({name}->data, {name}->size)"
                )
            else:
                map_expr = map_ptr(E, f"{name}->data", is_const=False)
            replacements[f"{{{name}}}"] = map_expr
            if name == "out":
                replacements["{out}"] = map_expr
        elif kind == "scalar":
            replacements[f"{{{name}}}"] = name
        elif kind == "int":
            replacements[f"{{{name}}}"] = name
        elif kind == "vector":
            vec = get_type(types, "Vector", t.size, t.scalar)
            ve = vec.eigen_type if vec else f"Vector{t.size}{t.scalar}"
            replacements[f"{{{name}}}"] = map_ptr(ve, f"{name}->data", is_const=True)
        elif kind == "out_vector":
            vec = get_type(types, "Vector", t.size, t.scalar)
            ve = vec.eigen_type if vec else f"Vector{t.size}{t.scalar}"
            map_expr = map_ptr(ve, f"{name}->data", is_const=False)
            replacements[f"{{{name}}}"] = map_expr
        elif kind == "vector3":
            vec = get_type(types, "Vector", 3, t.scalar)
            ve = vec.eigen_type if vec else f"Vector3{t.scalar}"
            replacements[f"{{{name}}}"] = map_ptr(ve, f"{name}->data", is_const=True)
        elif kind == "quaternion":
            q = get_type(types, "Quaternion", None, t.scalar)
            qe = q.eigen_type if q else f"Quaternion{t.scalar}"
            replacements[f"{{{name}}}"] = map_ptr(qe, f"{name}->data", is_const=True)
        elif kind == "matrix3":
            mat = get_type(types, "Matrix", 3, t.scalar)
            me = mat.eigen_type if mat else f"Matrix3{t.scalar}"
            replacements[f"{{{name}}}"] = map_ptr(me, f"{name}->data", is_const=True)
        elif kind == "vectorx":
            # Dynamic vector - no map needed for template, replaced inline
            pass
        elif kind in ("row", "col", "index"):
            replacements[f"{{{name}}}"] = name

    # Handle special out types (out:vector3, out:matrix3, etc.)
    for arg_str in op["args"]:
        if ":" in arg_str:
            name, kind = arg_str.split(":", 1)
            if name == "out":
                if kind == "vector3":
                    vec = get_type(types, "Vector", 3, t.scalar)
                    ve = vec.eigen_type if vec else f"Vector3{t.scalar}"
                    replacements["{out}"] = map_ptr(ve, "out->data", is_const=False)
                elif kind == "matrix3":
                    mat = get_type(types, "Matrix", 3, t.scalar)
                    me = mat.eigen_type if mat else f"Matrix3{t.scalar}"
                    replacements["{out}"] = map_ptr(me, "out->data", is_const=False)
                elif kind == "quaternion":
                    q = get_type(types, "Quaternion", None, t.scalar)
                    qe = q.eigen_type if q else f"Quaternion{t.scalar}"
                    replacements["{out}"] = map_ptr(qe, "out->data", is_const=False)
                elif kind == "vectorx":
                    # Dynamic vector out - handled inline in template
                    pass
                elif kind == "self":
                    if t.category in ("dynamic_matrix", "dynamic_vector"):
                        replacements["{out}"] = (
                            f"Map<{E}>({name}->data, {name}->rows, {name}->cols)"
                            if t.category == "dynamic_matrix"
                            else f"Map<{E}>({name}->data, {name}->size)"
                        )
                    else:
                        replacements["{out}"] = map_ptr(
                            E, f"{name}->data", is_const=False
                        )

    body = cpp_template
    for key, val in replacements.items():
        body = body.replace(key, val)

    lines = body.split(";")
    formatted = ""
    for line in lines:
        line = line.strip()
        if line:
            formatted += f"    {line};\n"

    return formatted if formatted else "    // TODO\n"


# Zig Bindings Generation


def generate_zig_bindings(config, types: list[GeneratedType]) -> str:
    has_dynamic = any(t.category in ("dynamic_matrix", "dynamic_vector") for t in types)

    lines = [
        "// Auto-generated by generator/generate.py - DO NOT EDIT",
        "",
    ]

    if has_dynamic:
        lines.append('const std = @import("std");')
        lines.append("")

    lines.append("// extern declarations (linked via build.zig)")
    for t in types:
        ops = config["operations"].get(t.base, [])
        for op in ops:
            if not should_include_op(t, op):
                continue
            lines.append(gen_zig_extern_decl(t, op, types))
    lines.append("")

    for t in types:
        lines.append(gen_zig_struct(t, config, types))

    return "\n".join(lines)


def gen_zig_extern_decl(t: GeneratedType, op: dict, types: list[GeneratedType]) -> str:
    fn_name = func_name(t, op["name"])
    ret = op["ret"]

    if ret == "void":
        ret_type = "void"
    elif ret == "bool":
        ret_type = "bool"
    elif ret == "scalar":
        ret_type = t.scalar_zig
    elif ret == "int":
        ret_type = "c_int"
    else:
        ret_type = "void"

    args = []
    for arg in op["args"]:
        args.append(get_zig_extern_arg(t, arg, types))

    return f"extern fn {fn_name}({', '.join(args)}) {ret_type};"


def gen_zig_struct(t: GeneratedType, config, types: list[GeneratedType]) -> str:
    lines = [f"pub const {t.zig_name} = extern struct {{"]

    if t.category == "dynamic_matrix":
        lines.append(f"    data: ?[*]{t.scalar_zig},")
        lines.append("    rows: c_int,")
        lines.append("    cols: c_int,")
    elif t.category == "dynamic_vector":
        lines.append(f"    data: ?[*]{t.scalar_zig},")
        lines.append("    size: c_int,")
    else:
        lines.append(f"    data: [{t.data_len}]{t.scalar_zig},")
    lines.append("")

    if t.base == "Matrix":
        lines.extend(gen_zig_matrix_consts(t))
    elif t.base == "Vector":
        lines.extend(gen_zig_vector_consts(t))
    elif t.base == "Quaternion":
        lines.extend(gen_zig_quaternion_consts(t))
    elif t.base == "AngleAxis":
        lines.extend(gen_zig_angle_axis_consts(t))
    elif t.base == "MatrixX":
        lines.extend(gen_zig_dynamic_matrix_methods(t))
    elif t.base == "VectorX":
        lines.extend(gen_zig_dynamic_vector_methods(t))

    ops = config["operations"].get(t.base, [])
    for op in ops:
        if not should_include_op(t, op):
            continue
        # Skip create/destroy for dynamic types - handled specially
        if t.category in ("dynamic_matrix", "dynamic_vector") and op["name"] in (
            "create",
            "destroy",
        ):
            continue
        method = gen_zig_method(t, op, types)
        if method:
            lines.append(method)

    lines.append("};")
    lines.append("")
    return "\n".join(lines)


def gen_zig_matrix_consts(t: GeneratedType) -> list[str]:
    size = t.size or 2
    zero_data = ", ".join(["0"] * t.data_len)

    identity_data = []
    for i in range(t.data_len):
        row = i % size
        col = i // size
        identity_data.append("1" if row == col else "0")

    lines = [
        f"    pub const zero: {t.zig_name} = .{{ .data = .{{ {zero_data} }} }};",
        f"    pub const identity: {t.zig_name} = .{{ .data = .{{ {', '.join(identity_data)} }} }};",
        "",
    ]

    if size == 2:
        lines.extend(
            [
                f"    pub fn init(m00: {t.scalar_zig}, m01: {t.scalar_zig}, m10: {t.scalar_zig}, m11: {t.scalar_zig}) {t.zig_name} {{",
                "        return .{ .data = .{ m00, m10, m01, m11 } };",
                "    }",
                "",
            ]
        )
    elif size == 3:
        params = ", ".join(
            [f"m{r}{c}: {t.scalar_zig}" for r in range(3) for c in range(3)]
        )
        data = ", ".join([f"m{r}{c}" for c in range(3) for r in range(3)])
        lines.extend(
            [
                f"    pub fn init({params}) {t.zig_name} {{",
                f"        return .{{ .data = .{{ {data} }} }};",
                "    }",
                "",
            ]
        )
    elif size == 4:
        params = ", ".join(
            [f"m{r}{c}: {t.scalar_zig}" for r in range(4) for c in range(4)]
        )
        data = ", ".join([f"m{r}{c}" for c in range(4) for r in range(4)])
        lines.extend(
            [
                f"    pub fn init({params}) {t.zig_name} {{",
                f"        return .{{ .data = .{{ {data} }} }};",
                "    }",
                "",
            ]
        )

    lines.extend(
        [
            f"    pub fn get(self: *const {t.zig_name}, row: usize, col: usize) {t.scalar_zig} {{",
            f"        return self.data[col * {size} + row];",
            "    }",
            "",
            f"    pub fn set(self: *{t.zig_name}, row: usize, col: usize, value: {t.scalar_zig}) void {{",
            f"        self.data[col * {size} + row] = value;",
            "    }",
            "",
        ]
    )

    return lines


def gen_zig_vector_consts(t: GeneratedType) -> list[str]:
    size = t.size or 2
    zero_data = ", ".join(["0"] * t.data_len)

    lines = [f"    pub const zero: {t.zig_name} = .{{ .data = .{{ {zero_data} }} }};"]

    components = ["x", "y", "z", "w"][:size]
    for i, comp in enumerate(components):
        unit_data = ["0"] * size
        unit_data[i] = "1"
        lines.append(
            f"    pub const unit_{comp}: {t.zig_name} = .{{ .data = .{{ {', '.join(unit_data)} }} }};"
        )

    lines.append("")

    params = ", ".join([f"v{c}: {t.scalar_zig}" for c in components])
    data_init = ", ".join([f"v{c}" for c in components])
    lines.append(f"    pub fn init({params}) {t.zig_name} {{")
    lines.append(f"        return .{{ .data = .{{ {data_init} }} }};")
    lines.append("    }")
    lines.append("")

    for i, comp in enumerate(components):
        lines.append(
            f"    pub fn {comp}(self: *const {t.zig_name}) {t.scalar_zig} {{ return self.data[{i}]; }}"
        )
    lines.append("")

    return lines


def gen_zig_quaternion_consts(t: GeneratedType) -> list[str]:
    return [
        f"    pub const identity: {t.zig_name} = .{{ .data = .{{ 0, 0, 0, 1 }} }};",
        "",
        f"    pub fn init(vx: {t.scalar_zig}, vy: {t.scalar_zig}, vz: {t.scalar_zig}, vw: {t.scalar_zig}) {t.zig_name} {{",
        "        return .{ .data = .{ vx, vy, vz, vw } };",
        "    }",
        "",
    ]


def gen_zig_angle_axis_consts(t: GeneratedType) -> list[str]:
    return [
        f"    pub const identity: {t.zig_name} = .{{ .data = .{{ 0, 0, 0, 1 }} }};",
        "",
    ]


def gen_zig_dynamic_matrix_methods(t: GeneratedType) -> list[str]:
    fn_create = func_name(t, "create")
    fn_destroy = func_name(t, "destroy")
    return [
        f"    pub fn init(allocator: std.mem.Allocator, num_rows: usize, num_cols: usize) !{t.zig_name} {{",
        f"        const data = try allocator.alloc({t.scalar_zig}, num_rows * num_cols);",
        f"        @memset(data, 0);",
        f"        return .{{ .data = data.ptr, .rows = @intCast(num_rows), .cols = @intCast(num_cols) }};",
        "    }",
        "",
        f"    pub fn initC(num_rows: usize, num_cols: usize) {t.zig_name} {{",
        f"        var result: {t.zig_name} = undefined;",
        f"        {fn_create}(@intCast(num_rows), @intCast(num_cols), &result);",
        "        return result;",
        "    }",
        "",
        f"    pub fn deinit(self: *{t.zig_name}, allocator: std.mem.Allocator) void {{",
        f"        if (self.data) |ptr| {{",
        f"            const size: usize = @intCast(self.rows * self.cols);",
        f"            allocator.free(ptr[0..size]);",
        "        }",
        "        self.* = .{ .data = null, .rows = 0, .cols = 0 };",
        "    }",
        "",
        f"    pub fn deinitC(self: *{t.zig_name}) void {{",
        f"        {fn_destroy}(self);",
        "    }",
        "",
        f"    pub fn rowCount(self: *const {t.zig_name}) usize {{",
        "        return @intCast(self.rows);",
        "    }",
        "",
        f"    pub fn colCount(self: *const {t.zig_name}) usize {{",
        "        return @intCast(self.cols);",
        "    }",
        "",
        f"    pub fn get(self: *const {t.zig_name}, row: usize, col: usize) {t.scalar_zig} {{",
        f"        const r: usize = @intCast(self.rows);",
        "        return self.data.?[col * r + row];",
        "    }",
        "",
        f"    pub fn set(self: *{t.zig_name}, row: usize, col: usize, value: {t.scalar_zig}) void {{",
        f"        const r: usize = @intCast(self.rows);",
        "        self.data.?[col * r + row] = value;",
        "    }",
        "",
    ]


def gen_zig_dynamic_vector_methods(t: GeneratedType) -> list[str]:
    fn_create = func_name(t, "create")
    fn_destroy = func_name(t, "destroy")
    return [
        f"    pub fn init(allocator: std.mem.Allocator, num_elements: usize) !{t.zig_name} {{",
        f"        const data = try allocator.alloc({t.scalar_zig}, num_elements);",
        f"        @memset(data, 0);",
        f"        return .{{ .data = data.ptr, .size = @intCast(num_elements) }};",
        "    }",
        "",
        f"    pub fn initC(num_elements: usize) {t.zig_name} {{",
        f"        var result: {t.zig_name} = undefined;",
        f"        {fn_create}(@intCast(num_elements), &result);",
        "        return result;",
        "    }",
        "",
        f"    pub fn deinit(self: *{t.zig_name}, allocator: std.mem.Allocator) void {{",
        f"        if (self.data) |ptr| {{",
        f"            const count: usize = @intCast(self.size);",
        f"            allocator.free(ptr[0..count]);",
        "        }",
        "        self.* = .{ .data = null, .size = 0 };",
        "    }",
        "",
        f"    pub fn deinitC(self: *{t.zig_name}) void {{",
        f"        {fn_destroy}(self);",
        "    }",
        "",
        f"    pub fn len(self: *const {t.zig_name}) usize {{",
        "        return @intCast(self.size);",
        "    }",
        "",
        f"    pub fn get(self: *const {t.zig_name}, index: usize) {t.scalar_zig} {{",
        "        return self.data.?[index];",
        "    }",
        "",
        f"    pub fn set(self: *{t.zig_name}, index: usize, value: {t.scalar_zig}) void {{",
        "        self.data.?[index] = value;",
        "    }",
        "",
    ]


def to_zig_method_name(op_name: str) -> str:
    parts = op_name.split("_")
    result = parts[0]
    for part in parts[1:]:
        result += part.capitalize()
    return result


def gen_zig_method(
    t: GeneratedType, op: dict, types: list[GeneratedType]
) -> Optional[str]:
    op_name = op["name"]
    fn = func_name(t, op_name)
    zig_name = to_zig_method_name(op_name)
    ret = op["ret"]
    args = op["args"]

    # Skip rows/cols/size/coeff for dynamic types - handled in special methods
    if t.category == "dynamic_matrix" and op_name in ("rows", "cols", "coeff"):
        return None
    if t.category == "dynamic_vector" and op_name in ("size", "coeff"):
        return None

    # Count output parameters (excluding out:self which mutates self in-place)
    num_outputs = sum(
        1
        for a in args
        if (parse_arg(a)[1].startswith("out") or parse_arg(a)[0] == "out")
        and parse_arg(a) != ("out", "self", "out")
    )

    has_out = num_outputs > 0 or any(
        parse_arg(a) == ("out", "self", "out") for a in args
    )
    is_self_out = any(parse_arg(a) == ("out", "self", "out") for a in args)
    is_dynamic = t.category in ("dynamic_matrix", "dynamic_vector")
    multi_output = num_outputs > 1

    params = []
    call_args = []

    for arg_str in args:
        name, kind, _ = parse_arg(arg_str)
        zig_param, call_arg, is_out = get_zig_arg(t, arg_str, types, num_outputs)

        if name == "out" and kind == "self":
            # self is mutable for this operation
            params.append(f"self: *{t.zig_name}")
            call_args.append("self")
        elif is_out and (is_dynamic or multi_output):
            # For dynamic types or multi-output ops, pass output as explicit parameter
            if zig_param:
                params.append(zig_param)
                call_args.append(call_arg)
            else:
                out_zig, _ = get_out_type(t, args, types)
                params.append(f"{name}: *{out_zig}")
                call_args.append(name)
        elif is_out:
            call_args.append(call_arg)
        elif zig_param:
            params.append(zig_param)
            call_args.append(call_arg)

    if ret == "scalar":
        ret_type = t.scalar_zig
        body = f"return {fn}({', '.join(call_args)});"
    elif ret == "int":
        ret_type = "usize"
        body = f"return @intCast({fn}({', '.join(call_args)}));"
    elif ret == "bool" and op_name == "inverse" and t.base == "Matrix":
        ret_type = f"?{t.zig_name}"
        body = f"""var result: {t.zig_name} = undefined;
        if ({fn}({", ".join(call_args)})) {{
            return result;
        }}
        return null;"""
    elif ret == "bool":
        # Bool return (e.g., cholesky_solve, ldlt_solve, eigenvalues)
        if multi_output or is_dynamic:
            # Multi-output or dynamic: outputs passed as params, return bool
            ret_type = "bool"
            body = f"return {fn}({', '.join(call_args)});"
        else:
            # Single output: wrap in optional
            out_zig, _ = get_out_type(t, args, types)
            ret_type = f"?{out_zig}"
            body = f"""var result: {out_zig} = undefined;
        if ({fn}({", ".join(call_args)})) {{
            return result;
        }}
        return null;"""
    elif has_out and (is_dynamic or multi_output) and not is_self_out:
        # Dynamic types or multi-output: outputs passed as parameters, return void
        ret_type = "void"
        body = f"{fn}({', '.join(call_args)});"
    elif has_out and not is_self_out:
        out_zig, _ = get_out_type(t, args, types)
        ret_type = out_zig
        body = f"""var result: {out_zig} = undefined;
        {fn}({", ".join(call_args)});
        return result;"""
    elif is_self_out:
        ret_type = "void"
        body = f"{fn}({', '.join(call_args)});"
    else:
        ret_type = "void"
        body = f"{fn}({', '.join(call_args)});"

    return f"""    pub fn {zig_name}({", ".join(params)}) {ret_type} {{
        {body}
    }}
"""


# Test Generation


def generate_zig_tests(config, types: list[GeneratedType]) -> str:
    lines = [
        "// Auto-generated by generator/generate.py - DO NOT EDIT",
        'const std = @import("std");',
        'const eigen = @import("bindings.zig");',
        "",
    ]

    type_names = set()
    for t in types:
        type_names.add(t.zig_name)

    for name in sorted(type_names):
        lines.append(f"const {name} = eigen.{name};")

    lines.append("")
    lines.append("fn expectApprox(expected: anytype, actual: anytype) !void {")
    lines.append(
        "    const exp_f32: f32 = if (@TypeOf(expected) == comptime_float) @as(f32, expected) else @floatCast(expected);"
    )
    lines.append("    const act_f32: f32 = @floatCast(actual);")
    lines.append("    try std.testing.expectApproxEqAbs(exp_f32, act_f32, 0.0001);")
    lines.append("}")
    lines.append("")

    tests = config.get("tests", {})
    for base_name, test_list in tests.items():
        for test in test_list:
            test_name = test["name"]
            for_types = test.get("for", [])
            body = test["body"]

            for type_suffix in for_types:
                full_type = f"{base_name}{type_suffix}"
                test_body = body.replace("{T}", full_type)
                test_body = test_body.replace(
                    "{s}", type_suffix[-1] if type_suffix else "f"
                )

                lines.append(f'test "{full_type} {test_name}" {{')
                for line in test_body.split("\n"):
                    lines.append(f"    {line}")
                lines.append("}")
                lines.append("")

    return "\n".join(lines)


def main():
    config = load_config()
    types = build_types(config)

    os.makedirs(SRC_DIR, exist_ok=True)

    c_header = generate_c_header(config, types)
    with open(SRC_DIR / "bindings.h", "w") as f:
        f.write(c_header)
    print(f"Generated: {SRC_DIR / 'bindings.h'}")

    cpp_impl = generate_cpp_impl(config, types)
    with open(SRC_DIR / "bindings.cpp", "w") as f:
        f.write(cpp_impl)
    print(f"Generated: {SRC_DIR / 'bindings.cpp'}")

    zig_bindings = generate_zig_bindings(config, types)
    with open(SRC_DIR / "bindings.zig", "w") as f:
        f.write(zig_bindings)
    print(f"Generated: {SRC_DIR / 'bindings.zig'}")

    zig_tests = generate_zig_tests(config, types)
    with open(SRC_DIR / "tests.zig", "w") as f:
        f.write(zig_tests)
    print(f"Generated: {SRC_DIR / 'tests.zig'}")


if __name__ == "__main__":
    main()
