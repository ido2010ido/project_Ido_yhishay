#include "Knight.h"
#include <cstdlib>

Knight::Knight(char type) : Piece(type) // set the knight type
{
}

bool Knight::canMove(Board&, int fromRow, int fromCol, int toRow, int toCol) // check the knight move
{
    int rows = std::abs(toRow - fromRow);
    int cols = std::abs(toCol - fromCol);
    return (rows == 2 && cols == 1) || (rows == 1 && cols == 2);
}
