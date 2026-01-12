//
// Created by agmui on 1/7/26.
//

#include "Application.h"

namespace jel {

    Application* Application::s_Instance = nullptr;

    Application::Application(const WindowProps &windowProps) {
        if(s_Instance) JEL_ENGINE_CRITICAL("Application already exists!");
        s_Instance = this;
        _Window = IWindow::createWindow(windowProps);
        _Window->setEventCallback([this](auto &&PH1) { onEvent(std::forward<decltype(PH1)>(PH1)); });
        _ImGuiLayer = std::make_shared<ImGuiLayer>();
        m_LayerStack.pushLayer(_ImGuiLayer);
    }


    void Application::Run() {
        Input::Init();

        // main loop
        while (!_Window->shouldClose()) {
            glClearColor(1, 0, 1, 1);
            glClear(GL_COLOR_BUFFER_BIT);

            for (const auto &layer: m_LayerStack)
                layer->onUpdate();

            _ImGuiLayer->begin();
            for (const auto &layer: m_LayerStack)
                layer->onImGuiRender();
            _ImGuiLayer->end();

            JEL_ENGINE_TRACE("{}", Input::getMouseX());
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