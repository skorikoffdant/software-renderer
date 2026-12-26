#pragma once

#include "Window.hpp"
#include <renderer/Framebuffer.hpp>

namespace sandbox
{
    class Application
    {
    public:
        Application(int width, int height);

        void run();

    private:
        renderer::Framebuffer framebuffer;
        Window window;

        bool running = true;

        void processEvents();
        void update();
        void render();
    };
}