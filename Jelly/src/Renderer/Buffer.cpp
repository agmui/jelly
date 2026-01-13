//
// Created by agmui on 1/12/26.
//

#include "Buffer.h"
#include "IRendererAPI.h"
#include "Renderer.h"
#ifdef JEL_RENDERER_OPENGL
    #include "Platform/OpenGL/OpenGLBuffer.h"
#endif

namespace jel {
    std::shared_ptr<IVertexBuffer> IVertexBuffer::Create(float *vertices, uint32_t size) {

        switch (Renderer::GetAPI()) {
            case IRendererAPI::API::None:
            default:
                JEL_ENGINE_ERROR("RenderAPI is not currently supported!");
                JEL_ENGINE_ASSERT(false, "VertexBuffer error");
                return nullptr;
#ifdef JEL_RENDERER_OPENGL
            case IRendererAPI::API::OpenGL:
                return std::make_shared<OpenGLVertexBuffer>(vertices, size);
#endif
        }
    }

    std::shared_ptr<IIndexBuffer> IIndexBuffer::Create(uint32_t *vertices, uint32_t size) {
        switch (Renderer::GetAPI()) {
            case IRendererAPI::API::None:
            default:
                JEL_ENGINE_ERROR("RenderAPI is not currently supported!");
                JEL_ENGINE_ASSERT(false, "IndexBuffer error");
                return nullptr;
#ifdef JEL_RENDERER_OPENGL
                case IRendererAPI::API::OpenGL:
                return std::make_shared<OpenGLIndexBuffer>(vertices, size);
#endif
        }
    }
} // jel