#pragma once

#include "Position.hpp"
#include <stdexcept>
#include <string>
#include <vector>

#define THROW_ERROR(msg)                                                       \
  throw std::runtime_error(std::string(msg) + " (" + __FILE__ + ":" +          \
                           std::to_string(__LINE__) + ")")

enum class pieceType { King, Queen, Rook, Bishop, Knight, Pawn };

class Piece {
private:
  const pieceType type;
  const int team;
  Position position;

public:
  Piece(pieceType t, Position pos, int team);

  pieceType getType() const;
  int getTeam() const;
  Position getPosition() const;
  void setPosition(Position pos);
  static std::string_view get_piece_type_string(const Piece& piece);
};