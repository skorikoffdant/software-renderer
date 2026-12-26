#include <algorithm>
#include <renderer/Framebuffer.hpp>
#include <iostream>
#include <stdexcept>



namespace renderer{

    bool Framebuffer::is_valid(int idx, int idy) const{

        return idx >= 0 && idx < width && idy >= 0 && idy < height;

    }

    std::size_t Framebuffer::to_index(int idx, int idy) const
    {   
        if(!is_valid(idx, idy)){
            throw std::invalid_argument("Invalid idx/idy to index conversion (check dimensions of the image)");
        }

        std::size_t index = static_cast<std::size_t>(idy) * static_cast<std::size_t>(width) + static_cast<std::size_t>(idx);

        return index;
    }

    int Framebuffer::getWidth() const
    {
        return width;
    }

    int Framebuffer::getHeight() const
    {
        return height;
    }

    Framebuffer::Framebuffer(int w, int h)
        : width(w), height(h)
    {

        if(width <= 0 || height <= 0)
        {
            throw std::invalid_argument("Invalid framebuffer dimensions");
        }

        pixels.resize(static_cast<std::size_t>(width) * static_cast<std::size_t>(height));

    }

    void Framebuffer::setPixel(int idx, int idy, Pixel pixel)
    {
        pixels[to_index(idx, idy)] = pixel;
    }

    Pixel Framebuffer::getPixel(int idx, int idy) const{
        return pixels[to_index(idx, idy)];
    }

    const Pixel* Framebuffer::data() const{
        return pixels.data();
    }

    void Framebuffer::clear(Pixel color)
    {
        std::fill(pixels.begin(), pixels.end(), color);
    }
}