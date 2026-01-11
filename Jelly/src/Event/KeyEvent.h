//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_KEYEVENT_H
#define JELLY_KEYEVENT_H

#include "IEvent.h"
#include "KeyCodes.h"
#include "jlpch.h"


namespace jel {

    using namespace Key;

    struct KeyEvent : public IEvent {
        KeyCode keyCode;
        bool keyCtrl, keyShift, keyAlt, keySuper;

        [[nodiscard]] std::string toString() const override {
            std::stringstream sstream;
            // use switch to not affect cache
            sstream << getEventType() << "( " << KeyCodeToStringSwitch(keyCode)
                    << ((keyCtrl) ? "+ctrl" : "") << ((keyShift) ? "+shift" : "") << ((keyAlt) ? "+alt" : "")
                    << ((keySuper) ? "+super" : "")
                    << " )";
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

        // KeyReleaseEvent needs to have a different toString because when a chord is pressed down and then one key
        // is lifted all the active modifiers still print out
        [[nodiscard]] std::string toString() const override {
            std::stringstream sstream;
            // use switch to not affect cache
            sstream << getEventType() << "( " << KeyCodeToStringSwitch(keyCode) << " )";
            return sstream.str();
        }
    };

    struct KeyRepeatEvent : public KeyEvent {

        KeyRepeatEvent(KeyCode keyCode, bool ctrl, bool shift, bool alt, bool super)
                : KeyEvent(keyCode, ctrl, shift, alt, super) {}


        [[nodiscard]] inline EventType getEventType() const override { return EventType::KEY_REPEAT; };
    };

    // for now, specifically used for imgui
    struct KeyTypedEvent : public IEvent {
        explicit KeyTypedEvent(unsigned int keyCode)
                : keyCode(keyCode) {}

        unsigned int keyCode;

        [[nodiscard]] inline EventType getEventType() const override { return EventType::KEY_TYPED; };

        // KeyTypedEvent needs to have a different toString because when a chord is pressed down and then one key
        // is lifted all the active modifiers still print out
        [[nodiscard]] std::string toString() const override {
            std::stringstream sstream;
            // use switch to not affect cache
            sstream << getEventType() << "( unicode = " << keyCode << " )"; //TODO: use fmt to print as unicode
            return sstream.str();
        }

        [[nodiscard]] int getCategoryFlags() const override {
            return EVENT_CATEGORY_KEYBOARD | EVENT_CATEGORY_INPUT;
        };
    };
} // jel::Key

#endif //JELLY_KEYEVENT_H
