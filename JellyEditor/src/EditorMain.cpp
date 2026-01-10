//
// Created by agmui on 1/7/26.
//

#include <Jelly.h>

using namespace jel;

namespace jed {
    class TestLayer : public ILayer {
    public:
        TestLayer() : ILayer("Example") {}

        void onUpdate() override {
        }

        bool onEvent(IEvent &event) override {
            JEL_TRACE(event);
            return true;
        }
    };

    class JellyEditor : public Application {

    public:
        JellyEditor() : Application({"Jelly Editor!"}) {
            pushLayer(std::make_shared<TestLayer>());
            pushLayer(std::make_shared<ImGuiLayer>());
        }

        ~JellyEditor() override {}
    };

} // jed

Application *jel::CreateApplication() {
    return new jed::JellyEditor();
}
