//
// Created by agmui on 1/7/26.
//

#include "Log.h"
#include <spdlog/sinks/stdout_color_sinks.h>

namespace jel {

    std::shared_ptr<spdlog::logger> Log::s_EngineLogger;
    std::shared_ptr<spdlog::logger> Log::s_EditorLogger;

    void Log::Init() {
        Log::s_EngineLogger = spdlog::stdout_color_mt("Jelly", spdlog::color_mode::always);
        Log::s_EngineLogger->set_level(spdlog::level::trace);
        s_EngineLogger->set_pattern("%^[%T.%f] [%L] [%20s:%#] <%n> %v%$"); // TODO: set padding on %s

        Log::s_EditorLogger = spdlog::stdout_color_mt("App", spdlog::color_mode::always);
        Log::s_EditorLogger->set_level(spdlog::level::trace);
        s_EditorLogger->set_pattern("%^[%T.%f] [%L] [%20s:%# %!] <%n> %v%$");
    }
} // jel