//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_OPENGLBUFFER_H
#define JELLY_OPENGLBUFFER_H

#include "Renderer/Buffer.h"

namespace jel {

    class OpenGLVertexBuffer : public IVertexBuffer {
    public:
        OpenGLVertexBuffer(float* vertices, uint32_t size);
        ~OpenGLVertexBuffer() override;

        void bind() const override;

        void unbind() const override;

        const BufferLayout &getLayout() override;

        void setLayout(const BufferLayout &layout) override;

    private:
        uint32_t m_RenderID{};
        BufferLayout m_Layout;
#ifdef JELLY_DEBUG
        mutable int bind_count = 0;
#endif
    };

    class OpenGLIndexBuffer : public IIndexBuffer {
    public:
        OpenGLIndexBuffer(uint32_t* vertices, uint32_t count);
        ~OpenGLIndexBuffer() override;

        void bind() const override;

        void unbind() const override;

        [[nodiscard]] inline uint32_t getCount() const override {return m_Count;};

    private:
        uint32_t m_RenderID{};
        uint32_t m_Count;
#ifdef JELLY_DEBUG
        mutable int bind_count = 0;
#endif
    };

} // jel

#endif //JELLY_OPENGLBUFFER_H
