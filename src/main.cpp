#include "app/app.hpp"

int main() {
    App app;

    if (!app.init()) {
        return 1;
    }

    app.run();
    app.quit();

    return 0;
}