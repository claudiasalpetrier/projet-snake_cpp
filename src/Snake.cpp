#include "Snake.hpp"

Snake initialiserSerpent(Position tete, int taille) {
    Snake serpent;
    serpent.direction = Direction::Droite;
    serpent.score = 0;

    for (int i = 0; i < taille; i++) {
        Position position = {tete.x - i, tete.y};
        serpent.body.push_back(position);
    }

    return serpent;
}

void deplacerSerpent(Snake & serpent)
{
    Position tete = serpent.body[0];

    if (serpent.direction == Direction::Droite) {
        tete.x++;
    } else if (serpent.direction == Direction::Gauche) {
        tete.x--;
    } else if (serpent.direction == Direction::Haut) {
        tete.y--;
    } else if (serpent.direction == Direction::Bas) {
        tete.y++;
    }

    for (int i = serpent.body.size() - 1; i > 0; i--) {
        serpent.body[i] = serpent.body[i - 1];
    }

    serpent.body[0] = tete;
}

void changerDirection(Snake & serpent, Direction nouvelleDirection)
{
    if (serpent.body.size() > 1) {
        if (serpent.direction == Direction::Droite && nouvelleDirection == Direction::Gauche) {
            return;
        }

        if (serpent.direction == Direction::Gauche && nouvelleDirection == Direction::Droite) {
            return;
        }

        if (serpent.direction == Direction::Haut && nouvelleDirection == Direction::Bas) {
            return;
        }

        if (serpent.direction == Direction::Bas && nouvelleDirection == Direction::Haut) {
            return;
        }
    }

    serpent.direction = nouvelleDirection;
}

bool collisionAvecCorps(Snake const & serpent)
{
    Position tete = serpent.body[0];

    for (int i = 1; i < serpent.body.size(); i++) {
        if (tete.x == serpent.body[i].x &&
            tete.y == serpent.body[i].y) {
            return true;
        }
    }

    return false;
}