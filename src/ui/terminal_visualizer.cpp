#include "ui/terminal_visualizer.hpp"

#include <iostream>
#include <string>
#include <stdexcept>

#include <sys/ioctl.h>
#include <unistd.h>

TerminalVisualizer::TerminalVisualizer() {
    if (!isatty(STDOUT_FILENO)) {
        throw std::runtime_error("Run life_visualizer in an interactive terminal.");
    }
    std::cout << "\x1b[?1049h\x1b[2J\x1b[H" << std::flush;
}

TerminalVisualizer::~TerminalVisualizer() {
    std::cout << "\x1b[?1049l" << std::flush;
}

void TerminalVisualizer::draw(const Grid& grid) const {
    // A field larger than the visible terminal would scroll during each redraw.
    winsize size{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 &&
        size.ws_row && size.ws_col &&
        (size.ws_row < GameOfLife::height || size.ws_col < GameOfLife::width)) {
        throw std::runtime_error("Terminal too small: need 50 columns and 50 rows. "
                                 "Enlarge the window or reduce the font size and run again.");
    }

    std::string frame;
    for (std::size_t row = 0; row < GameOfLife::height; ++row) {
        frame += "\x1b[" + std::to_string(row + 1) + ";1H";
        for (std::size_t col = 0; col < GameOfLife::width; ++col) {
            frame += grid[row * GameOfLife::width + col] ? "Х" : "-";
        }
    }
    std::cout << frame << std::flush;
}
