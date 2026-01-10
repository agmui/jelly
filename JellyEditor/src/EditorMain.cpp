//
// Created by agmui on 1/7/26.
//

#include <Jelly.h>
#include <iostream>

namespace jel {

    class JellyEditor : public Application {

    public:
        JellyEditor() : Application({"Jelly Editor!"}) {}

        ~JellyEditor() {}
    };

    Application *CreateApplication() {
        return new JellyEditor();
    }

} // jel
