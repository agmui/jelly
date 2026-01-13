load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("//Jelly:precompiled_headers.bzl", "precompiled_headers")

# needed to get precompiled_headers to work because Log.h is our lib
cc_library(
    name = "JellyUtils",
    srcs = ["src/Log.cpp"],
    hdrs = [
        "src/Asserts.h",
        "src/Log.h",
    ],
    deps = ["@spdlog"],
)

precompiled_headers(
    name = "pch",
    main = "src/jlpch.h",
    deps = [
        ":JellyUtils",
        "//Jelly/thirdparty:imgui",
        "//Jelly/thirdparty/glad",
        "@glfw",
        "@glm",
    ],
    #    copts = [],
)

cc_library(
    name = "JellyEngine",
    srcs = [
        "src/Application.cpp",
        "src/IWindow.cpp",
        "src/ImGui/ImGuiLayer.cpp",
        "src/Layers/LayerStack.cpp",
        "src/Platform/Linux/GLFWLinux.cpp",
        "src/Platform/Linux/LinuxInput.cpp",
        "src/Platform/OpenGL/OpenGLBuffer.cpp",
        "src/Platform/OpenGL/OpenGLContext.cpp",
        "src/Platform/OpenGL/OpenGLRenderAPI.cpp",
        "src/Platform/OpenGL/OpenGLVertexArray.cpp",
        "src/Renderer/Buffer.cpp",
        "src/Renderer/IRendererAPI.cpp",
        "src/Renderer/IVertexArray.cpp",
        "src/Renderer/RenderCommand.cpp",
        "src/Renderer/Renderer.cpp",
        "src/Renderer/Shader.cpp",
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
        "src/IWindow.h",
        "src/ImGui/ImGuiLayer.h",
        "src/Input.h",
        "src/Jelly.h",
        "src/JellyEntryPoint.h",
        "src/Layers/ILayer.h",
        "src/Layers/LayerStack.h",
        "src/Platform/Linux/GLFWLinux.h",
        "src/Platform/Linux/LinuxInput.h",
        "src/Platform/OpenGL/OpenGLBuffer.h",
        "src/Platform/OpenGL/OpenGLContext.h",
        "src/Platform/OpenGL/OpenGLRenderAPI.h",
        "src/Platform/OpenGL/OpenGLVertexArray.h",
        "src/Renderer/Buffer.h",
        "src/Renderer/IGraphicsContext.h",
        "src/Renderer/IRendererAPI.h",
        "src/Renderer/IVertexArray.h",
        "src/Renderer/RenderCommand.h",
        "src/Renderer/Renderer.h",
        "src/Renderer/Shader.h",
    ],
    copts = [
        "-IJelly/src",
        "-Winvalid-pch",
        "-Werror",
    ],
    defines = [
        "JELLY_DEBUG",
        "JEL_PLATFORM_LINUX",
        "JEL_RENDERER_OPENGL",
    ],
    linkopts = [
        "-lm",
        "-lGL",  #TODO: maybe to prevent all this build from source with git submodules
        "-lEGL",  # for wayland
        "-lglut",
        "-ldl",
    ],  # needed for glfw
    visibility = ["//JellyEditor:__pkg__"],
    deps = [
        ":pch",
    ],
)
