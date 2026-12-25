#include <SDL.h>
#include <iostream>
#include <renderer/Framebuffer.hpp>

int main(int argc, char* argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::cerr << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Software Renderer",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        SDL_WINDOW_SHOWN
    );

    if (!window)
    {
        std::cerr << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    renderer::Framebuffer buffer(800, 600);

    SDL_Surface* surface = SDL_GetWindowSurface(window);

    std::cout << "Surface width: " << surface->w << '\n';
    std::cout << "Surface height: " << surface->h << '\n';
    std::cout << "Surface pitch: " << surface->pitch << '\n';

    std::cout << "Surface format: "
          << SDL_GetPixelFormatName(surface->format->format)
          << '\n';




    int width = buffer.getWidth();
    int height = buffer.getHeight();

    for (int y = 0; y < buffer.getHeight(); y++)
    {
        for (int x = 0; x < buffer.getWidth(); x++)
        {

            renderer::Pixel pixel{
                .R = static_cast<std::uint8_t>(255 * x / (width - 1)),
                .G = static_cast<std::uint8_t>(255 * y / (height -1)),
                .B = 0,
                .Alpha = 255
            };
            buffer.setPixel(x, y, pixel);
        }
    }

    int result = SDL_ConvertPixels(
        buffer.getWidth(),
        buffer.getHeight(),
        SDL_PIXELFORMAT_RGBA32,
        buffer.data(),
        buffer.getWidth() * sizeof(renderer::Pixel),
        surface->format->format,
        surface->pixels,
        surface->pitch
    );

    SDL_UpdateWindowSurface(window);

    SDL_Event event;

    while (SDL_WaitEvent(&event))
    {
        if (event.type == SDL_QUIT)
            break;
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}