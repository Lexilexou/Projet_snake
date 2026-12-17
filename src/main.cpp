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
    //initialise le hasard
    std::srand(std::time(nullptr));
    Grid grid=makeGrid(20,10);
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
    std::cout << "GAME OVER \n Score : " << snake.score << "\n";
}