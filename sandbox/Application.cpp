#include "Application.hpp"
#include <renderer/Colors.hpp>
#include <chrono>
#include <thread>
#include <cassert>

namespace colors = renderer::colors;

namespace sandbox
{
    Application::Application(int width, int height)
        : framebuffer(width, height),
        rasterizer(framebuffer),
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

        framebuffer.clear(colors::Black);

        // 1. Shallow positive slope
        rasterizer.drawLineNaive(
            50, 350, 50, 150, colors::Red
        );

        // 2. Steep positive slope
        rasterizer.drawLineNaive(
            500, 600, 50, 250, colors::Green
        );

        // 3. Negative slope
        rasterizer.drawLineNaive(
            50, 350, 350, 250, colors::Cyan
        );

        // 4. Reversed endpoints
        rasterizer.drawLineNaive(
            750, 450, 350, 250, colors::Gold
        );

        // 5. Horizontal line
        rasterizer.drawLineNaive(
            50, 350, 450, 450, colors::Magenta
        );

        // 6. Vertical line
        rasterizer.drawLineNaive(
            600, 600, 400, 550, colors::White
        );

        window.present(framebuffer);

    }
}