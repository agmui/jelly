//
// Created by agmui on 1/10/26.
//

#ifndef JELLY_INPUT_H
#define JELLY_INPUT_H

#include "Event/KeyCodes.h"
#include "Event/MouseCodes.h"
#include "jlpch.h"

namespace jel {

    class Input {
    public:
        static bool Init() { //TODO: refactor whole system
            JEL_ENGINE_ASSERT(s_Instance != nullptr);
            return s_Instance->InitImpl();
        }

        inline static bool isKeyPressed(Key::KeyCode keycode) { return s_Instance->isKeyPressedImpl(keycode); }

        inline static bool isMouseButtonPressed(Mouse::MouseCode button) {
            return s_Instance->isMouseButtonPressedImpl(button);
        }

        inline static float getMouseX() { return s_Instance->getMouseXImpl(); }

        inline static float getMouseY() { return s_Instance->getMouseYImpl(); }

        //TODO: replace pair with own type
        inline static std::pair<float, float> getMousePos() { return s_Instance->getMousePos(); }

    protected:
        virtual bool InitImpl() = 0;

        virtual bool isKeyPressedImpl(Key::KeyCode keycode) = 0;

        virtual bool isMouseButtonPressedImpl(Mouse::MouseCode button) = 0;

        virtual float getMouseXImpl() = 0;

        virtual float getMouseYImpl() = 0;

        virtual std::pair<float, float> getMousePosImpl() = 0;

    private:
        static Input *s_Instance;


    };

} // jel

#endif //JELLY_INPUT_H
