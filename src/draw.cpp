#include "draw.hpp"
#include <iostream>

//return true s'il y a une partie du corps du snake sur la case pos (tete exclue)
bool isBody(Snake snake, Position pos){
    for(int i=1; i<snake.body.size(); i++){
        if(snake.body[i]==pos){
            return true;
        }
    }
    return false;
}

void draw(Grid grid, Snake snake, Position food){
    for(int j=0; j<grid.height; j++){
        for(int i=0; i<grid.width; i++){
            Position pos;
            pos.x=i;
            pos.y=j;

            if(wallHere(grid, pos)){
                std::cout << '~';
            } else if(pos == snake.body[0]){
                std::cout << 'A';
            } else if(isBody(snake, pos)){
                std::cout << 'a';
            } else if(pos==food){
                std::cout << '*';
            } else {
                std::cout << ' ';
            }
        }
        std::cout << '\n';
    }
}