#include <iostream>
#include "Position.hpp"
#include "Plateau.hpp"
#include <terminal_ctrl.hpp>
#include "Direction.hpp"
#include <cstdlib>
#include <ctime>
#include <vector>
#include "Snake.hpp"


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
        std::cout << ".";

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

    int choix;

    std::cout << "Bienvenue dans le jeu du Snake !" << std::endl;
    std::cout << "Choisissez la taille du plateau :" << std::endl;
    std::cout << "1. Petit (15x15)" << std::endl;
    std::cout << "2. Moyen (20x20)" << std::endl;
    std::cout << "3. Grand (30x20)" << std::endl;

while (!(std::cin >> choix) || choix < 1 || choix > 3) {
    std::cin.clear();
    std::cin.ignore(1000, '\n');
    std::cout << "Votre choix est invalide, entrez 1, 2 ou 3 : ";
}

    Plateau plateau = {15, 15};

    if (choix == 2) {
        plateau = {20, 20};
    } else if (choix == 3) {
        plateau = {30, 20};
    }

int choixTouches;

std::cout << "Que souhaitez vous utilisez comme commandes :" << std::endl;
std::cout << "1. Fleches" << std::endl;
std::cout << "2. Lettres (ZQSD / WASD)" << std::endl;

while (!(std::cin >> choixTouches) || choixTouches < 1 || choixTouches > 2) {
    std::cin.clear();
    std::cin.ignore(1000, '\n');
    std::cout << "Choix invalide. Entrez 1 ou 2 : ";
}
    terminal_ctrl::RawModeGuard rawMode;
    srand(time(nullptr));
Position tete = {5,3};
Snake serpent = initialiserSerpent(tete, 1);
Position pomme = genererPomme(plateau, serpent.body);

afficherPlateau(plateau, tete, pomme, serpent.body);
std::cout << "Score : " << serpent.score << std::endl;
bool collisionCorps = false;

while (estMur(plateau, tete) == false && collisionCorps == false) {
    terminal_ctrl::sleep(170);

    Position ancienneQueue = serpent.body.back();
    deplacerSerpent(serpent);
    tete = serpent.body[0];

afficherPlateau(plateau, tete, pomme, serpent.body);
std::cout << "Score : " << serpent.score << std::endl;
auto touche = terminal_ctrl::get_key_non_blocking();

if (touche.has_value() && choixTouches == 1) {
        if (touche.value() == terminal_ctrl::KeyCode::KEY_UP) {
        changerDirection(serpent, Direction::Haut);

    } else if (touche.value() == terminal_ctrl::KeyCode::KEY_DOWN) {
        changerDirection(serpent, Direction::Bas);

    } else if (touche.value() == terminal_ctrl::KeyCode::KEY_RIGHT) {
        changerDirection(serpent, Direction::Droite);

    } else if (touche.value() == terminal_ctrl::KeyCode::KEY_LEFT) {
        changerDirection(serpent, Direction::Gauche);
    }
}

if (touche.has_value() && choixTouches == 2) {
if (touche.value() == terminal_ctrl::KeyCode::KEY_w ||
    touche.value() == terminal_ctrl::KeyCode::KEY_z) {
        changerDirection(serpent, Direction::Haut);

    } else if (touche.value() == terminal_ctrl::KeyCode::KEY_s) {
        changerDirection(serpent, Direction::Bas);

    } else if (touche.value() == terminal_ctrl::KeyCode::KEY_d) {
        changerDirection(serpent, Direction::Droite);

    } else if (touche.value() == terminal_ctrl::KeyCode::KEY_a ||
        touche.value() == terminal_ctrl::KeyCode::KEY_q) {
            changerDirection(serpent, Direction::Gauche);
    }
}

if(tete.x == pomme.x && tete.y == pomme.y){
    serpent.body.push_back(ancienneQueue);
    serpent.score++;
    pomme = genererPomme(plateau, serpent.body);
}
collisionCorps = collisionAvecCorps(serpent);

}
std::cout << "Ta partie est terminée " << std::endl;
std::cout << "Ton score final est de " << serpent.score << std::endl;
return 0;

}

