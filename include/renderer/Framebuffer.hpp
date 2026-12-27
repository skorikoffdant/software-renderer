#pragma once
#include "Pixel.hpp"
#include <vector>
#include <cstddef>
#include "Point2D.hpp"

namespace renderer{

    class Framebuffer
    {
    public:
        Pixel getPixel(Point2D point) const;
        void setPixel(Point2D point, Pixel pixel);

        Framebuffer(int width, int height);

        int getWidth() const;
        int getHeight() const;

        const Pixel* data() const;

        void clear(Pixel color = Pixel{});

    private:

        int width = 0;
        int height = 0;

        std::vector<Pixel> pixels;
    
        std::size_t to_index(Point2D point) const;
        bool is_valid(Point2D point) const;

    };

}