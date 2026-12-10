#include <iostream>
#include "Position.hpp"
#include "Plateau.hpp"

void afficherPlateau(Plateau plateau, Position tete) {
for (int y = 0; y < plateau.height; y++){
    for (int x = 0; x < plateau.width; x++){
    if (y == 0 || y == plateau.height - 1 || x == 0 || x == plateau.width - 1){
        std::cout << '#';

    } else if (x == tete.x && y == tete.y) {
        std::cout << 'O';
    } else{
        std::cout << ' ' ;
    }
    }
        std::cout << std::endl;

}
}

int main() { 
Plateau plateau = {30, 15};
Position tete = {5,3};

afficherPlateau(plateau, tete); 

tete.x +=2;
tete.y +=1;

afficherPlateau(plateau, tete); 

return 0;

}