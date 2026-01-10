//
// Created by agmui on 1/7/26.
//

#include "Application.h"

namespace jel {
    Application::Application(const WindowProps &windowProps) {
        _Window = IWindow::createWindow(windowProps);
        _Window->setEventCallback([this](auto &&PH1) { onEvent(std::forward<decltype(PH1)>(PH1)); });
    }


    void Application::Run() {
        // main loop
        while (!_Window->shouldClose()) {
            glClearColor(1, 0, 1, 1);
            glClear(GL_COLOR_BUFFER_BIT);
            _Window->onUpdate();
        }

    }

    void Application::onEvent(IEvent &e) {
        if (e.getEventType() == EventType::WINDOW_CLOSE) {
            JEL_ENGINE_INFO("\"{}\" received {} ", _Window->getTitle(), e);
            bool close;
#ifdef JELLY_DEBUG
            close = onWindowClose(dynamic_cast<WindowCloseEvent &>(e));
#elif JELLY_RELEASE
            close = onWindowClose(static_cast<WindowCloseEvent &>(e));
#endif
            _Window->setCloseFlag(close);
        }
    }

    bool Application::onWindowClose(WindowCloseEvent &e) {
        return true;
    }

} // jel