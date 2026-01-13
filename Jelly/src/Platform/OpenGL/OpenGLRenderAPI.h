//
// Created by agmui on 1/13/26.
//

#ifndef JELLY_OPENGLRENDERAPI_H
#define JELLY_OPENGLRENDERAPI_H

#include "Renderer/IRendererAPI.h"

namespace jel {

    class OpenGLRenderAPI : public IRendererAPI{
    public:
        void setClearColor(const glm::vec4 &color) override;

        void clear() override;

        void drawIndexed(const std::shared_ptr<IVertexArray> &vertexArray) override;

    };

} // jel

#endif //JELLY_OPENGLRENDERAPI_H
