//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_JELLYENTRYPOINT_H
#define JELLY_JELLYENTRYPOINT_H

#include "Application.h"
#include "Log.h"

extern jel::Application *jel::CreateApplication();

int main(int argc, char **argv) {
    jel::Log::Init();

    auto app = jel::CreateApplication();
    app->Run();
    delete app;
}

#endif //JELLY_JELLYENTRYPOINT_H
