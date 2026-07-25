#pragma once
#include <SDL2/SDL.h>
#include <unordered_map>
#include <string>
#include <memory>
#include <optional>
#include <vector>
#include "chess/Board.hpp"
#include "render/render.hpp"

class App {
public:
    App();
    bool init();
    void run();
    void quit();

private:
    void handleEvents();
    void update(float dt);
    void render();
    void setupBoard();
    void handleClick(int screenX, int screenY);

    SDL_Texture* getTexture(const std::string& key);

    SDL_Window* window_;
    SDL_Renderer* renderer_;
    bool running_;

    Board board_;
    std::unique_ptr<Renderer> boardRenderer_;

    std::unordered_map<std::string, SDL_Texture*> textures_;

    // Selection state
    std::optional<Position> selected_;
    std::vector<Position> availableMoves_;
    std::optional<Position> pendingClick_;

    static const int SQUARE_SIZE = 64;
};