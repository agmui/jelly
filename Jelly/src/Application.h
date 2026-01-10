//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_APPLICATION_H
#define JELLY_APPLICATION_H

#include "IWindow.h"
#include "Event/IEvent.h"
#include "Event/WindowEvent.h"
#include "jlpch.h"


namespace jel {

    class Application {
    public:
        Application(const WindowProps& windowProps = {});

        virtual ~Application() = default;

        void Run();

        // Note: this function is interrupt based
        void onEvent(IEvent& e);

    protected:
        std::shared_ptr<IWindow> _Window;

        /**
         * When WindowCloseEvent is received
         *
         * potentially useful for when you want to close the window but have not saved yet
         * and there needs to be a popup asking to save before quiting.
         * return value determines where or not to actually close the window
         * (results gets passed to IWindow::setCloseFlag())
         */
        virtual bool onWindowClose(WindowCloseEvent& e);
    };

    //To be defined in CLIENT
    Application *CreateApplication();

} // jel

#endif //JELLY_APPLICATION_H
