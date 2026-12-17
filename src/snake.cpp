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

Position nextHeadPosition(Snake snake){
    Position next=snake.body[0];

    if(snake.direction==Direction::up){
        next.y=next.y-1;
    } else if(snake.direction==Direction::down){
        next.y=next.y+1;
    } else if(snake.direction==Direction::left){
        next.x=next.x-1;
    } else if(snake.direction==Direction::right){
        next.x=next.x+1;
    }
    return next;
}

Snake moveSnake(Snake snake){
    Position next=nextHeadPosition(snake);

    for(int i=snake.body.size()-1; i>=1; i--){
        snake.body[i]=snake.body[i-1];
    }
    snake.body[0]=next;
    return snake;
}

Snake changeDirection(Snake snake, Direction newDirection){
    //nous permet d'interdire le demi tour
    if(newDirection==Direction::up && snake.direction==Direction::down){
        return snake;
    }
    if(newDirection==Direction::down && snake.direction==Direction::up){
        return snake;
    }
    if(newDirection==Direction::left && snake.direction==Direction::right){
        return snake;
    }
    if(newDirection==Direction::right && snake.direction==Direction::left){
        return snake;
    }

    snake.direction=newDirection;
    return snake;
}

bool isOnSnake(Snake snake, Position pos){
    for(int i=0; i<snake.body.size(); i++){
        if(snake.body[i]==pos){
            return true;
        }
    }
    return false;
}

Snake growSnake(Snake snake, Position tail){
    snake.body.push_back(tail);
    snake.score=snake.score+1;
    return snake;
}