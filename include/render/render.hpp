#pragma once

#include "chess/Board.hpp"

class Render {
public:
    explicit Render(const Board* board);
    ~Render();

    void update();
    void quit();

private:
    const Board* board_;
};