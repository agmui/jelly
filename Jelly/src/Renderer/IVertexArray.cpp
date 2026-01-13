//
// Created by agmui on 1/12/26.
//

#include "IVertexArray.h"

#ifdef JEL_RENDERER_OPENGL
    #include "Platform/OpenGL/OpenGLVertexArray.h"
#endif

namespace jel {

    std::shared_ptr<IVertexArray> IVertexArray::Create(){
        switch (Renderer::getAPI()) {
            case RendererAPI::None:
            default:
                JEL_ENGINE_ERROR("RenderAPI VertexArray is not currently supported!");
                JEL_ENGINE_ASSERT(false, "VertexArray error");
                return nullptr;
#ifdef JEL_RENDERER_OPENGL
            case RendererAPI::OpenGL:
                return std::make_shared<OpenGLVertexArray>();
#endif
        }

    }
} // jel