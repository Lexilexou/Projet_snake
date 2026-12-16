#include "grid.hpp"

Grid makeGrid(int width, int height){
    Grid grid;
    grid.width = width;
    grid.height = height;

    //faux=pas de mur (on met un espace), vrai=mur (on met un 'o')
    for(int i=00; i<width; i++){
        std::vector<bool> line; //liste vide pour chaque colonne (pour stocker les vrai/faux)
        
        for(int j=0; j<height; j++){
            bool wall=false;
            
            if(i==0 || i==width-1 || j==0 || j==height-1){
                wall=true;
            }

            line.push_back(wall);
        }

        grid.walls.push_back(line);
    }

    return grid;
}

bool wallHere(Grid grid, Position pos){
    if (pos.x < 0 || pos.x > grid.width-1 || pos.y < 0 || pos.y > grid.height-1) {
        return true;
    }
    
    return grid.walls[pos.x][pos.y];
}