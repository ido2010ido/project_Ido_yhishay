#include "Game.h"
#include <iostream>
#include <string>

void Game::play() // run the game
{
    if (!pipe.connect())
    {
        std::cerr << "Start the graphics first" << std::endl;
        return;
    }
    std::string boardText = board.getBoard();
    if (!pipe.sendMessageToGraphics(boardText.c_str()))
    {
        pipe.close();
        return;
    }
    std::string move = pipe.getMessageFromGraphics();
    while (move != "quit" && move != "")
    {
        int code = board.move(move);
        char result[2];
        result[0] = '0' + code;
        result[1] = '\0';
        if (!pipe.sendMessageToGraphics(result))
        {
            break;
        }
        std::cout << code << std::endl;
        move = pipe.getMessageFromGraphics();
    }
    pipe.close();
}

void Game::playConsole() // read moves from the console
{
    std::string move;
    while (std::cin >> move && move != "quit")
    {
        std::cout << board.move(move) << std::endl;
    }
}
