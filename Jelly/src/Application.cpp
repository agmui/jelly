//
// Created by agmui on 1/7/26.
//

#include "Application.h"

namespace jel {


    Application *Application::s_Instance = nullptr;

    Application::Application(const WindowProps &windowProps) {
        if (s_Instance) JEL_ENGINE_CRITICAL("Application already exists!");
        s_Instance = this;
        _Window = IWindow::createWindow(windowProps);
        _Window->setEventCallback([this](auto &&PH1) { onEvent(std::forward<decltype(PH1)>(PH1)); });
        _ImGuiLayer = std::make_shared<ImGuiLayer>();
        m_LayerStack.pushLayer(_ImGuiLayer);

        m_VertexArray = IVertexArray::Create();

        float vertices[(3 + 4) * 3] = {
                -0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.2f, 1.0f,
                0.5f, -0.5f, 0.0f, 0.2f, 0.8f, 0.2f, 1.0f,
                0.0f, 0.5f, 0.0f, 0.2f, 0.2f, 0.8f, 1.0f,
        };

        auto vertexBuffer = IVertexBuffer::Create(vertices, sizeof(vertices));

        BufferLayout layout = {
                {ShaderDataType::Float3, "a_Position"},
                {ShaderDataType::Float4, "a_Color"},
        };
        vertexBuffer->setLayout(layout);// TODO: maybe should be part of IVertexBuffer constructor?
        m_VertexArray->addVertexBuffer(vertexBuffer);

        uint32_t indices[3] = {
                0, 1, 2
        };

        auto indexBuffer = IIndexBuffer::Create(indices, sizeof(indices) / sizeof(uint32_t));
        m_VertexArray->setIndexBuffer(indexBuffer);

        float squareVertices[3 * 4] = {
                -0.75f, -0.75f, 0.0f,
                0.75f, -0.75f, 0.0f,
                0.75f, 0.75f, 0.0f,
                -0.75f, 0.75f, 0.0f,
        };

        m_SquareVA = IVertexArray::Create();
        std::shared_ptr<IVertexBuffer> squareVB = IVertexBuffer::Create(squareVertices, sizeof (squareVertices));

        squareVB->setLayout({
                {ShaderDataType::Float3, "a_Position"},
        });
        m_SquareVA->addVertexBuffer(squareVB);


        uint32_t squareIndices[6] = {
                0, 1, 2, 2, 3, 0
        };
        auto squareIB = IIndexBuffer::Create(squareIndices, sizeof(squareIndices) / sizeof(uint32_t));
        m_SquareVA->setIndexBuffer(squareIB);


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
        std::string blueVertexShader = R"(
#version 330 core

layout (location = 0) in vec3 a_Position;

out vec3 v_Position;

void main() {
    v_Position = a_Position;
    gl_Position = vec4(a_Position, 1.0);
}
        )";
        std::string blueFragmentShader = R"(
#version 330 core

layout (location = 0) out vec4 color;

in vec3 v_Position;
in vec4 v_Color;

void main() {
    color = vec4(v_Position * 0.5 + 0.5, 1.0);
    color = vec4(0.2, 0.3, 0.8, 1.0);
}
        )";
        m_BlueShader = std::make_unique<Shader>(blueVertexShader, blueFragmentShader);
    }


    void Application::Run() {
        Input::Init();

        // main loop
        while (!_Window->shouldClose()) {
            glClearColor(0.3f, 0.3f, 0.3f, 1);
            glClear(GL_COLOR_BUFFER_BIT);

            m_BlueShader->bind();
            m_SquareVA->bind();
            glDrawElements(GL_TRIANGLES, m_SquareVA->getIndexBuffers()->getCount(), GL_UNSIGNED_INT, nullptr);

            m_Shader->bind();
            m_VertexArray->bind();
            glDrawElements(GL_TRIANGLES, m_VertexArray->getIndexBuffers()->getCount(), GL_UNSIGNED_INT, nullptr);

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