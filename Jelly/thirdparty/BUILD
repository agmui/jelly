load("@rules_cc//cc:defs.bzl", "cc_library")

cc_library(
    name = "imgui",
    srcs = glob([
        "imgui/*.cpp",
        "imgui/backends/imgui_impl_glfw*.cpp",
        "imgui/backends/imgui_impl_opengl3*.cpp",
    ]),
    hdrs = glob([
        "imgui/*.h",
        "imgui/backends/imgui_impl_glfw*.h",
        "imgui/backends/imgui_impl_opengl3*.h",
    ]),
    includes = [
        "imgui/",
        "imgui/backends/",
    ],
    linkopts = [
        "-lglfw",
        "-lGLEW",
        "-lGLU",
        "-lGL",
        "-lglut",
    ],
    visibility = ["//visibility:public"],
    deps = [
        "@glfw",
        "@glm",
    ],
)
