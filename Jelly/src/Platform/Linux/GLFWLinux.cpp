//
// Created by agmui on 1/8/26.
//

#include "Input.h"
#include "LinuxInput.h"
#include "GLFWLinux.h"

namespace jel {
    static uint8_t s_GLFWWindowCount = 0;

    GLFWLinux::GLFWLinux(const WindowProps &windowProps) {
        init(windowProps); // TODO: maybe have client app call init instead of running in constructor
    }

    Input *Input::s_Instance = new LinuxInput();
    bool GLFWLinux::init(const WindowProps &windowProps) {
        JEL_ENGINE_INFO("Creating window: \"{}\" ({},{}) VSync = {}", windowProps.title, windowProps.width,
                        windowProps.height, windowProps.VSync);

        if (s_GLFWWindowCount == 0) {
            if (!glfwInit())
                JEL_ENGINE_CRITICAL("Failed to initialize GLFW!");
            glfwSetErrorCallback(GLFWErrorCallback);
        }

        s_GLFWWindowCount++;

        m_Window = glfwCreateWindow(windowProps.width, windowProps.height, windowProps.title.c_str(), nullptr, nullptr);
        if (!m_Window) {
            JEL_ENGINE_CRITICAL("Failed to generate GLFW window!");
            return false;
        }

        m_PosX = 0;// TODO:
        m_PosY = 0;// TODO:
        m_Width = windowProps.width;
        m_Height = windowProps.height;
        m_VSync = windowProps.VSync;
        m_Title = windowProps.title;

        glfwMakeContextCurrent(m_Window);
        if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) JEL_ENGINE_CRITICAL("Failed to initialize Glad!");
        glfwSetWindowUserPointer(m_Window, this);

        setVSync(windowProps.VSync); // Note: must be after glfwMakeContextCurrent

        glfwSetWindowCloseCallback(m_Window, GLFWWindowCloseCallback);
        glfwSetKeyCallback(m_Window, GLFWKeyCallback);
        glfwSetCharCallback(m_Window, GLFWCharCallback);
        glfwSetMouseButtonCallback(m_Window, GLFWMouseButtonCallback);
        glfwSetCursorPosCallback(m_Window, GLFWMousePositionCallback);
        glfwSetScrollCallback(m_Window, GLFWScrollCallback);
        glfwSetFramebufferSizeCallback(m_Window, GLFWWindowResizeCallback);
        return true;
    }

    GLFWLinux::~GLFWLinux() {
        JEL_ENGINE_INFO("Closing window: \"{}\"", m_Title);

        glfwDestroyWindow(m_Window);
        s_GLFWWindowCount--;
        if (s_GLFWWindowCount == 0)
            glfwTerminate();
    }

    void GLFWLinux::onUpdate() {
        glfwPollEvents();
        glfwSwapBuffers(m_Window);
    }

    void GLFWLinux::setTitle(const std::string &title) {
        glfwSetWindowTitle(m_Window, title.c_str());
    }

    std::string &GLFWLinux::getTitle() {
        return m_Title;
    }

    int GLFWLinux::getWidth() const {
        return m_Width;
    }

    int GLFWLinux::getHeight() const {
        return m_Height;
    }

    void GLFWLinux::setEventCallback(const EventCallbackFn &callback) {
        dispatchEvent = callback;
    }

    void GLFWLinux::setVSync(bool enable) {
        m_VSync = enable;
        glfwSwapInterval(enable);
    }

    bool GLFWLinux::isVSync() const {
        return m_VSync;
    }

    // we use glfw close flag so we don't need to make our own;
    bool GLFWLinux::shouldClose() {
        return glfwWindowShouldClose(m_Window);
    }

    void GLFWLinux::setCloseFlag(bool close) {
        glfwSetWindowShouldClose(m_Window, close);
    }

    void GLFWLinux::GLFWKeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods) {
        auto *thisWindow = static_cast<GLFWLinux *>(glfwGetWindowUserPointer(window));

        auto keyCode = static_cast<KeyCode>(key);
        bool ctrl = (mods & GLFW_MOD_CONTROL) != 0;
        bool shift = (mods & GLFW_MOD_SHIFT) != 0;
        bool alt = (mods & GLFW_MOD_ALT) != 0;
        bool super = (mods & GLFW_MOD_SUPER) != 0;

        switch (action) {
            case GLFW_PRESS: {
                KeyPressEvent e{keyCode, ctrl, shift, alt, super};
                thisWindow->dispatchEvent(e);
                break;
            }
            case GLFW_RELEASE: {
                KeyReleaseEvent e{keyCode, ctrl, shift, alt, super};
                thisWindow->dispatchEvent(e);
                break;
            }
            case GLFW_REPEAT: {
                KeyRepeatEvent e{keyCode, ctrl, shift, alt, super};
                thisWindow->dispatchEvent(e);
                break;
            }
            default:
                JEL_ENGINE_CRITICAL("unknown GLFW key callback action!");
        }
    }

    void GLFWLinux::GLFWCharCallback(GLFWwindow *window, unsigned int keycode) {
        auto *thisWindow = static_cast<GLFWLinux *>(glfwGetWindowUserPointer(window));

        KeyTypedEvent e{keycode};
        thisWindow->dispatchEvent(e);
    }

    void GLFWLinux::GLFWMousePositionCallback(GLFWwindow *window, double xpos, double ypos) {
        auto *thisWindow = static_cast<GLFWLinux *>(glfwGetWindowUserPointer(window));

        MouseMoveEvent e{xpos, ypos};
        thisWindow->dispatchEvent(e);
    }

    void GLFWLinux::GLFWMouseButtonCallback(GLFWwindow *window, int button, int action, int mods) {
        auto *thisWindow = static_cast<GLFWLinux *>(glfwGetWindowUserPointer(window));

        auto buttonCode = static_cast<MouseCode>(button);
        switch (action) {
            case GLFW_PRESS: {
                MouseButtonPressEvent e{buttonCode};
                thisWindow->dispatchEvent(e);
                break;
            }
            case GLFW_RELEASE: {
                MouseButtonReleaseEvent e{buttonCode};
                thisWindow->dispatchEvent(e);
                break;
            }
            default:
                JEL_ENGINE_CRITICAL("unknown GLFW mouse button callback action!");
        }
    }

    void GLFWLinux::GLFWScrollCallback(GLFWwindow *window, double xoffset, double yoffset) {
        auto *thisWindow = static_cast<GLFWLinux *>(glfwGetWindowUserPointer(window));

        MouseScrollEvent e{xoffset, yoffset};
        thisWindow->dispatchEvent(e);
    }

    void GLFWLinux::GLFWWindowResizeCallback(GLFWwindow *window, int width, int height) {
        auto *thisWindow = static_cast<GLFWLinux *>(glfwGetWindowUserPointer(window));

        thisWindow->setWidthHeight(width, height);
        WindowResizeEvent e{width, height};
        thisWindow->dispatchEvent(e);
    }

    void GLFWLinux::GLFWWindowCloseCallback(GLFWwindow *window) {
        auto *thisWindow = static_cast<GLFWLinux *>(glfwGetWindowUserPointer(window));

        WindowCloseEvent e{};
        thisWindow->dispatchEvent(e);
    }

    void GLFWLinux::GLFWErrorCallback(int error_code, const char *description) {
        JEL_ENGINE_ERROR("GLFW Error: ({}): {}", error_code, description);
    }

    void *GLFWLinux::getNativeWindow() const {
        return m_Window;
    }


} // jel