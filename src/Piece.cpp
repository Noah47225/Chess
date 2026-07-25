#include "chess/Piece.hpp"

Piece::Piece(pieceType t, Position pos, int team)
    : type(t), team(team), position(pos) {}
pieceType Piece::getType() const {
  return type;
}

std::string_view Piece::get_piece_type_string(const Piece& piece) {
  // 
  switch (piece.getType()) {
      case pieceType::Pawn:   return "Pawn";
      case pieceType::Knight: return "Knight";
      case pieceType::Bishop: return "Bishop";
      case pieceType::Rook:   return "Rook";
      case pieceType::Queen:  return "Queen";
      case pieceType::King:   return "King";
      default:                return "Unknown Piece";
  }
};

int Piece::getTeam() const { return team; }

Position Piece::getPosition() const { return position; }

void Piece::setPosition(Position pos) { position = pos; }
