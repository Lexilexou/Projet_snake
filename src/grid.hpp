#include <vector>
#include "position.hpp"
#pragma once

struct Grid {
    int width=0;
    int height=0;
    std::vector<std::vector<bool>> walls; //true s'il y a un mur sur la case concernée
};

//crée la grille
Grid makeGrid(int width, int height);

//vérifie la présence d'un mur
bool wallHere(Grid grid, Position pos);