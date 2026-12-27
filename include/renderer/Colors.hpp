#pragma once

#include <renderer/Pixel.hpp>

namespace renderer::colors
{
    // Basic colors
    inline constexpr Pixel Black       {  0,   0,   0, 255};
    inline constexpr Pixel White       {255, 255, 255, 255};

    // Primary colors
    inline constexpr Pixel Red         {255,   0,   0, 255};
    inline constexpr Pixel Green       {  0, 255,   0, 255};
    inline constexpr Pixel Blue        {  0,   0, 255, 255};

    // Secondary colors
    inline constexpr Pixel Yellow      {255, 255,   0, 255};
    inline constexpr Pixel Cyan        {  0, 255, 255, 255};
    inline constexpr Pixel Magenta     {255,   0, 255, 255};

    // Grayscale
    inline constexpr Pixel DarkGray    { 64,  64,  64, 255};
    inline constexpr Pixel Gray        {128, 128, 128, 255};
    inline constexpr Pixel LightGray   {192, 192, 192, 255};

    // Additional colors
    inline constexpr Pixel Orange      {255, 165,   0, 255};
    inline constexpr Pixel Purple      {128,   0, 128, 255};
    inline constexpr Pixel Pink        {255, 192, 203, 255};
    inline constexpr Pixel Brown       {165,  42,  42, 255};
    inline constexpr Pixel Gold        {255, 215,   0, 255};
    inline constexpr Pixel Navy        {  0,   0, 128, 255};
    inline constexpr Pixel Teal        {  0, 128, 128, 255};
    inline constexpr Pixel Olive       {128, 128,   0, 255};
    inline constexpr Pixel Lime        {128, 255,   0, 255};
    inline constexpr Pixel SkyBlue     {135, 206, 235, 255};

    // Transparent
    inline constexpr Pixel Transparent {  0,   0,   0,   0};
}