//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_APPLICATION_H
#define JELLY_APPLICATION_H

#include "IWindow.h"
#include "Event/IEvent.h"
#include "Event/WindowEvent.h"
#include "Layers/ILayer.h"
#include "Layers/LayerStack.h"
#include "Input.h"
#include "ImGui/ImGuiLayer.h"
#include "Renderer/Buffer.h"
#include "Renderer/IVertexArray.h"
#include "Renderer/Shader.h"
#include "Renderer/RenderCommand.h"
#include "Renderer/Renderer.h"

namespace jel {

    class Application {
    public:
        Application(const WindowProps &windowProps = {});

        virtual ~Application() = default;

        void Run();

        // Note: this function is interrupt based
        void onEvent(IEvent &event);

        static inline Application &Get() { return *s_Instance; }

        inline IWindow& getWindow() { return *_Window.get(); }

    protected:
        std::shared_ptr<IWindow> _Window;
        LayerStack m_LayerStack; // consider changing this to shared_ptr

        /**
         * When WindowCloseEvent is received
         *
         * potentially useful for when you want to close the window but have not saved yet
         * and there needs to be a popup asking to save before quiting.
         * return value determines where or not to actually close the window
         * (results gets passed to IWindow::setCloseFlag())
         */
        virtual bool onWindowClose(WindowCloseEvent &e);

    private:
        std::shared_ptr<Shader> m_Shader;
        std::shared_ptr<Shader> m_BlueShader;
        std::shared_ptr<IVertexArray> m_VertexArray;
        std::shared_ptr<IVertexArray> m_SquareVA;

        std::shared_ptr<ImGuiLayer> _ImGuiLayer;
        static Application *s_Instance;// TODO: refactor application being a singleton out
    };

    //To be defined in CLIENT
    Application *CreateApplication();

} // jel

#endif //JELLY_APPLICATION_H
