//
// Created by agmui on 1/7/26.
//

#include "Application.h"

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

    Application *Application::s_Instance = nullptr;

    Application::Application(const WindowProps &windowProps) {
        if (s_Instance) JEL_ENGINE_CRITICAL("Application already exists!");
        s_Instance = this;
        _Window = IWindow::createWindow(windowProps);
        _Window->setEventCallback([this](auto &&PH1) { onEvent(std::forward<decltype(PH1)>(PH1)); });
        _ImGuiLayer = std::make_shared<ImGuiLayer>();
        m_LayerStack.pushLayer(_ImGuiLayer);

        glGenVertexArrays(1, &m_VertexArray);
        glBindVertexArray(m_VertexArray);

        float vertices[(3 + 4) * 3] = {
                -0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.2f, 1.0f,
                0.5f, -0.5f, 0.0f, 0.2f, 0.8f, 0.2f, 1.0f,
                0.0f, 0.5f, 0.0f, 0.2f, 0.2f, 0.8f, 1.0f,
        };

        m_VertexBuffer = IVertexBuffer::Create(vertices, sizeof(vertices));

        {
            BufferLayout layout = {
                    {ShaderDataType::Float3, "a_Position"},
                    {ShaderDataType::Float4, "a_Color"},
            };

            m_VertexBuffer->setLayout(layout);
        }

        uint32_t index = 0;
        for (const auto &element : m_VertexBuffer->getLayout()) {
            glEnableVertexAttribArray(index);
            glVertexAttribPointer(index,
                                  element.getComponentsCount(),
                                  ShaderDataTypeToOpenGLBaseType(element.type),
                                  element.normalized ? GL_TRUE : GL_FALSE,
                                  m_VertexBuffer->getLayout().getStride(),
                                  (const void *) (uintptr_t) element.offset);
            index++;
        }

        uint32_t indices[3] = {
                0, 1, 2
        };

        m_IndexBuffer = IIndexBuffer::Create(indices, sizeof(indices) / sizeof(uint32_t));


        std::string vertexShader = R"(
#version 330 core

layout (location = 0) in vec3 a_Position;
layout (location = 1) in vec4 a_Color;

out vec3 v_Position;
out vec4 v_Color;

void main() {
    v_Position = a_Position;
    v_Color = a_Color;
    gl_Position = vec4(a_Position, 1.0);
}
        )";
        std::string fragmentShader = R"(
#version 330 core

layout (location = 0) out vec4 color;

in vec3 v_Position;
in vec4 v_Color;

void main() {
    color = v_Color;
}
        )";
        m_Shader = std::make_unique<Shader>(vertexShader, fragmentShader);
    }


    void Application::Run() {
        Input::Init();

        // main loop
        while (!_Window->shouldClose()) {
            glClearColor(0.3f, 0.3f, 0.3f, 1);
            glClear(GL_COLOR_BUFFER_BIT);

            m_Shader->bind();
            glBindVertexArray(m_VertexArray);
            glDrawElements(GL_TRIANGLES, m_IndexBuffer->getCount(), GL_UNSIGNED_INT, nullptr);

            for (const auto &layer: m_LayerStack)
                layer->onUpdate();

            _ImGuiLayer->begin();
            for (const auto &layer: m_LayerStack)
                layer->onImGuiRender();
            _ImGuiLayer->end();

            _Window->onUpdate();
        }

    }

    void Application::onEvent(IEvent &event) {
        if (event.getEventType() == EventType::WINDOW_CLOSE) {
            JEL_ENGINE_INFO("\"{}\" received {} ", _Window->getTitle(), event);
            bool close;
#ifdef JELLY_DEBUG
            close = onWindowClose(dynamic_cast<WindowCloseEvent &>(event));
#else
            close = onWindowClose(static_cast<WindowCloseEvent &>(e));
#endif
            _Window->setCloseFlag(close);
        }

        for (const auto &layer: m_LayerStack) {
            event.consumed |= layer->onEvent(event);
            if (event.consumed)
                break;
        }
    }

    bool Application::onWindowClose(WindowCloseEvent &e) {
        return true;
    }

} // jel