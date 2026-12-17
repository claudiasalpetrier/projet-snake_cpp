#pragma once

#include <vector>
#include "Position.hpp"
#include "Direction.hpp"

struct Snake {
    std::vector<Position> body;
    Direction direction;
    int score;
};

Snake initialiserSerpent(Position tete, int taille);

void deplacerSerpent(Snake & serpent);

void changerDirection(Snake & serpent, Direction nouvelleDirection);

bool collisionAvecCorps(Snake const & serpent);