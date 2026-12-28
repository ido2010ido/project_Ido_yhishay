#pragma once
#include "Piece.h"
class Queen : public Piece
{
public:
    Queen(char type);
    bool canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) override;
};
