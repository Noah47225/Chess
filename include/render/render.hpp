#pragma once

#include "board.hpp"

class Render {
public:
    explicit Render(const Board* board);
    ~Render();

    void update();
    void quit();

private:
    const Board* board_;
};