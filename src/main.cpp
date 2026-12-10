#include <iostream>
#include "Position.hpp"
#include "Plateau.hpp"
#include <terminal_ctrl.hpp>
#include "Direction.hpp"
#include <cstdlib>
#include <ctime>
#include <vector>


void afficherPlateau(Plateau plateau, Position tete, Position pomme, std::vector<Position> serpent) {
    terminal_ctrl::clear_screen();
    for (int y = 0; y < plateau.height; y++){
    for (int x = 0; x < plateau.width; x++){
    bool estCorps = false;

    for (int i = 1; i < serpent.size(); i++) {
    if (x == serpent[i].x && y == serpent[i].y) {
        estCorps = true;
    }
}
    if (y == 0 || y == plateau.height - 1 || x == 0 || x == plateau.width - 1){
        std::cout << "#";

    } else if (x == tete.x && y == tete.y) {
        std::cout << "O";

    } else if (estCorps == true) {
    std::cout << "o";

    } else if (x == pomme.x && y == pomme.y){ 
        std::cout << "A";

    }else{
        std::cout << " " ;
    }
    }
        std::cout << std::endl;
}
}

Position genererPomme(Plateau plateau, std::vector<Position> serpent){
    Position pomme; 
    bool pommeSurSerpent;
    
 do {
        pommeSurSerpent = false;

        pomme.x = rand() % (plateau.width - 2) + 1;
        pomme.y = rand() % (plateau.height - 2) + 1;

        for (int i = 0; i < serpent.size(); i++) {
            if (pomme.x == serpent[i].x && pomme.y == serpent[i].y) {
                pommeSurSerpent = true;
            }
        }

    } while (pommeSurSerpent == true);

    return pomme;
}

int main() { 
terminal_ctrl::RawModeGuard rawMode;
srand(time(nullptr));

Plateau plateau = {30, 15};
Position tete = {5,3};
std::vector<Position> serpent; //vecteur qui stocke le nombres de pommes mangé
serpent.push_back(tete);
Position pomme = genererPomme(plateau, serpent);
Direction direction = Direction::Droite;

afficherPlateau(plateau, tete, pomme, serpent);
bool collisionCorps = false;

while (tete.x < plateau.width - 1 && tete.x > 0 && tete.y < plateau.height - 1 && tete.y > 0 && collisionCorps == false) {

    terminal_ctrl::sleep(170);

    if (direction == Direction::Droite){
        tete.x++;
    }else if (direction == Direction::Gauche){
        tete.x--;
    }else if (direction == Direction::Haut){
        tete.y--;
    }else if (direction == Direction::Bas){
        tete.y++;
    }

    Position ancienneQueue = serpent.back();
for (int i = serpent.size() - 1; i > 0; i--) { //c vraiment dur ça
    serpent[i] = serpent[i - 1];
}
serpent[0] = tete;

afficherPlateau(plateau, tete, pomme, serpent);

auto touche = terminal_ctrl::get_key_non_blocking();
if (touche.has_value()){
    if (touche.value() == terminal_ctrl::KeyCode::KEY_UP && (direction != Direction::Bas || serpent.size() == 1)) {
        direction = Direction::Haut;
    }else if (touche.value() == terminal_ctrl::KeyCode::KEY_DOWN && (direction != Direction::Haut || serpent.size() == 1)){
        direction = Direction::Bas;

    }else if (touche.value() == terminal_ctrl::KeyCode::KEY_RIGHT && (direction != Direction::Gauche || serpent.size() == 1)){
        direction = Direction::Droite;

    }else if (touche.value() == terminal_ctrl::KeyCode::KEY_LEFT && (direction != Direction::Droite || serpent.size() == 1)){
        direction = Direction::Gauche;

    }
}
if(tete.x == pomme.x && tete.y == pomme.y){
    serpent.push_back(ancienneQueue);
    pomme = genererPomme(plateau, serpent);
}
for (int i = 1; i < serpent.size(); i++) {
    if (tete.x == serpent[i].x && tete.y == serpent[i].y) {
        collisionCorps = true;
    }
}

}
return 0;

}

