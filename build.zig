const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});

    const eigen_dep = b.dependency("eigen", .{});

    const eigen_c_lib = b.addLibrary(.{
        .name = "eigen_c",
        .linkage = .static,
        .root_module = b.createModule(.{
            .target = target,
            .optimize = optimize,
            .link_libcpp = true,
        }),
    });
    eigen_c_lib.addIncludePath(eigen_dep.path(""));
    eigen_c_lib.addIncludePath(b.path("src"));
    eigen_c_lib.addCSourceFiles(.{
        .files = &.{"src/bindings.cpp"},
        .flags = &.{
            "-std=c++17",
            "-fno-exceptions",
        },
    });
    eigen_c_lib.installHeader(b.path("src/bindings.h"), "bindings.h");
    b.installArtifact(eigen_c_lib);

    const mod = b.addModule("eigen", .{
        .root_source_file = b.path("src/bindings.zig"),
        .target = target,
        .optimize = optimize,
    });
    mod.linkLibrary(eigen_c_lib);

    const cpp_example = b.addExecutable(.{
        .name = "example_cpp",
        .root_module = b.createModule(.{
            .target = target,
            .optimize = optimize,
            .link_libcpp = true,
        }),
    });
    cpp_example.addIncludePath(eigen_dep.path(""));
    cpp_example.addCSourceFiles(.{
        .files = &.{"examples/example.cpp"},
        .flags = &.{"-std=c++17"},
    });
    b.installArtifact(cpp_example);

    const run_cpp_example = b.addRunArtifact(cpp_example);
    run_cpp_example.step.dependOn(b.getInstallStep());

    const run_cpp_step = b.step("run-cpp", "Run C++ example");
    run_cpp_step.dependOn(&run_cpp_example.step);

    const zig_tests = b.addTest(.{
        .root_module = b.createModule(.{
            .root_source_file = b.path("src/tests.zig"),
            .target = target,
            .optimize = optimize,
        }),
    });
    zig_tests.root_module.linkLibrary(eigen_c_lib);

    const run_zig_tests = b.addRunArtifact(zig_tests);

    const test_step = b.step("test", "Run tests");
    test_step.dependOn(&run_zig_tests.step);

    const zig_example = b.addExecutable(.{
        .name = "example",
        .root_module = b.createModule(.{
            .root_source_file = b.path("examples/example.zig"),
            .target = target,
            .optimize = optimize,
            .imports = &.{
                .{ .name = "eigen", .module = mod },
            },
        }),
    });
    zig_example.root_module.linkLibrary(eigen_c_lib);
    b.installArtifact(zig_example);

    const run_zig_example = b.addRunArtifact(zig_example);
    run_zig_example.step.dependOn(b.getInstallStep());

    if (b.args) |args| {
        run_zig_example.addArgs(args);
    }

    const run_step = b.step("run", "Run Zig example");
    run_step.dependOn(&run_zig_example.step);
}
