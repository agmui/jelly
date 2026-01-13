//
// Created by agmui on 1/13/26.
//

#ifndef JELLY_IRENDERERAPI_H
#define JELLY_IRENDERERAPI_H

#include "IVertexArray.h"
#include "jlpch.h"

namespace jel {

    class IRendererAPI {
    public:
        enum class API{
            None = 0,
            OpenGL = 1
        };
        virtual void setClearColor(const glm::vec4& color) = 0;
        virtual void clear() = 0;
        virtual void drawIndexed(const std::shared_ptr<IVertexArray>& vertexArray) = 0;

        inline static API GetAPI() { return s_API; }
    private:
        static API s_API;

    };

} // jel

#endif //JELLY_IRENDERERAPI_H
