//
// Created by agmui on 1/12/26.
//

#include "OpenGLBuffer.h"

namespace jel {
    // ******* VertexBuffer ********************************************************

    OpenGLVertexBuffer::OpenGLVertexBuffer(float *vertices, uint32_t size) {
        glCreateBuffers(1, &m_RenderID);
        glBindBuffer(GL_ARRAY_BUFFER, m_RenderID);
        glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
    }

    OpenGLVertexBuffer::~OpenGLVertexBuffer() {
        glDeleteBuffers(GL_ARRAY_BUFFER, &m_RenderID);
    }

    void OpenGLVertexBuffer::bind() const {
        glBindBuffer(GL_ARRAY_BUFFER, m_RenderID);
    }

    void OpenGLVertexBuffer::unbind() const {
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }


    const BufferLayout &OpenGLVertexBuffer::getLayout() {
        return m_Layout;
    }

    void OpenGLVertexBuffer::setLayout(const BufferLayout &layout) {
        m_Layout = layout;
    }

    // ******* IndexBuffer ********************************************************

    OpenGLIndexBuffer::OpenGLIndexBuffer(uint32_t *vertices, uint32_t count) : m_Count(count) {
        glCreateBuffers(1, &m_RenderID);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RenderID);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(count * sizeof(uint32_t)), vertices,
                     GL_STATIC_DRAW);
    }

    OpenGLIndexBuffer::~OpenGLIndexBuffer() {
        glDeleteBuffers(GL_ELEMENT_ARRAY_BUFFER, &m_RenderID);
    }

    void OpenGLIndexBuffer::bind() const {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RenderID);
    }

    void OpenGLIndexBuffer::unbind() const {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }


} // jel