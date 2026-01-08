load("@rules_cc//cc:cc_library.bzl", "cc_library")

cc_library(
    name = "JellyEngine",
    srcs = [
        "src/Application.cpp",
        "src/Log.cpp",
    ],
    hdrs = [
        "src/Application.h",
        "src/Event/IEvent.h",
        "src/Event/KeyCodes.h",
        "src/Event/KeyEvent.h",
        "src/Event/MouseCodes.h",
        "src/Event/MouseEvent.h",
        "src/Event/RenderEvent.h",
        "src/Event/WindowEvent.h",
        "src/Jelly.h",
        "src/JellyEntryPoint.h",
        "src/Log.h",
    ],
    visibility = ["//JellyEditor:__pkg__"],
    deps = ["@spdlog"],
)
