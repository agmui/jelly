//
// Created by agmui on 1/8/26.
//

#ifndef JELLY_IWINDOW_H
#define JELLY_IWINDOW_H


#include "Event/IEvent.h"
#include "jlpch.h"

namespace jel {

    struct WindowProps {
        std::string title;
        int width;
        int height;
        bool VSync;

        WindowProps(std::string title = "Jelly!",
                    int width = 1280, int height = 720, bool VSync = false)
                : title(std::move(title)), width(width), height(height), VSync(VSync) {}
    };

    class IWindow {
    public:
        using EventCallbackFn = std::function<void(IEvent &)>;

        virtual ~IWindow() = default;

        virtual void onUpdate() = 0;

        virtual void setTitle(const std::string &title) = 0;

        [[nodiscard]] virtual int getWidth() const = 0;

        [[nodiscard]] virtual int getHeight() const = 0;

        virtual void setEventCallback(const EventCallbackFn &callback) = 0;

        virtual void setVSync(bool enable) = 0;

        [[nodiscard]] virtual bool isVSync() const = 0;

        virtual bool shouldClose() = 0; // checks the close flag of the window

        static std::shared_ptr<IWindow> createWindow(const WindowProps& windowProps);
    };

} // jel

#endif //JELLY_IWINDOW_H
