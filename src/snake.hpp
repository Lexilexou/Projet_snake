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

Position nextHeadPosition(Snake makeSnake);
Snake moveSnake(Snake snake);
Snake changeDirection(Snake snake, Direction newDirection);
bool isOnSnake(Snake snake, Position pos);
Snake growSnake(Snake snake, Position oldTail);