#pragma once
#include <cstdint>

namespace renderer{

    struct Pixel{ //Pixel structure
        std::uint8_t R = 0;
        std::uint8_t G = 0;
        std::uint8_t B = 0;
        std::uint8_t Alpha = 255;
    };

}