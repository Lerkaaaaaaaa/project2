#define _HAS_STD_BYTE 0 
#include "GameController.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    GameController game;
    game.run();
    return 0;
}