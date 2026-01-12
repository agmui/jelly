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
    }

    void OpenGLContext::swapBuffers() {
        glfwSwapBuffers(m_WindowHandel);
    }

} // jel