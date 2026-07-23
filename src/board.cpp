#include "/home/noah/Desktop/Nohan/CS/C++/chess (Copy 2)/include/src/board.hpp"

Board::Board() {
  for (int i = 0; i < 8; ++i) {
    for (int j = 0; j < 8; ++j) {
      squares[i][j] = nullptr;
    }
  }

  // BLACK BACK ROW
  squares[0][0] = new Piece(PieceType::Rook, {0, 0}, 0);
  squares[0][1] = new Piece(PieceType::Knight, {0, 1}, 0);
  squares[0][2] = new Piece(PieceType::Bishop, {0, 2}, 0);
  squares[0][3] = new Piece(PieceType::Queen, {0, 3}, 0);
  squares[0][4] = new Piece(PieceType::King, {0, 4}, 0);
  squares[0][5] = new Piece(PieceType::Bishop, {0, 5}, 0);
  squares[0][6] = new Piece(PieceType::Knight, {0, 6}, 0);
  squares[0][7] = new Piece(PieceType::Rook, {0, 7}, 0);

  // BLACK PAWNS
  for (int i = 0; i < 8; i++) {
    squares[1][i] = new Piece(PieceType::Pawn, {1, i}, 0);
  }
  // WHITE PAWNS
  for (int i = 0; i < 8; i++) {
    squares[6][i] = new Piece(PieceType::Pawn, {6, i}, 1);
  }

  // WHITE BACK ROW
  squares[7][0] = new Piece(PieceType::Rook, {7, 0}, 1);
  squares[7][1] = new Piece(PieceType::Knight, {7, 1}, 1);
  squares[7][2] = new Piece(PieceType::Bishop, {7, 2}, 1);
  squares[7][3] = new Piece(PieceType::Queen, {7, 3}, 1);
  squares[7][4] = new Piece(PieceType::King, {7, 4}, 1);
  squares[7][5] = new Piece(PieceType::Bishop, {7, 5}, 1);
  squares[7][6] = new Piece(PieceType::Knight, {7, 6}, 1);
  squares[7][7] = new Piece(PieceType::Rook, {7, 7}, 1);
}

Piece *Board::getPiece(int x, int y) const { return squares[x][y]; }

bool Board::isOccupied(int x, int y) const { return squares[x][y] != nullptr; }
bool Board::movePiece(int newX, int newY, int oldX, int oldY) {
  if (squares[oldX][oldY] == nullptr) {
    THROW_ERROR("Invalid move");
    return false;
  }
  if (squares[newX][newY] != nullptr) {
    takenPieces.push_back(squares[newX][newY]);
  }

  squares[newX][newY] = squares[oldX][oldY];
  squares[oldX][oldY] = nullptr;
  squares[newX][newY]->setPosition({newX, newY});

  return true;
}
std::vector<std::pair<int, int>> Board::movesOfPiece(int x, int y) const {
  if (squares[x][y] == nullptr) {
    THROW_ERROR("**Invalid move Square empty***:  ");
    return {};
  }
  std::vector<std::pair<int, int>> validMoves;

  Piece *movingPiece = squares[x][y];

  for (const auto &move : movingPiece->getPlays()) {
    int endingX = x + move.first;
    int endingY = y + move.second;

    if (endingX < 0 || endingX >= 8 || endingY < 0 || endingY >= 8) {
      continue;
    }

    Piece *target = squares[endingX][endingY];

    // Empty square
    if (target == nullptr) {
      validMoves.push_back({endingX, endingY});
    }
    // Enemy piece
    else if (target->getTeam() != movingPiece->getTeam()) {
      validMoves.push_back({endingX, endingY});
    }
  }

  return validMoves;
}
