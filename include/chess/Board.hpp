#pragma once

#include "chess/Piece.hpp"
#include "chess/Position.hpp"
#include <utility>
#include <vector>

class Board {
private:
  Piece *squares[8][8];
  std::vector<Piece *> takenPieces;

public:
  Board();
  ~Board();

  // Coordinates are passed as (x, y), with x horizontal and y vertical.
  Piece *getPiece(int x, int y) const; // x is lateral coordinate, y is vertical coordinate  
  bool isOccupied(int x, int y) const;
  
  bool movePiece(int newX, int newY, int oldX, int oldY);

  std::vector<std::pair<int, int>> movesOfPiece(int x, int y) const;
  bool isCheck();
  bool isCheckMate();
  
  std::vector<Position> getAvailableMoves(int x, int y) const;
  void setPiece(int x, int y);
  void clearBoard();
  void placePiece(pieceType type, int x, int y, int team);
};