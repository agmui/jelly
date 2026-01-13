//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_RENDERER_H
#define JELLY_RENDERER_H

#include "jlpch.h"

namespace jel {

    enum class RendererAPI{
        None = 0,
        OpenGL = 1
    };

    class Renderer {
    public:
        inline static RendererAPI getAPI() {
            return s_RenderAPI;
        }
    private:
        static RendererAPI s_RenderAPI;

    };

} // jel

#endif //JELLY_RENDERER_H
