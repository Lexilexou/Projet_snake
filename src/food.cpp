#include "food.hpp"
#include <cstdlib>

Position spawnFood(Grid grid, Snake snake){
    //liste de toutes les cases libres
    std::vector<Position> freeCells;

    for(int j=0; j<grid.height; j++){
        for(int i=0; i<grid.width; i++){
            Position pos;
            pos.x=i;
            pos.y=j;

            if(!wallHere(grid, pos) && !isOnSnake(snake, pos)){
                freeCells.push_back(pos);
            }
        }
    }

    //si plus aucune case libre, on renvoie une position en dehors du plateau
    if(freeCells.size()==0){
        Position none;
        none.x=-1;
        none.y=-1;
        return none;
    }

    //permet de choisir une case au hasard parmi les libres
    int index=std::rand() % freeCells.size();
    return freeCells[index];
}