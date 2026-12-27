#include "Application.hpp"
#include <renderer/Colors.hpp>
#include <chrono>
#include <thread>
#include <cassert>
#include <cmath>
#include <numbers>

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

        using Clock = std::chrono::steady_clock;
        static const auto start = Clock::now();

        const double time = std::chrono::duration<double>(
            Clock::now() - start
        ).count();

        const double angle = time * std::numbers::pi / 2.0;

        const int cx = framebuffer.getWidth() / 2;
        const int cy = framebuffer.getHeight() / 2;

        const double radius = 200.0;

        const int dx = std::round(radius * std::cos(angle));
        const int dy = std::round(radius * std::sin(angle));

        rasterizer.drawLineNaive(
            cx - dx,
            cx + dx,
            cy - dy,
            cy + dy,
            colors::Cyan
        );

        window.present(framebuffer);

    }
}