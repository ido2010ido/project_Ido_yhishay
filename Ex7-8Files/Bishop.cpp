#include "Bishop.h"
#include "MovePath.h"
#include <cstdlib>

Bishop::Bishop(char type) : Piece(type) // set the bishop type
{
}

bool Bishop::canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) // check the bishop move
{
    int rows = std::abs(toRow - fromRow);
    int cols = std::abs(toCol - fromCol);
    return rows != 0 && rows == cols &&
        isPathClear(board, fromRow, fromCol, toRow, toCol);
}
