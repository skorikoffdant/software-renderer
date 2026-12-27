#include <renderer/Framebuffer.hpp>

#include <cassert>
#include <iostream>
#include <stdexcept>

using renderer::Framebuffer;
using renderer::Pixel;

bool pixelsEqual(Pixel a, Pixel b)
{
    return a.R == b.R &&
           a.G == b.G &&
           a.B == b.B &&
           a.Alpha == b.Alpha;
}

template <typename Function>
void expectInvalidArgument(Function function)
{
    bool thrown = false;

    try
    {
        function();
    }
    catch (const std::invalid_argument&)
    {
        thrown = true;
    }

    assert(thrown);
}

void testDimensions()
{
    Framebuffer buffer(800, 600);

    assert(buffer.getWidth() == 800);
    assert(buffer.getHeight() == 600);
}

void testDefaultPixels()
{
    Framebuffer buffer(10, 10);

    const Pixel expected{0, 0, 0, 255};

    for (int y = 0; y < buffer.getHeight(); ++y)
    {
        for (int x = 0; x < buffer.getWidth(); ++x)
        {
            assert(pixelsEqual(buffer.getPixel({x, y}), expected));
        }
    }
}

void testPixelWriteRead()
{
    Framebuffer buffer(10, 10);

    const Pixel red{255, 0, 0, 255};
    const Pixel black{0, 0, 0, 255};

    buffer.setPixel({3, 5}, red);

    assert(pixelsEqual(buffer.getPixel({3, 5}), red));
    assert(pixelsEqual(buffer.getPixel({4, 5}), black));
    assert(pixelsEqual(buffer.getPixel({3, 4}), black));
}

void testCorners()
{
    Framebuffer buffer(8, 5);

    const Pixel red{255, 0, 0, 255};
    const Pixel green{0, 255, 0, 255};
    const Pixel blue{0, 0, 255, 255};
    const Pixel white{255, 255, 255, 255};

    buffer.setPixel({0, 0}, red);
    buffer.setPixel({7, 0}, green);
    buffer.setPixel({0, 4}, blue);
    buffer.setPixel({7, 4}, white);

    assert(pixelsEqual(buffer.getPixel({0, 0}), red));
    assert(pixelsEqual(buffer.getPixel({7, 0}), green));
    assert(pixelsEqual(buffer.getPixel({0, 4}), blue));
    assert(pixelsEqual(buffer.getPixel({7, 4}), white));
}

void testInvalidCoordinates()
{
    Framebuffer buffer(5, 3);

    const Pixel red{255, 0, 0, 255};

    expectInvalidArgument([&]()
    {
        buffer.setPixel({-1, 0}, red);
    });

    expectInvalidArgument([&]()
    {
        buffer.setPixel({0, -1}, red);
    });

    expectInvalidArgument([&]()
    {
        buffer.setPixel({5, 0}, red);
    });

    expectInvalidArgument([&]()
    {
        buffer.setPixel({0, 3}, red);
    });

    expectInvalidArgument([&]()
    {
        buffer.getPixel({-1, 0});
    });

    expectInvalidArgument([&]()
    {
        buffer.getPixel({0, -1});
    });

    expectInvalidArgument([&]()
    {
        buffer.getPixel({5, 0});
    });

    expectInvalidArgument([&]()
    {
        buffer.getPixel({0, 3});
    });

    // Invalid writes must not modify valid pixels.
    assert(pixelsEqual(buffer.getPixel({0, 0}), Pixel{}));
    assert(pixelsEqual(buffer.getPixel({0, 1}), Pixel{}));
}

void testInvalidDimensions()
{
    expectInvalidArgument([]()
    {
        Framebuffer buffer(0, 10);
    });

    expectInvalidArgument([]()
    {
        Framebuffer buffer(10, 0);
    });

    expectInvalidArgument([]()
    {
        Framebuffer buffer(-10, 10);
    });

    expectInvalidArgument([]()
    {
        Framebuffer buffer(10, -10);
    });
}

void testSinglePixelFramebuffer()
{
    Framebuffer buffer(1, 1);

    const Pixel color{100, 150, 200, 128};

    buffer.setPixel({0, 0}, color);

    assert(pixelsEqual(buffer.getPixel({0, 0}), color));
}

int main()
{
    testDimensions();
    std::cout << "[PASS] Dimensions\n";

    testDefaultPixels();
    std::cout << "[PASS] Default pixels\n";

    testPixelWriteRead();
    std::cout << "[PASS] Pixel write/read\n";

    testCorners();
    std::cout << "[PASS] Corners\n";

    testInvalidCoordinates();
    std::cout << "[PASS] Invalid coordinates\n";

    testInvalidDimensions();
    std::cout << "[PASS] Invalid dimensions\n";

    testSinglePixelFramebuffer();
    std::cout << "[PASS] Single pixel framebuffer\n";

    std::cout << "\nAll framebuffer tests passed.\n";

    return 0;
}