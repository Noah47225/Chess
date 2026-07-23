#pragma once

#include "Piece.hpp"
#include <utility>
#include <vector>

class Board {
private:
  Piece *squares[8][8];
  std::vector<Piece *> takenPieces;

public:
  Board();

  Piece *getPiece(int x, int y) const;

  bool isOccupied(int x, int y) const;

  bool movePiece(int newX, int newY, int oldX, int oldY);

  std::vector<std::pair<int, int>> movesOfPiece(int x, int y) const;
};