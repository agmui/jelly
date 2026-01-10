//
// Created by agmui on 1/9/26.
//

#ifndef JELLY_LAYERSTACK_H
#define JELLY_LAYERSTACK_H

#include "ILayer.h"
#include "jlpch.h"

namespace jel {

    class LayerStack {
    public:
        LayerStack() = default;
        ~LayerStack();

        void pushLayer(const std::shared_ptr<ILayer>& layer);

        /**
         * remove specified layer and calling onDetach()
         * if there are any layers above it also call onDetach() before calling onDetach() for specified layer
         */
        void popLayer(const std::shared_ptr<ILayer>& layer);

        std::vector<std::shared_ptr<ILayer>>::iterator begin() { return m_Layers.begin(); }
        std::vector<std::shared_ptr<ILayer>>::iterator end() { return m_Layers.end(); }
    private:
        std::vector<std::shared_ptr<ILayer>> m_Layers;
    };

} // jel

#endif //JELLY_LAYERSTACK_H
