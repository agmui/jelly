//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_APPLICATION_H
#define JELLY_APPLICATION_H

#include "jlpch.h"
#include "IWindow.h"


namespace jel {

    class Application {
    public:
        Application(const WindowProps& windowProps = {});

        ~Application() {}

        void Run();
    protected:
        std::shared_ptr<IWindow> _Window;

    };

    //To be defined in CLIENT
    Application *CreateApplication();

} // jel

#endif //JELLY_APPLICATION_H
