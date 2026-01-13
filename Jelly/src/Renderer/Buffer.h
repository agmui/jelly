//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_BUFFER_H
#define JELLY_BUFFER_H

#include <utility>

#include "jlpch.h"

namespace jel {
    enum class ShaderDataType {
        None = 0,
        Float, Float2, Float3, Float4,
        Mat3, Mat4,
        Int, Int2, Int3, Int4,
        Bool
    };

    static uint32_t ShaderDataTypeSize(ShaderDataType type) {
        switch (type) {
            case ShaderDataType::None:
                return 0;
            case ShaderDataType::Float:
                return 4;
            case ShaderDataType::Float2:
                return 4 * 2;
            case ShaderDataType::Float3:
                return 4 * 3;
            case ShaderDataType::Float4:
                return 4 * 4;
            case ShaderDataType::Mat3:
                return 4 * 3 * 3;
            case ShaderDataType::Mat4:
                return 4 * 4 * 4;
            case ShaderDataType::Int:
                return 4;
            case ShaderDataType::Int2:
                return 4 * 2;
            case ShaderDataType::Int3:
                return 4 * 3;
            case ShaderDataType::Int4:
                return 4 * 4;
            case ShaderDataType::Bool:
                return 1;
            default: JEL_ENGINE_ASSERT("ShaderDataType size not implemented yet");
        }
        return 0;
    }

    struct BufferElements {
        std::string name;
        ShaderDataType type;
        uint32_t size;
        uint32_t offset;
        bool normalized;

        BufferElements() : name("empty"), type(ShaderDataType::None), size(0), offset(0), normalized(false) {}

        BufferElements(ShaderDataType type, std::string name, bool normalized = false) : name(std::move(name)),
                                                                                         type(type), size(
                        ShaderDataTypeSize(type)), offset(0), normalized(normalized) {}

        [[nodiscard]] int getComponentsCount() const {
            switch (type) {
                case ShaderDataType::None:
                    return 0;
                case ShaderDataType::Float:
                    return 1;
                case ShaderDataType::Float2:
                    return 2;
                case ShaderDataType::Float3:
                    return 3;
                case ShaderDataType::Float4:
                    return 4;
                case ShaderDataType::Mat3:
                    return 3 * 3;
                case ShaderDataType::Mat4:
                    return 4 * 4;
                case ShaderDataType::Int:
                    return 1;
                case ShaderDataType::Int2:
                    return 2;
                case ShaderDataType::Int3:
                    return 3;
                case ShaderDataType::Int4:
                    return 4;
                case ShaderDataType::Bool:
                    return 1;
                default: JEL_ENGINE_ASSERT("ShaderDataType count not implemented yet");
            }
            return 0;
        }
    };

    class BufferLayout {
    public:
        BufferLayout() : m_Elements() {}

        BufferLayout(const std::initializer_list<BufferElements> &elements) : m_Elements(elements) {
            calculateOffsetAndStride();
        }

        [[nodiscard]] inline const std::vector<BufferElements> &getElements() const { return m_Elements; }

        std::vector<BufferElements>::iterator begin() { return m_Elements.begin(); }

        std::vector<BufferElements>::iterator end() { return m_Elements.end(); }

        [[nodiscard]] std::vector<BufferElements>::const_iterator begin() const { return m_Elements.begin(); }

        [[nodiscard]] std::vector<BufferElements>::const_iterator end() const { return m_Elements.end(); }

        [[nodiscard]] inline uint32_t getStride() const { return m_Stride; }

    private:
        std::vector<BufferElements> m_Elements;
        uint32_t m_Stride = 0;

        void calculateOffsetAndStride() {
            uint32_t offset = 0;
            m_Stride = 0;
            for (auto &element: m_Elements) {
                element.offset = offset;
                offset += element.size;
            }
            m_Stride = offset;

        }
    };

    class IVertexBuffer {
    public:
        virtual ~IVertexBuffer() = default;

        virtual void bind() const = 0;

        virtual void unbind() const = 0;

        virtual const BufferLayout &getLayout() = 0;

        virtual void setLayout(const BufferLayout &layout) = 0;

        static std::shared_ptr<IVertexBuffer> Create(float *vertices, uint32_t size);
    };

    class IIndexBuffer {
    public:
        virtual ~IIndexBuffer() = default;

        virtual void bind() const = 0;

        virtual void unbind() const = 0;

        [[nodiscard]] inline virtual uint32_t getCount() const = 0;

        static std::shared_ptr<IIndexBuffer> Create(uint32_t *vertices, uint32_t size);
    };

} // jel

#endif //JELLY_BUFFER_H
