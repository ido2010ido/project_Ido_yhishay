#pragma once
#include "Piece.h"
class Rook : public Piece
{
private:
    bool clearPath(Board& board, int fromRow, int fromCol, int toRow, int toCol);
public:
    Rook(char type);
    bool canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) override;
};
