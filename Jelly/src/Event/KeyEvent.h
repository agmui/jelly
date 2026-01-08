//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_KEYEVENT_H
#define JELLY_KEYEVENT_H

#include "IEvent.h"
#include "KeyCodes.h"
#include <string>
#include <sstream>

namespace jel {

    namespace Key {

        struct KeyEvent : public IEvent {
            KeyCode keyCode;
            bool keyCtrl, keyShift, keyAlt, keySuper;

            [[nodiscard]] std::string toString() const override {
                std::stringstream sstream;
                sstream << getEventType() << "( " << KeyCodeToString(keyCode) << " )";
                return sstream.str();
            }

            [[nodiscard]] int getCategoryFlags() const override {
                return EVENT_CATEGORY_KEYBOARD | EVENT_CATEGORY_INPUT;
            };
        protected:
            explicit KeyEvent(const KeyCode keyCode, bool keyCtrl, bool keyShift, bool keyAlt, bool keySuper)
                    : keyCode(keyCode), keyCtrl(keyCtrl), keyShift(keyShift), keyAlt(keyAlt), keySuper(keySuper) {}
        };

        struct KeyPressEvent : public KeyEvent {

            KeyPressEvent(KeyCode keyCode, bool ctrl, bool shift, bool alt, bool super)
                    : KeyEvent(keyCode, ctrl, shift, alt, super) {}


            [[nodiscard]] inline EventType getEventType() const override { return EventType::KEY_PRESS; };
        };

        struct KeyReleaseEvent : public KeyEvent {

            KeyReleaseEvent(KeyCode keyCode, bool ctrl, bool shift, bool alt, bool super)
                    : KeyEvent(keyCode, ctrl, shift, alt, super) {}

            [[nodiscard]] inline EventType getEventType() const override { return EventType::KEY_RELEASE; };
        };

        struct KeyRepeatEvent : public KeyEvent {
            int repeat;

            KeyRepeatEvent(KeyCode keyCode, bool ctrl, bool shift, bool alt, bool super, int repeat = 0)
                    : KeyEvent(keyCode, ctrl, shift, alt, super), repeat(repeat) {}


            [[nodiscard]] std::string toString() const override {
                std::stringstream sstream;
                sstream << getEventType() << "( " << KeyCodeToString(keyCode) << " , repeat = " << repeat << " )";
                return sstream.str();
            }

            [[nodiscard]] inline EventType getEventType() const override { return EventType::KEY_REPEAT; };
        };

    } // Key
} // jel

#endif //JELLY_KEYEVENT_H
