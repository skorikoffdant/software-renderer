#pragma once

#include "renderer/Point2D.hpp"
#include <renderer/Framebuffer.hpp>


namespace renderer{

    class Rasterizer
    {
    public:

        Rasterizer(Framebuffer& framebuffer);

        void drawHorizontalLine(int x0, int x1, int y, Pixel color);
        void drawVerticalLine(int x, int y0, int y1, Pixel color);
        void drawLineNaive(Point2D start, Point2D end, Pixel color);
        void drawLineDDA(Point2D start, Point2D end, Pixel color);
        void drawLineDDADominantAxis(Point2D start, Point2D end, Pixel color);
        void drawLineBresenham(Point2D start, Point2D end, Pixel color);

    private:

        Framebuffer& framebuffer;

    };

}