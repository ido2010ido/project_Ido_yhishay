#include "Piece.h"

Piece::Piece(char type) // set the piece type
{
    this->type = type;
}

Piece::~Piece() // destructor of the piece
{
}

char Piece::getType() // return the piece type
{
    return this->type;
}

bool Piece::isWhite() // check if the piece is white
{
    return this->type >= 'A' && this->type <= 'Z';
}
