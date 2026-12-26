#pragma once

#include <SDL.h>
#include <renderer/Framebuffer.hpp>

namespace sandbox
{
    class Window
    {
    public:
        Window(const char* title, int width, int height);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        void present(
            const renderer::Framebuffer& framebuffer
        );

    private:
        SDL_Window* window = nullptr;
    };
}