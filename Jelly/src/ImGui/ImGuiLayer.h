//
// Created by agmui on 1/10/26.
//

#ifndef JELLY_IMGUILAYER_H
#define JELLY_IMGUILAYER_H

#include "Layers/ILayer.h"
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
        float m_Time = 0;

    };

} // jel

#endif //JELLY_IMGUILAYER_H
