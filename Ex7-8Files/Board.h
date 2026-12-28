#pragma once
#include <string>
#include "Piece.h"

class Board
{
private:
    Piece* board[8][8];
    bool whiteTurn;
    bool isCheck(bool white);
    bool hasLegalMove(bool white);
    Board(const Board&);
    Board& operator=(const Board&);
public:
    Board();
    ~Board();
    int move(std::string move);
    std::string getBoard();
    Piece* getPiece(int row, int col);
};
