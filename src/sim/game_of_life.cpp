#include "sim/game_of_life.hpp"

Grid GameOfLife::step(const Grid& grid) const {
    Grid next{};
    for (std::size_t row = 0; row < height; ++row) {
        for (std::size_t col = 0; col < width; ++col) {
            int neighbors = 0;
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) {
                        continue;
                    }
                    const int r = static_cast<int>(row) + dr;
                    const int c = static_cast<int>(col) + dc;
                    if (r >= 0 && r < static_cast<int>(height) &&
                        c >= 0 && c < static_cast<int>(width)) {
                        neighbors += grid[static_cast<std::size_t>(r) * width +
                                          static_cast<std::size_t>(c)];
                    }
                }
            }
            const std::size_t index = row * width + col;
            next[index] = (neighbors == 3 || (grid[index] == 1 && neighbors == 2)) ? 1 : 0;
        }
    }
    return next;
}
