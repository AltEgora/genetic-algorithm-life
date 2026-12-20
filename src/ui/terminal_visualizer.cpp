#include "ui/terminal_visualizer.hpp"

#include <iostream>
#include <string>

void TerminalVisualizer::draw(const Grid& grid) const {
    std::string frame = "\x1b[H";  // Move the cursor to the top left.
    for (std::size_t row = 0; row < GameOfLife::height; ++row) {
        if (row > 0) {
            frame += "\r\n";
        }
        for (std::size_t col = 0; col < GameOfLife::width; ++col) {
            frame += grid[row * GameOfLife::width + col] ? "Х" : "-";
        }
    }
    std::cout << frame << std::flush;
}
