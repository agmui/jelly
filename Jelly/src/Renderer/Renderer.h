//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_RENDERER_H
#define JELLY_RENDERER_H

#include "IVertexArray.h"
#include "IRendererAPI.h"
#include "RenderCommand.h"
#include "jlpch.h"

namespace jel {

    class Renderer {
    public:
        static void BeginScene();

        static void EndScene();

        static void Submit(const std::shared_ptr<IVertexArray> &vertexArray);

        inline static IRendererAPI::API GetAPI() { return IRendererAPI::GetAPI(); }
    };

} // jel

#endif //JELLY_RENDERER_H
