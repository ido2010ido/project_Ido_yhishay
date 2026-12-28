#pragma once
#include "Piece.h"
class King : public Piece
{
private:
    bool clearPath();
public:
    King(char type);
    bool canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) override;
};
