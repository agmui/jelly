//
// Created by agmui on 1/12/26.
//

#include "Renderer.h"

namespace jel {
    void Renderer::BeginScene() {
    }

    void Renderer::EndScene() {
    }

    void Renderer::Submit(const std::shared_ptr<IVertexArray> &vertexArray) {
        vertexArray->bind();
        RenderCommand::DrawIndexed(vertexArray);
    }
} // jel