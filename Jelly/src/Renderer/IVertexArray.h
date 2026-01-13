//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_IVERTEXARRAY_H
#define JELLY_IVERTEXARRAY_H

#include "Buffer.h"
#include "jlpch.h"

namespace jel {

    class IVertexArray {
    public:
        virtual ~IVertexArray() = default;

        virtual inline void bind() const = 0;

        virtual void unbind() const = 0;

        virtual void addVertexBuffer(const std::shared_ptr<IVertexBuffer>& vertexBuffer) = 0;
        virtual void setIndexBuffer(const std::shared_ptr<IIndexBuffer>& indexBuffer) = 0;

        [[nodiscard]] virtual const std::vector<std::shared_ptr<IVertexBuffer>>& getVertexBuffers() const = 0;
        [[nodiscard]] virtual const std::shared_ptr<IIndexBuffer>& getIndexBuffers() const = 0;

        static std::shared_ptr<IVertexArray> Create();
    };

} // jel

#endif //JELLY_IVERTEXARRAY_H
