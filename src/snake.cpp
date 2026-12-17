#include "snake.hpp"

Snake makeSnake(Position start, int size){
    //initialisation des parametres
    Snake snake;
    snake.direction=Direction::right;
    snake.score=0;

    for(int i=0; i<size; i++){
        Position segment;
        segment.x=start.x-i;
        segment.y=start.y;
        snake.body.push_back(segment);
    }
    return snake;
}