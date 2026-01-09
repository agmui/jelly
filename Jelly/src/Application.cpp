//
// Created by agmui on 1/7/26.
//

#include "Application.h"

namespace jel {
    Application::Application(const WindowProps &windowProps) {
        _Window = IWindow::createWindow(windowProps);
    }

    void Application::Run() {
        // main loop
        while(!_Window->shouldClose()){
            glClearColor(1, 0, 1, 1);
            glClear(GL_COLOR_BUFFER_BIT);
            _Window->onUpdate();
        }

    }
} // jel