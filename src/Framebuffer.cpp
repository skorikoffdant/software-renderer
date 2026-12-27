
#include <algorithm>
#include <renderer/Framebuffer.hpp>
#include <iostream>
#include <stdexcept>



namespace renderer{

    bool Framebuffer::is_valid(Point2D point) const{

        const auto& [idx, idy] = point;

        return idx >= 0 && idx < width && idy >= 0 && idy < height;

    }

    std::size_t Framebuffer::to_index(Point2D point) const
    {   

        const auto& [idx, idy] = point;

        if(!is_valid(point)){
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

    void Framebuffer::setPixel(Point2D point, Pixel pixel)
    {
        pixels[to_index(point)] = pixel;
    }

    Pixel Framebuffer::getPixel(Point2D point) const{
        return pixels[to_index(point)];
    }

    const Pixel* Framebuffer::data() const{
        return pixels.data();
    }

    void Framebuffer::clear(Pixel color)
    {
        std::fill(pixels.begin(), pixels.end(), color);
    }
}