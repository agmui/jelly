//
// Created by agmui on 1/11/26.
//

#ifndef JELLY_ASSERTS_H
#define JELLY_ASSERTS_H

#ifdef JELLY_DEBUG
    #if defined(JEL_PLATFORM_WINDOWS)
        #define JEL_DEBUGBREAK() __debugbreak()
    #elif defined(JEL_PLATFORM_LINUX)
        #include <csignal>
        #define JEL_DEBUGBREAK() raise(SIGTRAP)
    #else
        //#warning "Platform doesn't support debugbreak yet"
        #define JEL_DEBUGBREAK()
    #endif
    #define JELLY_ENABLE_ASSERTS
#else
    #define JEL_DEBUGBREAK()
#endif


#include "Log.h"
#include <filesystem>

#ifdef JELLY_ENABLE_ASSERTS
    // Alternatively we could use the same "default" message for both "WITH_MSG" and "NO_MSG" and
    // provide support for custom formatting by concatenating the formatting string instead of having the format inside the default message
    #define JEL_INTERNAL_ASSERT_IMPL(type, check, msg, ...) { if(!(check)) { JEL##type##ERROR(msg, __VA_ARGS__); JEL_DEBUGBREAK(); } }
    #define JEL_INTERNAL_ASSERT_WITH_MSG(type, check, ...) JEL_INTERNAL_ASSERT_IMPL(type, check, "Assertion failed {0}:{1}: {2}", std::filesystem::path(__FILE__).filename().string(), __LINE__, __VA_ARGS__)
    #define JEL_INTERNAL_ASSERT_NO_MSG(type, check) JEL_INTERNAL_ASSERT_IMPL(type, check, "Assertion '{0}' failed at {1}:{2}", #check, std::filesystem::path(__FILE__).filename().string(), __LINE__)

    #define JEL_INTERNAL_ASSERT_GET_MACRO_NAME(arg1, arg2, macro, ...) macro
    #define JEL_INTERNAL_ASSERT_GET_MACRO(...) JEL_INTERNAL_ASSERT_GET_MACRO_NAME(__VA_ARGS__, JEL_INTERNAL_ASSERT_WITH_MSG, JEL_INTERNAL_ASSERT_NO_MSG)

    // Currently accepts at least the condition and one additional parameter (the message) being optional
    #define JEL_ASSERT(...) JEL_INTERNAL_ASSERT_GET_MACRO(__VA_ARGS__)(_, __VA_ARGS__)
    #define JEL_ENGINE_ASSERT(...) JEL_INTERNAL_ASSERT_GET_MACRO(__VA_ARGS__)(_ENGINE_, __VA_ARGS__)
#else
    #define JEL_ASSERT(...)
    #define JEL_ENGINE_ASSERT(...)
#endif

#endif //JELLY_ASSERTS_H
