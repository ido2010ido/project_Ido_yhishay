#include "King.h"
#include <cstdlib>

King::King(char type) : Piece(type) // set the king type
{
}

bool King::canMove(Board&, int fromRow, int fromCol, int toRow, int toCol) // check if the king can move
{
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    if (rowDiff == 0 && colDiff == 0)
    {
        return false;
    }
    if (rowDiff > 1 || colDiff > 1)
    {
        return false;
    }
    return clearPath();
}

bool King::clearPath() // the king has no squares in the way
{
    return true;
}
