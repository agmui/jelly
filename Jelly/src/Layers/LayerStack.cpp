//
// Created by agmui on 1/9/26.
//

#include "LayerStack.h"

namespace jel {
    LayerStack::~LayerStack() {
        for (const auto &layer: m_Layers) {
            layer->onDetach();
        }
    }

    void LayerStack::pushLayer(const std::shared_ptr<ILayer> &layer) {
#ifdef JELLY_DEBUG
        auto before = layer.use_count();
#endif
        m_Layers.emplace_back(layer); // TODO: check if emplace_back works here
        JEL_ENGINE_ASSERT(before != layer.use_count(), "emplace_back did not work")
        layer->onAttach();
    }

    void LayerStack::popLayer(const std::shared_ptr<ILayer> &layer) {
        auto vecStart = std::remove(m_Layers.begin(), m_Layers.end(), layer);
        for (auto it = m_Layers.end(); it != vecStart; it--)
            (*it)->onDetach();
        m_Layers.erase(vecStart, m_Layers.end());
        layer->onDetach();
    }


} // jel