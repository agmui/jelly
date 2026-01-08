//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_WINDOWEVENT_H
#define JELLY_WINDOWEVENT_H

#include "IEvent.h"
#include <sstream>
#include <string>

namespace jel {

    struct WindowResizeEvent : public IEvent {
        unsigned int width, height;

        WindowResizeEvent(unsigned int width, unsigned int height) : width(width), height(height) {}

        [[nodiscard]] std::string toString() const override {
            std::stringstream sstream;
            sstream << getEventType() << "( " << width << ", " << height << " )";
            return sstream.str();
        }

        [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_WINDOW; };

        [[nodiscard]] inline EventType getEventType() const override { return EventType::WINDOW_RESIZE; };

    };

    struct WindowCloseEvent : public IEvent {
        WindowCloseEvent() = default;

        [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_WINDOW; };

        [[nodiscard]] inline EventType getEventType() const override { return EventType::WINDOW_CLOSE; };
    };

    struct WindowFocusEvent : public IEvent {
        WindowFocusEvent() = default;

        [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_WINDOW; };

        [[nodiscard]] inline EventType getEventType() const override { return EventType::WINDOW_FOCUS; };
    };

    struct WindowLostFocusEvent : public IEvent {
        WindowLostFocusEvent() = default;

        [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_WINDOW; };

        [[nodiscard]] inline EventType getEventType() const override { return EventType::WINDOW_LOST_FOCUS; };
    };

    struct WindowMovedEvent : public IEvent {
        WindowMovedEvent() = default;

        [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_WINDOW; };

        [[nodiscard]] inline EventType getEventType() const override { return EventType::WINDOW_MOVED; };
    };

} // jel

#endif //JELLY_WINDOWEVENT_H
