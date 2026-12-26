#include "Application.hpp"

#include <chrono>
#include <thread>

namespace sandbox
{
    Application::Application(int width, int height)
        : framebuffer(width, height),
          window("Software Renderer", width, height)
    {
    }

    void Application::run()
    {
        using Clock = std::chrono::steady_clock;

        constexpr auto frameDuration =
            std::chrono::milliseconds(16);

        while (running)
        {
            const auto frameStart = Clock::now();

            processEvents();

            if (!running)
            {
                break;
            }

            update();
            render();

            std::this_thread::sleep_until(
                frameStart + frameDuration
            );
        }
    }

    void Application::processEvents()
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = false;
            }

            if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                {
                    running = false;
                }
            }
        }
    }

    void Application::update()
    {
        // Future application state updates.
    }

    void Application::render()
    {
        framebuffer.clear();

        const int width = framebuffer.getWidth();
        const int height = framebuffer.getHeight();

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                const renderer::Pixel pixel{
                    .R = static_cast<std::uint8_t>(
                        width > 1 ? 255 * x / (width - 1) : 0
                    ),
                    .G = static_cast<std::uint8_t>(
                        height > 1 ? 255 * y / (height - 1) : 0
                    ),
                    .B = 0,
                    .Alpha = 255
                };

                framebuffer.setPixel(x, y, pixel);
            }
        }

        window.present(framebuffer);
    }
}