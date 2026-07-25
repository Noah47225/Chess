# Chess Engine

A C++ chess engine implementation featuring a complete board representation, move generation, and piece management system.

## Features

- **Complete Board State**: 8x8 chess board with full piece placement and movement tracking
- **Piece Management**: Support for all standard chess pieces (King, Queen, Rook, Bishop, Knight, Pawn)
- **Move Generation**: Calculates legal moves for each piece type based on chess rules
- **Team Support**: Distinguishes between two teams (black and white)
- **Captured Pieces Tracking**: Maintains a record of captured pieces
- **Position Validation**: Ensures moves and placements stay within board boundaries

## Project Structure

```
.
├── include/chess/          # Header files
│   ├── Board.hpp          # Board state and operations
│   ├── Piece.hpp          # Piece representation and properties
│   ├── Position.hpp       # Position coordinate system
│   └── moveData.hpp       # Move definitions for each piece type
├── src/                    # Implementation files
│   ├── main.cpp           # Entry point and example usage
│   ├── board.cpp          # Board implementation
│   ├── Piece.cpp          # Piece implementation
│   └── moveData.cpp       # Move data implementation
├── render/                 # Rendering system (in development)
│   ├── render.cpp
│   └── render.hpp
└── CMakeLists.txt         # Build configuration
```

## Building

### Prerequisites
- C++20 compatible compiler
- CMake 3.16 or higher

### Build Instructions

```bash
cmake -B build
cmake --build build
```

The executable will be created in the project root as `chess`.

## Usage

### Basic Example

```cpp
#include "chess/Board.hpp"

int main() {
    // Create a new board with standard starting position
    Board board;
    
    // Place a piece at position (4, 4)
    board.placePiece(pieceType::Queen, 4, 4, 0);
    
    // Get available moves for the piece
    auto moves = board.getAvailableMoves(4, 4);
    
    // Move a piece from (oldX, oldY) to (newX, newY)
    board.movePiece(newX, newY, oldX, oldY);
    
    return 0;
}
```

### API Overview

#### Board Class

| Method | Description |
|--------|-------------|
| `getPiece(x, y)` | Get the piece at position (x, y); returns nullptr if empty |
| `isOccupied(x, y)` | Check if a square is occupied |
| `placePiece(type, x, y, team)` | Place a new piece on the board |
| `movePiece(newX, newY, oldX, oldY)` | Move a piece from one position to another |
| `getAvailableMoves(x, y)` | Get all legal moves for the piece at (x, y) |
| `setPiece(x, y)` | Clear a square on the board |
| `clearBoard()` | Remove all pieces from the board |

#### Piece Class

| Method | Description |
|--------|-------------|
| `getType()` | Get the piece type (King, Queen, Rook, Bishop, Knight, Pawn) |
| `getTeam()` | Get the team (0 for black, 1 for white) |
| `getPosition()` | Get the current position |
| `setPosition(pos)` | Update the piece's position |

## Coordinate System

- **X-axis (horizontal)**: 0-7 (left to right)
- **Y-axis (vertical)**: 0-7 (top to bottom)
- Format: `(x, y)` where x is lateral and y is vertical

## Piece Types

```cpp
enum class pieceType {
    King,
    Queen,
    Rook,
    Bishop,
    Knight,
    Pawn
};
```

## Teams

- **Team 0**: Black pieces
- **Team 1**: White pieces

## Development

### Current State

- Core board and piece infrastructure ✓
- Move generation for all piece types ✓
- Board state management ✓
- Rendering system (in development)

### Future Features
-GUI using SDL2
- Check and checkmate detection
- Turn management
- Game state persistence
- Full chess rules implementation (en passant, castling, promotion, etc.)
- Visual rendering and UI

## Error Handling

The project uses custom error handling with the `THROW_ERROR` macro that includes file and line information for debugging.

```cpp
#define THROW_ERROR(msg) \
  throw std::runtime_error(std::string(msg) + " (" + __FILE__ + ":" + \
                           std::to_string(__LINE__) + ")")
```

