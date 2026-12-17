# projet-snake_cpp

## Lancement du jeu
J'ai réalisé et testé mon projet sur macOS avec VS Code et la librairie terminal_ctrl

Pour lancer le jeu

```
cmake -S . -B build
cmake --build build
./build/snake
```

## Organisation du projet
J'ai commencé par l'affichage du plateau puis le déplacement du serpent avant de rajouter les pommes et les collisions

Au début j'avais mis la plupart de mon code dans le main.cpp puis j'ai séparé les fonctions liées au serpent dans Snake.cpp et Snake.hpp

J'ai utilisé un vector pour le corps du serpent car sa taille change pendant la partie

J'ai gardé les menus, l'affichage et la génération des pommes dans le main.cpp

## Amélioration
J'ai choisi de faire les commandes personnalisables car je trouvais ça intéressant de laisser le joueur choisir comment il souhaite jouer

En plus des flèches et de WASD j'ai rajouté ZQSD car je trouvais ça plus pratique pour les claviers AZERTY

## Difficultés rencontrées
Une de mes difficultés était de séparer mon code dans plusieurs fichiers, j'ai eu plusieurs erreurs de compilation notamment avec les déclarations de mes fonctions

J'ai aussi eu un problème avec le score qui restait à 0 car j'avais oublié de l'incrémenter

Pour mon amélioration j'ai dû chercher dans les fichiers de terminal_ctrl pour trouver le nom des touches, certaines ne fonctionnaient pas au début car il me manquait des instructions dans mes conditions

J'ai fait plusieurs tests au fur et à mesure pour repérer et corriger mes erreurs

## Bilan
Ce qui m'a pris du temps était surtout la gestion du corps du serpent, les collisions et l'organisation de mon code
