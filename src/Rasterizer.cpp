#include "renderer/Point2D.hpp"
#include <algorithm>
#include <cmath>
#include <renderer/Rasterizer.hpp>
#include <iostream>
#include <stdexcept>


namespace renderer{



    Rasterizer::Rasterizer(Framebuffer& framebuffer)
        : framebuffer(framebuffer)
    {
    }


    void Rasterizer::drawHorizontalLine(int x0, int x1, int y, Pixel color)
    {
        
        if(x0>x1){std::swap(x0, x1);}

        for(int idx = x0; idx <= x1; idx++){
            framebuffer.setPixel({idx, y}, color);
        }

    }



    void Rasterizer::drawVerticalLine(int x, int y0, int y1, Pixel color)
    {

        if(y0>y1){std::swap(y0, y1);}

        for(int idy = y0; idy <= y1; idy++){
            framebuffer.setPixel({x, idy}, color);
        }

    }



    // Naive line rasterization using the slope equation
    // and dominant-axis traversal.
    //
    // Mathematical derivation:
    // docs/rasterization/NaiveRasterization.pdf

    void Rasterizer::drawLineNaive(Point2D start, Point2D end, Pixel color)
    {   

        auto& [x0, y0] = start;
        auto& [x1, y1] = end;

        if(start == end){framebuffer.setPixel(start, color); return;}


        int delta_x = x1 - x0;
        int delta_y = y1 - y0;

        if(std::abs(delta_x) > std::abs(delta_y)){
            double tg = static_cast<double>(delta_y) / static_cast<double>(delta_x);
            if (x0 > x1){std::swap(start, end);}
            for(int idx = x0; idx <= x1; idx++){
                double y_new = tg * (idx - x0) + y0;
                int y_new_rounded = std::round(y_new);

                framebuffer.setPixel({idx, y_new_rounded}, color);         
            }
        }
        else{
            double tg = static_cast<double>(delta_x) / static_cast<double>(delta_y);
            if(y0 > y1){std::swap(start, end);}
            for(int idy = y0; idy <= y1; idy++)
            {
                double x_new = tg * (idy - y0) + x0;
                int x_new_rounded = std::round(x_new);

                framebuffer.setPixel({x_new_rounded, idy}, color);         
            }
        }
    }



    // DDA line rasterization using incremental floating-point
    // updates along both coordinate axes.
    //
    // Mathematical derivation:
    // docs/rasterization/DDARasterization.pdf

    void Rasterizer::drawLineDDA(Point2D start, Point2D end, Pixel color)
    {
        if(start == end){framebuffer.setPixel(start, color); return;}

        auto& [x0, y0] = start;
        auto& [x1, y1] = end;

        int delta_x = x1 - x0;
        int delta_y = y1 - y0;

        int N = std::max(std::abs(delta_x), std::abs(delta_y));

        double s_x = static_cast<double>(delta_x)/N;
        double s_y = static_cast<double>(delta_y)/N;

        double curr_x = x0;
        double curr_y = y0;

        for(int i = 0; i <= N; i++){
            int x_rounded = std::round(curr_x);
            int y_rounded = std::round(curr_y);
            framebuffer.setPixel({x_rounded, y_rounded}, color);
            curr_x += s_x;
            curr_y += s_y;
        }

    }




    // DDA line rasterization using dominant-axis traversal
    // and incremental updates of the secondary coordinate,
    // eliminating one rounding operation per iteration.
    //
    // Mathematical derivation:
    // docs/rasterization/DDARasterization.pdf

    void Rasterizer::drawLineDDADominantAxis(Point2D start, Point2D end, Pixel color)
    {
        auto& [x0, y0] = start;
        auto& [x1, y1] = end;

        if(start == end){framebuffer.setPixel(start, color); return;}


        int delta_x = x1 - x0;
        int delta_y = y1 - y0;

        if(std::abs(delta_x) > std::abs(delta_y)){
            double tg = static_cast<double>(delta_y) / static_cast<double>(delta_x);
            if (x0 > x1){std::swap(start, end);}
            double y_curr = y0;
            for(int idx = x0; idx <= x1; idx++){
                int y_rounded = std::round(y_curr);
                framebuffer.setPixel({idx, y_rounded}, color);         
                y_curr += tg;
            }
        }
        else{
            double tg = static_cast<double>(delta_x) / static_cast<double>(delta_y);
            if(y0 > y1){std::swap(start, end);}
            double x_curr = x0;
            for(int idy = y0; idy <= y1; idy++)
            {
                int x_rounded = std::round(x_curr);
                framebuffer.setPixel({x_rounded, idy}, color);
                x_curr += tg;         
            }
        }
    }



}