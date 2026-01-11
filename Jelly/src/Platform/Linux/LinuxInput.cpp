//
// Created by agmui on 1/10/26.
//

#include "LinuxInput.h"

namespace jel {

    bool LinuxInput::isKeyPressedImpl(Key::KeyCode keycode) {
        JEL_ASSERT(static_cast<GLFWwindow *>(Application::Get().getWindow().getNativeWindow()) == window,
                   "window pointers don't match!");
        auto state = glfwGetKey(window, keycode);
        return (state == GLFW_PRESS || state == GLFW_REPEAT);
    }

    bool LinuxInput::isMouseButtonPressedImpl(Mouse::MouseCode button) {
        JEL_ASSERT(static_cast<GLFWwindow *>(Application::Get().getWindow().getNativeWindow()) == window,
                   "window pointers don't match!");
        auto state = glfwGetMouseButton(window, button);
        return state == GLFW_PRESS;
    }

    float LinuxInput::getMouseXImpl() {
        JEL_ASSERT(static_cast<GLFWwindow *>(Application::Get().getWindow().getNativeWindow()) == window,
                   "window pointers don't match!");
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        return (float) x;
    }

    float LinuxInput::getMouseYImpl() {
        if (window == nullptr)
            window = static_cast<GLFWwindow *>(Application::Get().getWindow().getNativeWindow());
        JEL_ASSERT(static_cast<GLFWwindow *>(Application::Get().getWindow().getNativeWindow()) == window,
                   "window pointers don't match!");
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        return (float) y;
    }

    std::pair<float, float> LinuxInput::getMousePosImpl() {
        JEL_ASSERT(static_cast<GLFWwindow *>(Application::Get().getWindow().getNativeWindow()) == window,
                   "window pointers don't match!");
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        return {x, y};
    }

    bool LinuxInput::InitImpl() {
        window = static_cast<GLFWwindow *>(Application::Get().getWindow().getNativeWindow());
        return true;
    }
} // jel