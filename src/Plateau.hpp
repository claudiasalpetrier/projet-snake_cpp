#pragma once
#include "Position.hpp"

struct Plateau {
    int width;
    int height;
};

inline bool estMur(Plateau plateau, Position position)
{
    return position.x <= 0 ||
           position.x >= plateau.width - 1 ||
           position.y <= 0 ||
           position.y >= plateau.height - 1;
}
