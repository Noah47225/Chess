#pragma once

#include <vector>
#include "chess/Position.hpp"
using MoveLine = std::vector<Position>;
using MoveData = std::vector<MoveLine>;

extern const MoveData QueenMoves;
extern const MoveData RookMoves;
extern const MoveData BishopMoves;
extern const MoveData KnightMoves;
extern const MoveData KingMoves;
extern const MoveData BlackPawnMoves;
extern const MoveData WhitePawnMoves;
extern const MoveData WhitePawnCaptures;