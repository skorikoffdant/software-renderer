#pragma once
#include "Pixel.hpp"
#include <vector>
#include <cstddef>


namespace renderer{

    class Framebuffer
    {
    public:
        Pixel getPixel(int idx, int idy) const;
        void setPixel(int idx, int idy, Pixel pixel);

        Framebuffer(int width, int height);

        int getWidth() const;
        int getHeight() const;

        const Pixel* data() const;

        void clear(Pixel color = Pixel{});

    private:

        int width = 0;
        int height = 0;

        std::vector<Pixel> pixels;
    
        std::size_t to_index(int idx, int idy) const;
        bool is_valid(int idx, int idy) const;

    };

}