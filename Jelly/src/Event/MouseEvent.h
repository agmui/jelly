//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_MOUSEEVENT_H
#define JELLY_MOUSEEVENT_H

#include "IEvent.h"
#include "MouseCodes.h"

namespace jel {

    namespace Mouse {

        struct MouseMoveEvent : public IEvent {
            double x, y;

            MouseMoveEvent(double x, double y) : x(x), y(y) {}

            [[nodiscard]] std::string toString() const override {
                std::stringstream sstream;
                sstream << getEventType() << "( " << x << ", " << y << " )";
                return sstream.str();
            }

            [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_MOUSE | EVENT_CATEGORY_INPUT; };

            [[nodiscard]] inline EventType getEventType() const override { return EventType::MOUSE_MOVE; };
        };

        struct MouseButtonPressEvent : public IEvent {
            MouseCode button;

            explicit MouseButtonPressEvent(MouseCode button) : button(button) {}

            [[nodiscard]] std::string toString() const override {
                std::stringstream sstream;
                sstream << getEventType() << "( " << MouseCodeToString(button) << " )"; //TODO: get button string
                return sstream.str();
            }

            [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_MOUSE_BUTTON | EVENT_CATEGORY_INPUT; };

            [[nodiscard]] inline EventType getEventType() const override { return EventType::MOUSE_BUTTON_PRESS; };
        };

        struct MouseButtonReleaseEvent : public IEvent {

            MouseCode button;

            explicit MouseButtonReleaseEvent(MouseCode button) : button(button) {}

            [[nodiscard]] std::string toString() const override {
                std::stringstream sstream;
                sstream << getEventType() << "( " << MouseCodeToString(button) << " )"; //TODO: get button string
                return sstream.str();
            }

            [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_MOUSE_BUTTON | EVENT_CATEGORY_INPUT; };

            [[nodiscard]] inline EventType getEventType() const override { return EventType::MOUSE_BUTTON_RELEASE; };
        };

        struct MouseScrollEvent : public IEvent {
            double x_offset, y_offset;

            MouseScrollEvent(double x_offset, double y_offset) : x_offset(x_offset), y_offset(y_offset) {}

            [[nodiscard]] std::string toString() const override {
                std::stringstream sstream;
                sstream << getEventType() << "( x_offset = " << x_offset << ", y_offset = " << y_offset << " )";
                return sstream.str();
            }

            [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_MOUSE | EVENT_CATEGORY_INPUT; };

            [[nodiscard]] inline EventType getEventType() const override { return EventType::MOUSE_SCROLL; };
        };
    } // mouse
} // jel

#endif //JELLY_MOUSEEVENT_H
