#include <chrono>
#include <iostream>
#include <optional>
#include <thread>
#include <terminal_ctrl.hpp>
#include <ctime>
#include <cstdlib>
#include "grid.hpp"
#include "snake.hpp"
#include "draw.hpp"
#include "food.hpp"

int main() {
    int size;
    std::cout << "Welcome ! \n Please choose the dimension of the board (press 1, 2 or 3): \n 1. Small (20x10) \n 2. Average (25x15) \n 3. Big (30x20) \n";
    std::cin >> size;
    
    Grid grid;

    switch(size){
        case 1: {
            grid=makeGrid(20,10);
            break;
        }
        case 2: {
            grid=makeGrid(25,15);
            break;
        }
        case 3: {
            grid=makeGrid(30,20);
            break;
        }
        default: {
            grid=makeGrid(25,15);
            break;
        }
    }
    
    //initialise le hasard
    std::srand(std::time(nullptr));
    Position start;
    start.x=10;
    start.y=5;
    Snake snake=makeSnake(start, 2);
    Position food=spawnFood(grid, snake);

    //raw permet de lire les touches sans appuyer sur entree (utile que pour linux et mac)
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    //cache le curseur --> empeche les clignotements pendant  le jeu
    terminal_ctrl::set_cursor_visibility(false);

    bool running=true;

    while(running){
        //efface l'écran + met le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(0, 0);

        draw(grid, snake, food);
        std::cout << "Score: " << snake.score << "\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

        //lit les touches sans bloquer le jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running=false;
            } else if (*key == terminal_ctrl::KeyCode::KEY_UP || *key == terminal_ctrl::KeyCode::KEY_z) {
                snake=changeDirection(snake, Direction::up);
            } else if (*key == terminal_ctrl::KeyCode::KEY_DOWN || *key == terminal_ctrl::KeyCode::KEY_s) {
                snake=changeDirection(snake, Direction::down);
            } else if (*key == terminal_ctrl::KeyCode::KEY_LEFT || *key == terminal_ctrl::KeyCode::KEY_q) {
                snake=changeDirection(snake, Direction::left);
            } else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT || *key == terminal_ctrl::KeyCode::KEY_d) {
                snake=changeDirection(snake, Direction::right);
            }
        }

        Position next=nextHeadPosition(snake);
        if(wallHere(grid, next)|| isOnSnake(snake, next)){
            running=false;
        } else{
            Position tail=snake.body.back();
            snake=moveSnake(snake);

            if(snake.body[0]==food){
                snake=growSnake(snake, tail);
                food=spawnFood(grid, snake);
            }
        }

        //vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
    std::cout << "GAME OVER \nScore : " << snake.score << "\n";
}