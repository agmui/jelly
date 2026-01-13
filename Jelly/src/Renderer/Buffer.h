//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_BUFFER_H
#define JELLY_BUFFER_H

#include "Renderer.h"
#include "jlpch.h"

namespace jel {

    class IVertexBuffer {
    public:
        virtual ~IVertexBuffer() = default;

        virtual void bind() const = 0;

        virtual void unbind()  const = 0;

        static std::shared_ptr<IVertexBuffer> Create(float* vertices, uint32_t size);
    };

    class IIndexBuffer{
    public:
        virtual ~IIndexBuffer() = default;

        virtual void bind() const = 0;

        virtual void unbind() const = 0;

        [[nodiscard]] inline virtual uint32_t getCount() const = 0;

        static std::shared_ptr<IIndexBuffer> Create(uint32_t* vertices, uint32_t size);
    };

} // jel

#endif //JELLY_BUFFER_H
