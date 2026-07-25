#include "render/render.hpp"

const int SQUARE_SIZE = 64;
const int BOARD_SIZE  = 8;

Renderer::Renderer(SDL_Renderer* renderer)
    : renderer_(renderer) {}

void Renderer::draw(const Board& board,
                     const std::optional<Position>& selected,
                     const std::vector<Position>& availableMoves) {
    drawSquares(selected, availableMoves);
    drawPieces(board);
}

void Renderer::drawSquares(const std::optional<Position>& selected,
                            const std::vector<Position>& availableMoves) {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            bool isLight = (x + y) % 2 == 0;
            bool isSelected = selected.has_value() && selected->x == x && selected->y == y;

            bool isMove = false;
            for (const auto& move : availableMoves) {
                if (move.x == x && move.y == y) {
                    isMove = true;
                    break;
                }
            }

            if (isSelected) {
                SDL_SetRenderDrawColor(renderer_, 106, 168, 79, 255);   // green highlight
            } else if (isMove) {
                SDL_SetRenderDrawColor(renderer_, 246, 246, 105, 255);  // yellow highlight
            } else if (isLight) {
                SDL_SetRenderDrawColor(renderer_, 240, 217, 181, 255);
            } else {
                SDL_SetRenderDrawColor(renderer_, 181, 136, 99, 255);
            }

            SDL_Rect square;
            square.x = x * SQUARE_SIZE;
            square.y = (BOARD_SIZE - 1 - y) * SQUARE_SIZE;
            square.w = SQUARE_SIZE;
            square.h = SQUARE_SIZE;

            SDL_RenderFillRect(renderer_, &square);
        }
    }
}

void Renderer::drawPieces(const Board& board) {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            const Piece* piece = board.getPiece(x, y);
            if (piece == nullptr) {
                continue;
            }
            drawPiece(x, y, piece);
        }
    }
}

void Renderer::drawPiece(int x, int y, const Piece* piece) {
    int cx = x * SQUARE_SIZE + SQUARE_SIZE / 2;
    int cy = (BOARD_SIZE - 1 - y) * SQUARE_SIZE + SQUARE_SIZE / 2;
    int radius = SQUARE_SIZE / 3;

    if (piece->getTeam() == 0) {
        SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);
    } else {
        SDL_SetRenderDrawColor(renderer_, 40, 40, 40, 255);
    }

    for (int dy = -radius; dy <= radius; dy++) {
        for (int dx = -radius; dx <= radius; dx++) {
            if (dx * dx + dy * dy <= radius * radius) {
                SDL_RenderDrawPoint(renderer_, cx + dx, cy + dy);
            }
        }
    }
}