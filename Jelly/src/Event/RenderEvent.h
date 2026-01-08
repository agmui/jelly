//
// Created by agmui on 1/7/26.
//

#ifndef JELLY_RENDEREVENT_H
#define JELLY_RENDEREVENT_H

#include "IEvent.h"

namespace jel {

    struct AppTickEvent : public IEvent {
        AppTickEvent() = default;

        [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_APPLICATION; };

        [[nodiscard]] inline EventType getEventType() const override { return EventType::APP_TICK; };
    };

    struct AppUpdateEvent : public IEvent {
        AppUpdateEvent() = default;

        [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_APPLICATION; };

        [[nodiscard]] inline EventType getEventType() const override { return EventType::APP_UPDATE; };
    };

    struct AppRenderEvent : public IEvent {
        AppRenderEvent() = default;

        [[nodiscard]] int getCategoryFlags() const override { return EVENT_CATEGORY_APPLICATION; };

        [[nodiscard]] inline EventType getEventType() const override { return EventType::APP_RENDER; };
    };

} // jel

#endif //JELLY_RENDEREVENT_H
