//
// Created by agmui on 1/8/26.
//

#include "GLFWLinux.h"

namespace jel {
    static uint8_t s_GLFWWindowCount = 0;

    GLFWLinux::GLFWLinux(const WindowProps &windowProps) {
        init(windowProps);
    }

    bool GLFWLinux::init(const WindowProps &windowProps) {
        JEL_ENGINE_INFO("Creating window {} ({},{}) VSync = {}", windowProps.title, windowProps.width, windowProps.height, windowProps.VSync);

        if(s_GLFWWindowCount == 0){
            if(!glfwInit())
                JEL_ENGINE_CRITICAL("Failed to initialize GLFW!");
        }

        s_GLFWWindowCount++;

        m_Window = glfwCreateWindow(windowProps.width, windowProps.height, windowProps.title.c_str(), nullptr, nullptr);
        if(!m_Window){
            JEL_ENGINE_CRITICAL("Failed to generate GLFW window!");
            return false;
        }

        m_PosX = 0;// TODO:
        m_PosY = 0;// TODO:
        m_Width = windowProps.width;
        m_Height = windowProps.height;
        m_VSync = windowProps.VSync;
        m_Title = windowProps.title;

        setVSync(windowProps.VSync);

        glfwMakeContextCurrent(m_Window);
        glfwSetWindowUserPointer(m_Window, this);
        return true;
    }

    GLFWLinux::~GLFWLinux() {
        JEL_ENGINE_INFO("closing window: {}", m_Title);

        glfwDestroyWindow(m_Window);
        s_GLFWWindowCount--;
        if(s_GLFWWindowCount == 0)
            glfwTerminate();
    }

    void GLFWLinux::onUpdate() {
        glfwPollEvents();
        glfwSwapBuffers(m_Window);
    }

    void GLFWLinux::setTitle(const std::string &title) {
        glfwSetWindowTitle(m_Window, title.c_str());
    }

    int GLFWLinux::getWidth() const {
        return m_Width;
    }

    int GLFWLinux::getHeight() const {
        return m_Height;
    }

    void GLFWLinux::setEventCallback(const EventCallbackFn &callback) {
        eventCallback = callback;
    }

    void GLFWLinux::setVSync(bool enable) {
        m_VSync = enable;
        glfwSwapInterval(enable);
    }

    bool GLFWLinux::isVSync() const {
        return m_VSync;
    }

    bool GLFWLinux::shouldClose() {
        return glfwWindowShouldClose(m_Window);
    }


} // jel