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

        glGenVertexArrays(1, &m_VertexArray);
        glBindVertexArray(m_VertexArray);

        glGenBuffers(1, &m_VertexBuffer);
        glBindBuffer(GL_ARRAY_BUFFER, m_VertexBuffer);

        float vertices[3 * 3] = {
                -0.5f, -0.5f, 0.0f,
                0.5f, -0.5f, 0.0f,
                0.0f, 0.5f, 0.0f
        };

        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, nullptr);

        glGenBuffers(1, &m_IndexBuffer);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IndexBuffer);

        unsigned int indices[3] = {
                0, 1, 2
        };
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        std::string vertexShader = R"(
#version 330 core

layout (location = 0) in vec3 a_Position;

out vec3 v_Position;


void main() {
    v_Position = a_Position;
    gl_Position = vec4(a_Position, 1.0);
}
        )";
        std::string fragmentShader = R"(
#version 330 core

layout (location = 0) out vec4 color;

in vec3 v_Position;

void main() {
    color = vec4(v_Position * 0.5 + 0.5, 1.0);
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
            glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, nullptr);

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