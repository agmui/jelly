//
// Created by agmui on 1/9/26.
//

#ifndef JELLY_ILAYER_H
#define JELLY_ILAYER_H

#include <utility>

#include "Event/IEvent.h"

namespace jel {

    class ILayer {
    public:
        explicit ILayer(std::string name) : m_Name(std::move(name)) {}

        virtual ~ILayer() = default;

        virtual void onAttach() {}

        virtual void onDetach() {}

        /**
         * Is in main event loop and is poll based
         */
        virtual void onUpdate() {}

        /**
         * Note: this is run after onUpdate
         */
        virtual void onImGuiRender() {}

        /**
         * Is interrupted based,
         * return true if the event is to be consumed and false if not
         */
        virtual bool onEvent(IEvent &event) { return false; }

        [[nodiscard]] inline const std::string &getName() const { return m_Name; }

    protected:
        std::string m_Name;
    };

} // jel

#endif //JELLY_ILAYER_H
