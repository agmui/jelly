//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_OPENGLCONTEXT_H
#define JELLY_OPENGLCONTEXT_H

#include "Renderer/IGraphicsContext.h"
#include "jlpch.h"

namespace jel {

    class OpenGLContext : public IGraphicsContext {
    public:
        explicit OpenGLContext(GLFWwindow* windowHandel);

        void init() override;

        void swapBuffers() override;

    private:
        GLFWwindow *m_WindowHandel;

    };

} // jel

#endif //JELLY_OPENGLCONTEXT_H
