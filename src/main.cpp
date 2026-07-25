#include "chess/Board.hpp"
#include <iostream>


int main() {
  Board board;


  Position pos = {4, 4}; // x is lateral (horizontal), y is vertical
  board.placePiece(pieceType::Queen, pos.x, pos.y, 0);

  std::cout << "Available moves for piece at (" << pos.x << ", " << pos.y << "):" << std::endl;
  auto piece = board.getPiece(pos.x, pos.y);
  if (piece == nullptr) {
    std::cout << "No piece found at the requested position." << std::endl;
    return 1;
  }

  std::cout << "Piece type: " << Piece::get_piece_type_string(*piece) << std::endl;

  auto moves = board.getAvailableMoves(pos.x, pos.y);
  if (moves.empty()) {
    std::cout << "No available moves." << std::endl;
  } else {
    for (const auto& move : moves) {
      std::cout << "(" << move.x << ", " << move.y << ")" << std::endl;
    }
  }
  for(int i = 0; i < 8; ++i) {
    for(int j = 0; j < 8; ++j) {
      if(board.isOccupied(i, j)) {
        auto piece = board.getPiece(i, j);
        std::cout << "Piece at (" << i << ", " << j << "): " << Piece::get_piece_type_string(*piece) << std::endl;
      }
    }
  }
  return 0;
}