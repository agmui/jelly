//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_IEVENT_H
#define JELLY_IEVENT_H

#include "jlpch.h"

namespace jel {

#define NORMALIZE(TOK) NORMALIZE_ ## TOK
    // === auto gen enum and enum strings ===
    // Source - https://codereview.stackexchange.com/questions/237410/macro-to-generate-an-enum-and-an-array-of-strings
    // Posted by Lundin, modified by community. See post 'Timeline' for change history
#define EVENT_LIST(X) \
         /* input events */ \
        X(KEY_PRESS) \
        X(KEY_RELEASE) \
        X(KEY_REPEAT) \
         /* mouse events */ \
        X(MOUSE_MOVE) \
        X(MOUSE_BUTTON_PRESS) \
        X(MOUSE_BUTTON_RELEASE) \
        X(MOUSE_SCROLL)     \
        /* TODO: controller */ \
        /* Engine Event */ \
        X(WINDOW_RESIZE) \
        X(WINDOW_CLOSE) \
        X(WINDOW_FOCUS) \
        X(WINDOW_LOST_FOCUS) \
        X(WINDOW_MOVED)\
        /* app Event */ \
        X(APP_TICK) \
        X(APP_UPDATE) \
        X(APP_RENDER)


#define MAKE_ENUM(VAR) VAR,
    enum struct EventType {
        NONE = 0,
        EVENT_LIST(MAKE_ENUM)
    };

#define MAKE_CASES(VAR) case EventType::VAR: return #VAR;

    static const char *ErrorStrSwitch(EventType e) {
        switch (e) {
            case EventType::NONE:
                return "NONE";
            EVENT_LIST(MAKE_CASES)
            default:
                return "UNKNOWN";
        }
    }

#define MAKE_STRINGS(VAR) #VAR,
    constexpr const char *ErrorStr[] = {
            "NONE",
            EVENT_LIST(MAKE_STRINGS)
    };
    // ======================================

    enum EventCategory {
        EVENT_CATEGORY_NONE = 0,
        EVENT_CATEGORY_APPLICATION = 1 << 0,
        EVENT_CATEGORY_WINDOW = 1 << 1,
        EVENT_CATEGORY_INPUT = 1 << 2,
        EVENT_CATEGORY_KEYBOARD = 1 << 3,
        EVENT_CATEGORY_MOUSE = 1 << 4,
        EVENT_CATEGORY_MOUSE_BUTTON = 1 << 5,
//        CONTROLLER = 1 << 6, // TODO:
//        CONTROLLER_BUTTON = 1 << 7,
//        CONTROLLER_JOYSTICK = 1 << 8,
//        CONTROLLER_TRIGGER = 1 << 9,
    };

    inline std::ostream &operator<<(std::ostream &os, EventType type) {
        std::string s(ErrorStrSwitch(type));
        std::transform(s.begin(), s.end(), s.begin(), ::tolower);
        return os << s;
    }

    struct IEvent { //TODO: make buffered / non blocking

        [[nodiscard]] virtual int getCategoryFlags() const = 0;

        [[nodiscard]] virtual EventType getEventType() const = 0;

        [[nodiscard]] virtual std::string toString() const {
            std::stringstream sstream;
            sstream << getEventType();
            return sstream.str();
        }

        [[nodiscard]] inline bool isInCategory(EventCategory category) const { return getCategoryFlags() & category; }

        inline void consume() { m_IsConsumed = true; }

        [[nodiscard]] inline bool isConsumed() const { return m_IsConsumed; }

    private:
        bool m_IsConsumed = false;
    };

    //Note: must be inline or else you will get a multiple definition linking error
    inline std::ostream &operator<<(std::ostream &os, const IEvent &e) {
        return os << "event: " << e.toString();
    }


} // jel

// fmt v10 and above requires `fmt::formatter<T>` extends `fmt::ostream_formatter`.
// See: https://github.com/fmtlib/fmt/issues/3318
template<>
struct fmt::formatter<jel::EventType> : fmt::ostream_formatter {
};
template<>
struct fmt::formatter<jel::IEvent> : fmt::ostream_formatter {
};

#endif //JELLY_IEVENT_H
