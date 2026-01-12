//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_SHADER_H
#define JELLY_SHADER_H

#include "jlpch.h"

namespace jel {

    class Shader {
    public:
        Shader(const std::string& vertexSrc, const std::string& fragmentSrc);
        ~Shader();

        void bind() const;
        void unbind() const;
    private:
        uint32_t m_RenderID;
        uint32_t m_VertexShaderID;
        uint32_t m_FragmentShaderID;

    };

} // jel

#endif //JELLY_SHADER_H
