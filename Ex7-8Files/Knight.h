#pragma once
#include "Piece.h"
class Knight : public Piece
{
public:
    Knight(char type);
    bool canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) override;
};
