#pragma once
#include "Piece.h"
class Bishop : public Piece
{
public:
    Bishop(char type);
    bool canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) override;
};
