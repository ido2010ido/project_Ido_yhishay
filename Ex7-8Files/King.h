    #pragma once
#include "Piece.h"
class King : public Piece
{
public:
    King(char type);
    bool canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) override;
};
