//
// Created by agmui on 1/10/26.
//

#ifndef JELLY_IMGUILAYER_H
#define JELLY_IMGUILAYER_H

#include "Layers/ILayer.h"
#include "Event/MouseEvent.h"
#include "Event/KeyEvent.h"
#include "Event/WindowEvent.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "jlpch.h"

namespace jel {

    class ImGuiLayer : public ILayer {
    public:
        ImGuiLayer();

        ~ImGuiLayer() override;

        void onAttach() override;

        void onDetach() override;

        void onImGuiRender() override;

        void begin() const;

        void end() const;

    private:
#ifdef JELLY_DEBUG
        bool attached = false;
#endif
    };

} // jel

#endif //JELLY_IMGUILAYER_H
