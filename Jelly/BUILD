load("@rules_cc//cc:cc_library.bzl", "cc_library")

cc_library(
    name = "JellyEngine",
    srcs = [
        "src/Application.cpp",
        "src/Log.cpp",
    ],
    hdrs = [
        "src/Application.h",
        "src/Jelly.h",
        "src/JellyEntryPoint.h",
        "src/Log.h",
    ],
    visibility = ["//JellyEditor:__pkg__"],
    deps = ["@spdlog"],
)
