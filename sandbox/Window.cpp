#include "Window.hpp"

#include <stdexcept>
#include <string>

namespace sandbox
{
    Window::Window(const char* title, int width, int height)
    {
        if (SDL_Init(SDL_INIT_VIDEO) != 0)
        {
            throw std::runtime_error(SDL_GetError());
        }

        window = SDL_CreateWindow(
            title,
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            width,
            height,
            SDL_WINDOW_SHOWN
        );

        if (!window)
        {
            std::string error = SDL_GetError();

            SDL_Quit();

            throw std::runtime_error(error);
        }
    }

    Window::~Window()
    {
        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    void Window::present(
        const renderer::Framebuffer& framebuffer
    )
    {
        static_assert(sizeof(renderer::Pixel) == 4);

        SDL_Surface* surface = SDL_GetWindowSurface(window);

        if (!surface)
        {
            throw std::runtime_error(SDL_GetError());
        }

        if (surface->w != framebuffer.getWidth() ||
            surface->h != framebuffer.getHeight())
        {
            throw std::runtime_error(
                "Framebuffer and window dimensions do not match"
            );
        }

        const bool mustLock = SDL_MUSTLOCK(surface);

        if (mustLock && SDL_LockSurface(surface) != 0)
        {
            throw std::runtime_error(SDL_GetError());
        }

        const int result = SDL_ConvertPixels(
            framebuffer.getWidth(),
            framebuffer.getHeight(),
            SDL_PIXELFORMAT_RGBA32,
            framebuffer.data(),
            framebuffer.getWidth() *
                static_cast<int>(sizeof(renderer::Pixel)),
            surface->format->format,
            surface->pixels,
            surface->pitch
        );

        if (mustLock)
        {
            SDL_UnlockSurface(surface);
        }

        if (result != 0)
        {
            throw std::runtime_error(SDL_GetError());
        }

        if (SDL_UpdateWindowSurface(window) != 0)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }
}