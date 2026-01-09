//
// Created by agmui on 1/8/26.
//

#ifndef JELLY_GLFWLINUX_H
#define JELLY_GLFWLINUX_H

#include "IWindow.h"
#include "jlpch.h"
#include "Jelly/src/IWindow.h"

namespace jel {

    class GLFWLinux : public IWindow {
    public:
        explicit GLFWLinux(const WindowProps &windowProps);

        ~GLFWLinux() override;

        void onUpdate() override;

        void setTitle(const std::string &title) override;

        [[nodiscard]] int getWidth() const override;

        [[nodiscard]] int getHeight() const override;

        void setEventCallback(const EventCallbackFn &callback) override;

        void setVSync(bool enable) override;

        [[nodiscard]] bool isVSync() const override;

        bool shouldClose() override;

    private:

        int m_PosX{}, m_PosY{}; // position of top left corner
        int m_Width{}, m_Height{};
        bool m_VSync{};
        std::string m_Title;

        EventCallbackFn eventCallback;

        GLFWwindow* m_Window{};

        bool init(const WindowProps &windowProps);
    };

} // jel

#endif //JELLY_GLFWLINUX_H
