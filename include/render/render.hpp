#pragma once
#include <SDL2/SDL.h>
#include <optional>
#include <vector>
#include "chess/Board.hpp"

class Renderer {
public:
    Renderer(SDL_Renderer* renderer);

    void draw(const Board& board,
              const std::optional<Position>& selected,
              const std::vector<Position>& availableMoves);

private:
    SDL_Renderer* renderer_;

    void drawSquares(const std::optional<Position>& selected,
                      const std::vector<Position>& availableMoves);
    void drawPieces(const Board& board);
    void drawPiece(int x, int y, const Piece* piece);
};