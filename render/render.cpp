#include "render/render.hpp"

// Constructs the renderer using the provided board state.
// The board is referenced but not owned by this class.
Render::Render(const Board* board)
    : board_(board) {}


// Releases any resources owned by the renderer.
// Does not destroy the associated Board or Piece objects.
Render::~Render() {}


// Synchronizes the rendered state with the current board state.
// Intended to be called after each completed move.
void Render::update() {
}


// Performs renderer shutdown and releases any remaining resources.
// Must be called before application termination if explicit cleanup is required.
void Render::quit() {
}