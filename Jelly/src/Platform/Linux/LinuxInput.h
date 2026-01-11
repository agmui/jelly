//
// Created by agmui on 1/10/26.
//

#ifndef JELLY_LINUXINPUT_H
#define JELLY_LINUXINPUT_H

#include "Input.h"
#include "Event/KeyCodes.h"
#include "Application.h"
#include "jlpch.h"

namespace jel {

    class LinuxInput : public Input {
    protected:
        bool InitImpl() override;

        bool isKeyPressedImpl(Key::KeyCode keycode) override;

        bool isMouseButtonPressedImpl(Mouse::MouseCode button) override;

        float getMouseXImpl() override;

        float getMouseYImpl() override;

        std::pair<float, float> getMousePosImpl() override;

    private:
        GLFWwindow *window = nullptr;
    };

} // jel

#endif //JELLY_LINUXINPUT_H
