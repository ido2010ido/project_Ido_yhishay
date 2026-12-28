#pragma once
#include "Board.h"
#include "Pipe.h"

class Game
{
private:
    Board board;
    Pipe pipe;
public:
    void play();
    void playConsole();
};
