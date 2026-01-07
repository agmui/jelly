//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_APPLICATION_H
#define JELLY_APPLICATION_H

#include <stdio.h>

namespace jel {

    class Application {
    public:
        Application() {}

        ~Application() {}

        void Run() {
            printf("hello Jelly\n");
        }

    };

    //To be defined in CLIENT
    Application *CreateApplication();

} // jel

#endif //JELLY_APPLICATION_H
