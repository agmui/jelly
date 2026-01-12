//
// Created by agmui on 1/12/26.
//

#include "OpenGLContext.h"

namespace jel {
    OpenGLContext::OpenGLContext(GLFWwindow *windowHandel) : m_WindowHandel(windowHandel) {

    }

    void OpenGLContext::init() {
        glfwMakeContextCurrent(m_WindowHandel);
        if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) JEL_ENGINE_CRITICAL("Failed to initialize Glad!");

        JEL_ENGINE_INFO("OpenGL Info:");
        JEL_ENGINE_INFO("  Vendor: {}", (char*)glGetString(GL_VENDOR));
        JEL_ENGINE_INFO("  Renderer: {}", (char*)glGetString(GL_RENDERER));
        JEL_ENGINE_INFO("  Version: {}", (char*)glGetString(GL_VERSION));
    }

    void OpenGLContext::swapBuffers() {
        glfwSwapBuffers(m_WindowHandel);
    }

} // jel