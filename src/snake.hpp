#include "position.hpp"
#include <vector>
#pragma once

enum class Direction{up, down, left, right};

struct Snake{
    std::vector<Position> body;
    Direction direction;
    int score;
};

Snake makeSnake(Position start, int size);