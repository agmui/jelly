//
// Created by agmui on 1/10/26.
//

#include "ImGuiLayer.h"

namespace jel {
    ImGuiLayer::ImGuiLayer() : ILayer("ImGuiLayer") {

    }

    ImGuiLayer::~ImGuiLayer() {

    }

    void ImGuiLayer::onAttach() {
        ILayer::onAttach();
    }

    void ImGuiLayer::onDetach() {
        ILayer::onDetach();
    }

    void ImGuiLayer::onUpdate() {
        ILayer::onUpdate();
    }

    bool ImGuiLayer::onEvent(IEvent &event) {
        return ILayer::onEvent(event);
    }


} // jel