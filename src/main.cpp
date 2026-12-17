#include "grid.hpp"
#include "snake.hpp"
#include "draw.hpp"

int main() {
    Grid grid=makeGrid(20,10);
    Position start;
    start.x=3;
    start.y=7;
    Snake snake=makeSnake(start, 2);
    draw(grid,snake);
    //return 0;
}