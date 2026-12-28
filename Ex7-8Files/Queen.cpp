#include "Queen.h"
#include "MovePath.h"
#include <cstdlib>

Queen::Queen(char type) : Piece(type) // set the queen type
{
}

bool Queen::canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) // check the queen move
{
    int rows = std::abs(toRow - fromRow);
    int cols = std::abs(toCol - fromCol);
    if ((rows == 0 && cols == 0) || (rows != 0 && cols != 0 && rows != cols))
    {
        return false;
    }
    return isPathClear(board, fromRow, fromCol, toRow, toCol);
}
