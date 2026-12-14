#pragma once

struct Position {
    int x=0;
    int y=0;

    //compare la position 
    bool operator==(Position const &other) const{
        return x == other.x && y == other.y;
    }
};