//
// Created by agmui on 1/13/26.
//

#ifndef JELLY_RENDERCOMMAND_H
#define JELLY_RENDERCOMMAND_H

#include "IRendererAPI.h"

namespace jel {

    class RenderCommand {

    public:
        inline static void SetClearColor(const glm::vec4 &color) {
            s_RenderAPI->setClearColor(color);
        }

        inline static void Clear() {
            s_RenderAPI->clear();
        }

        inline static void DrawIndexed(const std::shared_ptr<IVertexArray> &vertexArray) {
            s_RenderAPI->drawIndexed(vertexArray);
        }

    private:
        static IRendererAPI *s_RenderAPI;
    };

} // jel

#endif //JELLY_RENDERCOMMAND_H
