#pragma once
#include "Piece.h"
class Pawn : public Piece
{
public:
    Pawn(char type);
    bool canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) override;
};
