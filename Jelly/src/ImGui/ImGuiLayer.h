//
// Created by agmui on 1/10/26.
//

#ifndef JELLY_IMGUILAYER_H
#define JELLY_IMGUILAYER_H

#include "Layers/ILayer.h"
#include "Event/MouseEvent.h"
#include "Event/KeyEvent.h"
#include "Event/WindowEvent.h"
#include "jlpch.h"

namespace jel {

    class ImGuiLayer : public ILayer {
    public:
        ImGuiLayer();

        ~ImGuiLayer() override;

        void onAttach() override;

        void onDetach() override;

        void onUpdate() override;

        bool onEvent(IEvent &event) override;

    private:
        bool onMouseButtonPressedEvent(MouseButtonPressEvent &e);

        bool onMouseButtonReleasedEvent(MouseButtonReleaseEvent &e);

        bool onMouseMoveEvent(MouseMoveEvent &e);

        bool onMouseScrollEvent(MouseScrollEvent &e);

        bool onKeyPressedEvent(KeyPressEvent &e);

        bool onKeyReleasedEvent(KeyReleaseEvent &e);

        bool onKeyTypedEvent(KeyTypedEvent& e);

        bool onWindowResizeEvent(WindowResizeEvent &e);


        float m_Time = 0;

    };

} // jel

#endif //JELLY_IMGUILAYER_H
