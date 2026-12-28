#include "Board.h"
#include "MovePath.h"
#include "Rook.h"
#include "King.h"
#include "Bishop.h"
#include "Knight.h"
#include "Queen.h"
#include "Pawn.h"

Board::Board() // set up the board
{
    whiteTurn = true;
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            board[row][col] = nullptr;
        }
    }
    board[0][0] = new Rook('r');
    board[0][1] = new Knight('n');
    board[0][2] = new Bishop('b');
    board[0][3] = new Queen('q');
    board[0][4] = new King('k');
    board[0][5] = new Bishop('b');
    board[0][6] = new Knight('n');
    board[0][7] = new Rook('r');
    board[7][0] = new Rook('R');
    board[7][1] = new Knight('N');
    board[7][2] = new Bishop('B');
    board[7][3] = new Queen('Q');
    board[7][4] = new King('K');
    board[7][5] = new Bishop('B');
    board[7][6] = new Knight('N');
    board[7][7] = new Rook('R');
    for (int col = 0; col < 8; col++)
    {
        board[1][col] = new Pawn('p');
        board[6][col] = new Pawn('P');
    }
}

Board::~Board() // delete the pieces
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            delete board[row][col];
        }
    }
}

Piece* Board::getPiece(int row, int col) // get a piece from the board
{
    if (row < 0 || row >= 8 || col < 0 || col >= 8)
    {
        return nullptr;
    }
    return board[row][col];
}

std::string Board::getBoard() // return the board as text
{
    std::string result;
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            if (board[row][col] != nullptr)
            {
                result += board[row][col]->getType();
            }
            else
            {
                result += '#';
            }
        }
    }
    if (whiteTurn)
    {
        result += '0';
    }
    else
    {
        result += '1';
    }
    return result;
}

bool Board::isCheck(bool white) // check if the king is under attack
{
    int kingRow = -1;
    int kingCol = -1;
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            if (board[row][col] != nullptr &&
                board[row][col]->getType() == (white ? 'K' : 'k'))
            {
                kingRow = row;
                kingCol = col;
            }
        }
    }
    if (kingRow < 0)
    {
        return false;
    }
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            Piece* piece = board[row][col];
            if (piece != nullptr && piece->isWhite() != white &&
                piece->canMove(*this, row, col, kingRow, kingCol))
            {
                return true;
            }
        }
    }
    return false;
}

bool Board::hasLegalMove(bool white) // check if the player can move
{
    for (int fromRow = 0; fromRow < 8; fromRow++)
    {
        for (int fromCol = 0; fromCol < 8; fromCol++)
        {
            Piece* piece = board[fromRow][fromCol];
            if (piece == nullptr || piece->isWhite() != white)
            {
                continue;
            }
            for (int toRow = 0; toRow < 8; toRow++)
            {
                for (int toCol = 0; toCol < 8; toCol++)
                {
                    if (fromRow == toRow && fromCol == toCol)
                    {
                        continue;
                    }
                    Piece* target = board[toRow][toCol];
                    if (target != nullptr && (target->isWhite() == white ||
                        target->getType() == 'K' || target->getType() == 'k'))
                    {
                        continue;
                    }
                    if (!piece->canMove(*this, fromRow, fromCol, toRow, toCol))
                    {
                        continue;
                    }
                    board[fromRow][fromCol] = nullptr;
                    board[toRow][toCol] = piece;
                    bool legal = !isCheck(white);
                    board[fromRow][fromCol] = piece;
                    board[toRow][toCol] = target;
                    if (legal)
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

int Board::move(std::string move) // move a piece and return the result
{
    if (move.length() != 4 || move[0] < 'a' || move[0] > 'h' ||
        move[2] < 'a' || move[2] > 'h' || move[1] < '1' ||
        move[1] > '8' || move[3] < '1' || move[3] > '8')
    {
        return 5;
    }
    int fromCol = move[0] - 'a';
    int fromRow = '8' - move[1];
    int toCol = move[2] - 'a';
    int toRow = '8' - move[3];
    if (fromRow == toRow && fromCol == toCol)
    {
        return 7;
    }
    Piece* piece = board[fromRow][fromCol];
    Piece* target = board[toRow][toCol];
    if (piece == nullptr || piece->isWhite() != whiteTurn)
    {
        return 2;
    }
    if (target != nullptr && target->isWhite() == whiteTurn)
    {
        return 3;
    }
    if (!piece->canMove(*this, fromRow, fromCol, toRow, toCol) ||
        (target != nullptr && (target->getType() == 'K' || target->getType() == 'k')))
    {
        return 6;
    }
    board[fromRow][fromCol] = nullptr;
    board[toRow][toCol] = piece;
    if (isCheck(whiteTurn))
    {
        board[fromRow][fromCol] = piece;
        board[toRow][toCol] = target;
        return 4;
    }
    delete target;
    whiteTurn = !whiteTurn;
    if (isCheck(whiteTurn))
    {
        if (hasLegalMove(whiteTurn))
        {
            return 1;
        }
        return 8;
    }
    return 0;
}

bool isPathClear(Board& board, int fromRow, int fromCol, int toRow, int toCol) // check the path
{
    int rowStep = 0;
    int colStep = 0;
    if (toRow > fromRow)
    {
        rowStep = 1;
    }
    else if (toRow < fromRow)
    {
        rowStep = -1;
    }
    if (toCol > fromCol)
    {
        colStep = 1;
    }
    else if (toCol < fromCol)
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
