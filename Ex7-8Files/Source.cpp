#include "Game.h"
#include <string>

int main(int argc, char* argv[]) // start the game
{
    Game game;
    if (argc > 1 && std::string(argv[1]) == "--console")
    {
        game.playConsole();
    }
    else
    {
        game.play();
    }
    return 0;
}
