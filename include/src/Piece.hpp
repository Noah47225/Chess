#pragma once

#include "Position.hpp"
#include <stdexcept>
#include <string>
#include <vector>

#define THROW_ERROR(msg)                                                       \
  throw std::runtime_error(std::string(msg) + " (" + __FILE__ + ":" +          \
                           std::to_string(__LINE__) + ")")

enum class PieceType { King, Queen, Rook, Bishop, Knight, Pawn };

class Piece {
private:
  const PieceType type;
  const int team;
  Position position;

public:
  Piece(PieceType t, Position pos, int team);

  PieceType getType() const;
  int getTeam() const;
  Position getPosition() const;
  void setPosition(Position pos);
  std::vector<std::pair<int, int>> getPlays();
};