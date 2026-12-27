#pragma once

#include <renderer/Framebuffer.hpp>


namespace renderer{

    class Rasterizer
    {
    public:

        Rasterizer(Framebuffer& framebuffer);

        void drawHorizontalLine(int x0, int x1, int y, Pixel color);
        void drawVerticalLine(int x, int y0, int y1, Pixel color);
        void drawLineNaive(int x0, int x1, int y0,int y1, Pixel color);

    private:

        Framebuffer& framebuffer;

    };

}