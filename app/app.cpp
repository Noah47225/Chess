#include "app/app.hpp"
#include <iostream>

App::App()
    : window_(nullptr), renderer_(nullptr), running_(false) {}

bool App::init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return false;
    }

    window_ = SDL_CreateWindow(
        "Chess",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        512, 512,
        SDL_WINDOW_SHOWN
    );
    if (window_ == nullptr) {
        std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        return false;
    }

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
    if (renderer_ == nullptr) {
        std::cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
        return false;
    }

    boardRenderer_ = std::make_unique<Renderer>(renderer_);

    setupBoard();

    running_ = true;
    return true;
}

void App::setupBoard() {
    Position pos = {4, 4}; // x is lateral (horizontal), y is vertical


    std::cout << "Available moves for piece at (" << pos.x << ", " << pos.y << "):" << std::endl;
    auto piece = board_.getPiece(pos.x, pos.y);
    if (piece == nullptr) {
        std::cout << "No piece found at the requested position." << std::endl;
        return;
    }

    std::cout << "Piece type: " << Piece::get_piece_type_string(*piece) << std::endl;

    auto moves = board_.getAvailableMoves(pos.x, pos.y);
    if (moves.empty()) {
        std::cout << "No available moves." << std::endl;
    } else {
        for (const auto& move : moves) {
            std::cout << "(" << move.x << ", " << move.y << ")" << std::endl;
        }
    }

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (board_.isOccupied(i, j)) {
                auto p = board_.getPiece(i, j);
                std::cout << "Piece at (" << i << ", " << j << "): " << Piece::get_piece_type_string(*p) << std::endl;
            }
        }
    }
}

void App::run() {
    Uint32 lastTime = SDL_GetTicks();

    while (running_) {
        Uint32 currentTime = SDL_GetTicks();
        float dt = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        handleEvents();
        update(dt);
        render();
    }
}

void App::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running_ = false;
        }

        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            pendingClick_ = Position{ event.button.x, event.button.y };
        }
    }
}

void App::update(float dt) {
    (void)dt;

    if (pendingClick_.has_value()) {
        handleClick(pendingClick_->x, pendingClick_->y);
        pendingClick_.reset();
    }
}

void App::handleClick(int screenX, int screenY) {
    int boardX = screenX / SQUARE_SIZE;
    int boardY = 7 - (screenY / SQUARE_SIZE); // flip since y=0 renders at bottom

    if (boardX < 0 || boardX >= 8 || boardY < 0 || boardY >= 8) {
        return; // clicked outside the board
    }

    // Case 1: nothing selected yet -> try to select a piece
    if (!selected_.has_value()) {
        Piece* piece = board_.getPiece(boardX, boardY);
        if (piece != nullptr) {
            selected_ = Position{ boardX, boardY };
            availableMoves_ = board_.getAvailableMoves(boardX, boardY);
        }
        return;
    }

    // Case 2: clicked the same square again -> deselect
    if (selected_->x == boardX && selected_->y == boardY) {
        selected_.reset();
        availableMoves_.clear();
        return;
    }

    // Case 3: clicked a valid destination -> move
    bool isValidMove = false;
for (const auto& move : availableMoves_) {
    if (move.x == boardX && move.y == boardY) {
        isValidMove = true;
        board_.movePiece(boardX, boardY, selected_->x, selected_->y);
        break;
    }
}

if (isValidMove) {
    selected_.reset();
    availableMoves_.clear();
    return;
}
    // Case 4: clicked a different piece -> reselect
    Piece* piece = board_.getPiece(boardX, boardY);
    if (piece != nullptr) {
        selected_ = Position{ boardX, boardY };
        availableMoves_ = board_.getAvailableMoves(boardX, boardY);
    } else {
        selected_.reset();
        availableMoves_.clear();
    }
}

void App::render() {
    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);
    SDL_RenderClear(renderer_);

    boardRenderer_->draw(board_, selected_, availableMoves_);

    SDL_RenderPresent(renderer_);
}
void App::quit() {
    for (auto& [key, tex] : textures_) {
        if (tex != nullptr) {
            SDL_DestroyTexture(tex);
        }
    }
    textures_.clear();

    boardRenderer_.reset();

    if (renderer_ != nullptr) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }
    if (window_ != nullptr) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }

    SDL_Quit();
}
