#include <iostream>
#include "Position.hpp"
#include "Plateau.hpp"
#include <terminal_ctrl.hpp>
#include "Direction.hpp"


void afficherPlateau(Plateau plateau, Position tete) {
    terminal_ctrl::clear_screen();
    for (int y = 0; y < plateau.height; y++){
    for (int x = 0; x < plateau.width; x++){
    if (y == 0 || y == plateau.height - 1 || x == 0 || x == plateau.width - 1){
        std::cout << "##";

    } else if (x == tete.x && y == tete.y) {
        std::cout << "OO";
    } else{
        std::cout << "  " ;
    }
    }
        std::cout << std::endl;
}
}

int main() { 
terminal_ctrl::RawModeGuard rawMode;
Plateau plateau = {30, 15};
Position tete = {5,3};
Direction direction = Direction::Droite;
afficherPlateau(plateau, tete);

while (tete.x < plateau.width - 1 && tete.x > 0 && tete.y < plateau.height - 1 && tete.y > 0) {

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

    afficherPlateau(plateau, tete);

auto touche = terminal_ctrl::get_key_non_blocking();
if (touche.has_value()){
    if (touche.value() == terminal_ctrl::KeyCode::KEY_UP) {
        direction = Direction::Haut;
    }else if (touche.value() == terminal_ctrl::KeyCode::KEY_DOWN){
        direction = Direction::Bas;

    }else if (touche.value() == terminal_ctrl::KeyCode::KEY_RIGHT){
        direction = Direction::Droite;

    }else if (touche.value() == terminal_ctrl::KeyCode::KEY_LEFT){
        direction = Direction::Gauche;

    }
}
}
return 0;

}

