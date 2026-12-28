#pragma once
class Board;
class Piece
{
private:
    char type;
public:
    Piece(char type);
    virtual ~Piece();
    char getType();
    bool isWhite();
    virtual bool canMove(Board& board, int fromRow, int fromCol, int toRow, int toCol) = 0;
};
