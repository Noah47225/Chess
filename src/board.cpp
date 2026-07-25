#include "chess/Board.hpp"
#include "chess/moveData.hpp"
#include "chess/Position.hpp"
#include <iostream>

Board::Board() {
  for (int i = 0; i < 8; ++i) {
    for (int j = 0; j < 8; ++j) {
      squares[i][j] = nullptr;
    }
  }

  // BLACK BACK ROW
  squares[0][0] = new Piece(pieceType::Rook, {0, 0}, 0);
  squares[1][0] = new Piece(pieceType::Knight, {1, 0}, 0);
  squares[2][0] = new Piece(pieceType::Bishop, {2, 0}, 0);
  squares[3][0] = new Piece(pieceType::Queen, {3, 0}, 0);
  squares[4][0] = new Piece(pieceType::King, {4, 0}, 0);
  squares[5][0] = new Piece(pieceType::Bishop, {5, 0}, 0);
  squares[6][0] = new Piece(pieceType::Knight, {6, 0}, 0);
  squares[7][0] = new Piece(pieceType::Rook, {7, 0}, 0);

  // BLACK PAWNS
  for (int i = 0; i < 8; i++) {
    squares[i][1] = new Piece(pieceType::Pawn, {i, 1}, 0);
  }
  // WHITE PAWNS
  for (int i = 0; i < 8; i++) {
    squares[i][6] = new Piece(pieceType::Pawn, {i, 6}, 1);
  }

  // WHITE BACK ROW
  squares[0][7] = new Piece(pieceType::Rook, {0, 7}, 1);
  squares[1][7] = new Piece(pieceType::Knight, {1, 7}, 1);
  squares[2][7] = new Piece(pieceType::Bishop, {2, 7}, 1);
  squares[3][7] = new Piece(pieceType::Queen, {3, 7}, 1);
  squares[4][7] = new Piece(pieceType::King, {4, 7}, 1);
  squares[5][7] = new Piece(pieceType::Bishop, {5, 7}, 1);
  squares[6][7] = new Piece(pieceType::Knight, {6, 7}, 1);
  squares[7][7] = new Piece(pieceType::Rook, {7, 7}, 1);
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

Board::~Board() {
  clearBoard();
}

void Board::clearBoard() {
  for (int x = 0; x < 8; ++x) {
    for (int y = 0; y < 8; ++y) {
      delete squares[x][y];
      squares[x][y] = nullptr;
    }
  }

  for (Piece* piece : takenPieces) {
    delete piece;
  }
  takenPieces.clear();
}

void Board::placePiece(pieceType type, int x, int y, int team) {
  if (x < 0 || x >= 8 || y < 0 || y >= 8) {
    THROW_ERROR("Invalid position");
  }

  delete squares[x][y];
  squares[x][y] = new Piece(type, {x, y}, team);
}

void Board::setPiece(int x, int y) {
  if (x < 0 || x >= 8 || y < 0 || y >= 8) {
    THROW_ERROR("Invalid position");
  }
  delete squares[x][y];
  squares[x][y] = nullptr;
}

std::vector<Position> Board::getAvailableMoves(int x, int y) const {
    Piece* piece = getPiece(x, y);
    if (piece == nullptr) {
        return {};
    }

    MoveData moveData;
    pieceType type = piece->getType();

    switch (type) {
        case pieceType::Queen:  moveData = QueenMoves;  break;
        case pieceType::Rook:   moveData = RookMoves;   break;
        case pieceType::Bishop: moveData = BishopMoves; break;
        case pieceType::Knight: moveData = KnightMoves; break;
        case pieceType::King:   moveData = KingMoves;   break;
        case pieceType::Pawn:
            moveData = (piece->getTeam() == 0) ? WhitePawnMoves : BlackPawnMoves;
            break;
        default:
            return {};
    }

    int team = piece->getTeam();
    std::vector<Position> availableMoves;

    for (const auto& moveLine : moveData) {
        for (const auto& move : moveLine) {
            int newX = x + move.x;
            int newY = y + move.y;

            if (!(newX >= 0 && newX < 8 && newY >= 0 && newY < 8)) {
                break;
            }

            Piece* targetPiece = getPiece(newX, newY);

            if (targetPiece == nullptr) {
                availableMoves.push_back({newX, newY});
                continue;
            }

            if (targetPiece->getTeam() == team) {
                break;
            } else {
                availableMoves.push_back({newX, newY});
                break;
            }
        }
    }

    return availableMoves;
}

  
