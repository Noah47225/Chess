#include "/home/noah/Desktop/Nohan/CS/C++/chess (Copy 2)/include/src/Piece.hpp"

Piece::Piece(PieceType t, Position pos, int team)
    : type(t), team(team), position(pos) {}

PieceType Piece::getType() const { return type; }

int Piece::getTeam() const { return team; }

Position Piece::getPosition() const { return position; }

void Piece::setPosition(Position pos) { position = pos; }

std::vector<std::pair<int, int>> Piece::getPlays() {
  std::vector<std::pair<int, int>> moves;

  // White = -1, Black = +1 (adjust if your board is opposite)
  int direction = (team == 1) ? -1 : 1;

  switch (type) {
  case PieceType::King:
    moves = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1},
             {0, 1},   {1, -1}, {1, 0},  {1, 1}};
    break;

  case PieceType::Queen:
    moves = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1},
             {0, 1},   {1, -1}, {1, 0},  {1, 1}};
    break;

  case PieceType::Rook:
    moves = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    break;

  case PieceType::Bishop:
    moves = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    break;

  case PieceType::Knight:
    moves = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
             {1, -2},  {1, 2},  {2, -1},  {2, 1}};
    break;

  case PieceType::Pawn:
    moves.push_back({0, direction});

    // Double move from starting rank
    if ((team == 0 && position.x == 1) || (team == 1 && position.x == 6)) {
      moves.push_back({0, 2 * direction});
    }

    // Captures
    moves.push_back({-1, direction});
    moves.push_back({1, direction});
    break;
  };

  return moves;
}
