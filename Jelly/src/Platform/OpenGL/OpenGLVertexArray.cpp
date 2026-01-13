//
// Created by agmui on 1/12/26.
//

#include "OpenGLVertexArray.h"

namespace jel {

    static GLenum ShaderDataTypeToOpenGLBaseType(ShaderDataType type) {
        switch (type) {
            case ShaderDataType::None:
                return GL_NONE;
            case ShaderDataType::Float:
            case ShaderDataType::Float2:
            case ShaderDataType::Float3:
            case ShaderDataType::Float4:
            case ShaderDataType::Mat3:
            case ShaderDataType::Mat4:
                return GL_FLOAT;
            case ShaderDataType::Int:
            case ShaderDataType::Int2:
            case ShaderDataType::Int3:
            case ShaderDataType::Int4:
                return GL_INT;
            case ShaderDataType::Bool:
                return GL_BOOL;
            default: JEL_ENGINE_ASSERT("ShaderDataType to OpenGL type conversion not implemented yet");
        }
        return 0;
    }

    OpenGLVertexArray::OpenGLVertexArray() {
        glCreateVertexArrays(1, &m_RenderID);
    }

    OpenGLVertexArray::~OpenGLVertexArray() {
        glDeleteVertexArrays(1, &m_RenderID);
    }

    inline void OpenGLVertexArray::bind() const {
        glBindVertexArray(m_RenderID);
    }

    void OpenGLVertexArray::unbind() const {
        glBindVertexArray(0);
    }

    void OpenGLVertexArray::addVertexBuffer(const std::shared_ptr<IVertexBuffer> &vertexBuffer) {
        //TODO: refactor to not need this assert
        JEL_ENGINE_ASSERT(!vertexBuffer->getLayout().getElements().empty(),
            "vertexBuffer has no layout, did you setLayout() before adding to VertexArray?");

        glBindVertexArray(m_RenderID);
        vertexBuffer->bind();

        uint32_t index = 0;
        for (const auto &element : vertexBuffer->getLayout()) {
            glEnableVertexAttribArray(index);
            glVertexAttribPointer(index,
                                  element.getComponentsCount(),
                                  ShaderDataTypeToOpenGLBaseType(element.type),
                                  element.normalized ? GL_TRUE : GL_FALSE,
                                  static_cast<GLsizei>(vertexBuffer->getLayout().getStride()),
                                  (const void *) (uintptr_t) element.offset);
            index++;
        }
        m_VertexBuffers.emplace_back(vertexBuffer);
    }

    void OpenGLVertexArray::setIndexBuffer(const std::shared_ptr<IIndexBuffer> &indexBuffer) {
        glBindVertexArray(m_RenderID);
        indexBuffer->bind();

        m_IndexBuffers = indexBuffer;
    }

    const std::vector<std::shared_ptr<IVertexBuffer>> &OpenGLVertexArray::getVertexBuffers() const {
        return m_VertexBuffers;
    }

    const std::shared_ptr<IIndexBuffer> &OpenGLVertexArray::getIndexBuffers() const {
        return m_IndexBuffers;
    }


} // jel