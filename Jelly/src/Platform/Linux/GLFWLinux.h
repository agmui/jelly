//
// Created by agmui on 1/8/26.
//

#ifndef JELLY_GLFWLINUX_H
#define JELLY_GLFWLINUX_H

#include "IWindow.h"
#include "Event/KeyEvent.h"
#include "Event/MouseEvent.h"
#include "Event/WindowEvent.h"
#include "Renderer/IGraphicsContext.h"
#include "Platform/OpenGL/OpenGLContext.h"
#include "jlpch.h"

namespace jel {

    class GLFWLinux : public IWindow {
    public:
        explicit GLFWLinux(const WindowProps &windowProps);

        ~GLFWLinux() override;

        void onUpdate() override;

        void setTitle(const std::string &title) override;

        std::string &getTitle() override;

        [[nodiscard]] int getWidth() const override;

        [[nodiscard]] int getHeight() const override;

        void setEventCallback(const EventCallbackFn &callback) override;

        void setWidthHeight(int width, int height) {
            m_Width = width;
            m_Height = height;
        }

        void setVSync(bool enable) override;

        [[nodiscard]] bool isVSync() const override;

        bool shouldClose() override;

        void setCloseFlag(bool close) override;

        [[nodiscard]] void* getNativeWindow() const override;
    private:

        int m_PosX{}, m_PosY{}; // position of top left corner
        int m_Width{}, m_Height{};
        bool m_VSync{};
        std::string m_Title;

        EventCallbackFn dispatchEvent;

        GLFWwindow *m_Window{};
        IGraphicsContext *m_Context;

        bool init(const WindowProps &windowProps);


        // These are callback methods called by GLFW when an event occurs.
        // GLFW requires all these functions to be static. all these functions call dispatchEvent

        static void GLFWKeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);

        static void GLFWCharCallback(GLFWwindow *window, unsigned int keycode);

        static void GLFWMousePositionCallback(GLFWwindow *window, double xpos, double ypos);

        static void GLFWMouseButtonCallback(GLFWwindow *window, int button, int action, int mods);

        static void GLFWScrollCallback(GLFWwindow *window, double xoffset, double yoffset);

        static void GLFWWindowResizeCallback(GLFWwindow *window, int width, int height);

        static void GLFWWindowCloseCallback(GLFWwindow *window);

        static void GLFWErrorCallback(int error_code, const char *description);
    };

} // jel

#endif //JELLY_GLFWLINUX_H
