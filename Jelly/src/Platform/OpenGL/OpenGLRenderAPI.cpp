//
// Created by agmui on 1/13/26.
//

#include "OpenGLRenderAPI.h"

namespace jel {
    void OpenGLRenderAPI::setClearColor(const glm::vec4 &color) {
        glClearColor(color.r, color.g, color.b, color.a);
    }

    void OpenGLRenderAPI::clear() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void OpenGLRenderAPI::drawIndexed(const std::shared_ptr<IVertexArray> &vertexArray) {
        glDrawElements(GL_TRIANGLES, static_cast<int>(vertexArray->getIndexBuffers()->getCount()), GL_UNSIGNED_INT, nullptr);
    }
} // jel