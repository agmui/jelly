//
// Created by agmui on 1/7/26.
//

#include <Jelly.h>

#include <iostream>

namespace jel {

    class JellyEditor : public Application {

    public:
        JellyEditor() {}

        ~JellyEditor() {}
    };

    Application *CreateApplication() {
        JEL_ENGINE_DEBUG("debug")
        JEL_ENGINE_TRACE("asdf")
        JEL_ENGINE_INFO("asdf")
        JEL_ENGINE_WARN("asdf")
        JEL_ENGINE_ERROR("asdf")
        JEL_ENGINE_CRITICAL("asdf")

        JEL_DEBUG("debug")
        JEL_TRACE("asdf")
        JEL_INFO("asdf")
        JEL_WARN("asdf")
        JEL_ERROR("asdf")
        JEL_CRITICAL("asdf")


        return new JellyEditor();
    }

} // jel
