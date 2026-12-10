#include <iostream>
#include "Position.hpp"
#include "Plateau.hpp"

int main() { 
Plateau plateau = {30, 15};
Position tete = {5,3};

for (int y = 0; y < plateau.height; y++){
    for (int x = 0; x < plateau.width; x++){
    if (y == 0 || y == plateau.height - 1 || x == 0 || x == plateau.width - 1){
        std::cout << '#';
    } else{
        std::cout << ' ' ;
    }
    }
        std::cout << std::endl;

}
}