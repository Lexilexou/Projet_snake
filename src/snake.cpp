#include <chrono>
#include <iostream>
#include <thread>
#include <terminal_ctrl.hpp>

int snake(terminal_ctrl::KeyCode key, int x, int y) {
    switch(key){
        case(terminal_ctrl::KeyCode::KEY_UP): y+=1;
        case(terminal_ctrl::KeyCode::KEY_DOWN): y-=1;
        case(terminal_ctrl::KeyCode::KEY_LEFT): x-=1;
        case(terminal_ctrl::KeyCode::KEY_RIGHT): x+=1;
        default: break;
    }
}