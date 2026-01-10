//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_LOG_H
#define JELLY_LOG_H

#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_TRACE // allows for file and line no printing

#include <spdlog/spdlog.h>
#include <spdlog/fmt/ostr.h> // must be included to fix IEvent logging issue

namespace jel {

    class Log {
    public:
        static void Init();

        inline static std::shared_ptr<spdlog::logger> &GetEngineLogger() { return s_EngineLogger; }

        inline static std::shared_ptr<spdlog::logger> &GetEditorLogger() { return s_EditorLogger; }

    private:
        static std::shared_ptr<spdlog::logger> s_EngineLogger;
        static std::shared_ptr<spdlog::logger> s_EditorLogger;

    };

#define JEL_ENGINE_DEBUG(...)    SPDLOG_LOGGER_DEBUG(::jel::Log::GetEngineLogger(), __VA_ARGS__)
#define JEL_ENGINE_TRACE(...)    SPDLOG_LOGGER_TRACE(::jel::Log::GetEngineLogger(), __VA_ARGS__)
#define JEL_ENGINE_INFO(...)     SPDLOG_LOGGER_INFO(::jel::Log::GetEngineLogger(), __VA_ARGS__)
#define JEL_ENGINE_WARN(...)     SPDLOG_LOGGER_WARN(::jel::Log::GetEngineLogger(), __VA_ARGS__)
#define JEL_ENGINE_ERROR(...)    SPDLOG_LOGGER_ERROR(::jel::Log::GetEngineLogger(), __VA_ARGS__)
#define JEL_ENGINE_CRITICAL(...) SPDLOG_LOGGER_CRITICAL(::jel::Log::GetEngineLogger(), __VA_ARGS__)

#define JEL_DEBUG(...)    SPDLOG_LOGGER_DEBUG(::jel::Log::GetEditorLogger(), __VA_ARGS__)
#define JEL_TRACE(...)    SPDLOG_LOGGER_TRACE(::jel::Log::GetEditorLogger(), __VA_ARGS__)
#define JEL_INFO(...)     SPDLOG_LOGGER_INFO(::jel::Log::GetEditorLogger(), __VA_ARGS__)
#define JEL_WARN(...)     SPDLOG_LOGGER_WARN(::jel::Log::GetEditorLogger(), __VA_ARGS__)
#define JEL_ERROR(...)    SPDLOG_LOGGER_ERROR(::jel::Log::GetEditorLogger(), __VA_ARGS__)
#define JEL_CRITICAL(...) SPDLOG_LOGGER_CRITICAL(::jel::Log::GetEditorLogger(), __VA_ARGS__)

} // jel

#endif //JELLY_LOG_H
