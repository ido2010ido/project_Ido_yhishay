#include "Pawn.h"
#include "Board.h"
#include <cstdlib>

Pawn::Pawn(char type) : Piece(type) // set the pawn type
{
}

bool Pawn::canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) // check the pawn move
{
    int direction = isWhite() ? -1 : 1;
    int startRow = isWhite() ? 6 : 1;
    int rows = toRow - fromRow;
    int cols = std::abs(toCol - fromCol);
    Piece* target = board.getPiece(toRow, toCol);
    if (cols == 0 && target == nullptr)
    {
        if (rows == direction)
        {
            return true;
        }
        if (fromRow == startRow && rows == 2 * direction)
        {
            return board.getPiece(fromRow + direction, fromCol) == nullptr;
        }
    }
    return cols == 1 && rows == direction && target != nullptr && target->isWhite() != isWhite();
}
