#include <chrono>
#include <iostream>
#include <optional>
#include <thread>
#include <terminal_ctrl.hpp>
#include "grid.hpp"
#include "snake.hpp"
#include "draw.hpp"

int main() {
    Grid grid=makeGrid(20,10);
    Position start;
    start.x=3;
    start.y=7;
    Snake snake=makeSnake(start, 2);
    draw(grid, snake);

    //raw permet de lire les touches sans appuyer sur entree (utile que pour linux et mac)
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    //cache le curseur --> empeche les clignotements pendant  le jeu
    terminal_ctrl::set_cursor_visibility(false);

    bool running=true;

    while(running){
        //efface l'écran + met le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Appuyez sur Echap pour quitter\n";

        //lit les touches sans bloquer le jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running=false;
            }
        }

        Position next=nextHeadPosition(snake);
        if(wallHere(grid, next)){
            running=false;
        } else{
            snake=moveSnake(snake);
        }

        //vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}