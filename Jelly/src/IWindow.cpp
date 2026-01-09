//
// Created by agmui on 1/8/26.
//

#include "IWindow.h"
#include "Platform/Linux/GLFWLinux.h"

namespace jel {
    std::shared_ptr<IWindow> IWindow::createWindow(const WindowProps& windowProps) {
#ifdef JEL_PLATFORM_LINUX
        return std::make_shared<GLFWLinux>(windowProps);
#endif
    }
} // jel