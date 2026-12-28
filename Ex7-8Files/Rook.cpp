#include "Rook.h"
#include "Board.h"

Rook::Rook(char type) : Piece(type) // set the rook type
{
}

bool Rook::canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) // check if the rook can move
{
    if (fromRow == toRow && fromCol == toCol)
    {
        return false;
    }
    if (fromRow != toRow && fromCol != toCol)
    {
        return false;
    }
    return clearPath(board, fromRow, fromCol, toRow, toCol);
}

bool Rook::clearPath(Board& board, int fromRow, int fromCol, int toRow, int toCol) // check if the path is clear
{
    int rowStep = 0;
    int colStep = 0;
    if (toRow > fromRow)
    {
        rowStep = 1;
    }
    if (toRow < fromRow)
    {
        rowStep = -1;
    }
    if (toCol > fromCol)
    {
        colStep = 1;
    }
    if (toCol < fromCol)
    {
        colStep = -1;
    }
    int row = fromRow + rowStep;
    int col = fromCol + colStep;
    while (row != toRow || col != toCol)
    {
        if (board.getPiece(row, col) != nullptr)
        {
            return false;
        }
        row += rowStep;
        col += colStep;
    }
    return true;
}
