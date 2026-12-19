#include "sim/game_of_life.hpp"

#include <cstdlib>
#include <iostream>
#include <initializer_list>
#include <utility>

using Cell = std::pair<std::size_t, std::size_t>;

Grid make_grid(std::initializer_list<Cell> cells) {
    Grid grid{};
    for (const auto& cell : cells) {
        grid[cell.first * GameOfLife::width + cell.second] = 1;
    }
    return grid;
}

void require_equal(const Grid& actual, const Grid& expected, const char* name) {
    if (actual != expected) {
        std::cerr << "Failed: " << name << '\n';
        std::exit(EXIT_FAILURE);
    }
}

int main() {
    const GameOfLife life;

    const auto block = make_grid({{10, 10}, {10, 11}, {11, 10}, {11, 11}});
    require_equal(life.step(block), block, "block");

    const auto horizontal = make_grid({{20, 19}, {20, 20}, {20, 21}});
    const auto vertical = make_grid({{19, 20}, {20, 20}, {21, 20}});
    require_equal(life.step(horizontal), vertical, "blinker horizontal");
    require_equal(life.step(vertical), horizontal, "blinker vertical");

    const auto glider = make_grid({{1, 2}, {2, 3}, {3, 1}, {3, 2}, {3, 3}});
    Grid moved = glider;
    for (int i = 0; i < 4; ++i) {
        moved = life.step(moved);
    }
    require_equal(moved, make_grid({{2, 3}, {3, 4}, {4, 2}, {4, 3}, {4, 4}}), "glider");

    const auto corner_block = make_grid({{0, 0}, {0, 1}, {1, 0}, {1, 1}});
    require_equal(life.step(corner_block), corner_block, "corner block");

    // A three-cell row at the upper edge cannot wrap around to the bottom.
    const auto top_row = make_grid({{0, 0}, {0, 1}, {0, 2}});
    require_equal(life.step(top_row), make_grid({{0, 1}, {1, 1}}), "top edge");
}
