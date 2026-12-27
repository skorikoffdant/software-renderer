#pragma once


namespace renderer{

    struct Point2D{ //Point structure
        int x = 0;
        int y = 0;
        bool operator==(const Point2D&) const = default;
    };

}