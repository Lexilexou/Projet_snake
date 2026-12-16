#pragma once

struct Position {
    int x=0;
    int y=0;

    //compare deux positions entre elles
    bool operator==(Position const &other) const{
        return x == other.x && y == other.y;
    }
};