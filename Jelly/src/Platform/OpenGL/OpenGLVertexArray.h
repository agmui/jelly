//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_OPENGLVERTEXARRAY_H
#define JELLY_OPENGLVERTEXARRAY_H

#include "Renderer/IVertexArray.h"
#include "jlpch.h"

namespace jel {

    class OpenGLVertexArray : public IVertexArray {
    public:
        OpenGLVertexArray();

        ~OpenGLVertexArray() override;

        inline void bind() const override;

        void unbind() const override;

        void addVertexBuffer(const std::shared_ptr<IVertexBuffer> &vertexBuffer) override;

        void setIndexBuffer(const std::shared_ptr<IIndexBuffer> &indexBuffer) override;

        [[nodiscard]] const std::vector<std::shared_ptr<IVertexBuffer>> &getVertexBuffers() const override;

        [[nodiscard]] const std::shared_ptr<IIndexBuffer> &getIndexBuffers() const override;

    private:
        uint32_t m_RenderID{};

        std::vector<std::shared_ptr<IVertexBuffer>> m_VertexBuffers;
        std::shared_ptr<IIndexBuffer> m_IndexBuffers;
    };

} // jel

#endif //JELLY_OPENGLVERTEXARRAY_H
