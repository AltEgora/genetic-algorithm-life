#include "io/config_io.hpp"

#include <fstream>
#include <stdexcept>
#include <string>

namespace {
constexpr const char* alive_symbol = "Х"; // Cyrillic capital Kha, encoded as UTF-8.
}

Grid read_grid(const std::string& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("cannot open configuration: " + path);
    }

    Grid grid{};
    std::string line;
    for (std::size_t row = 0; row < GameOfLife::height; ++row) {
        if (!std::getline(input, line)) {
            throw std::runtime_error("configuration has too few rows: " + path);
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::size_t position = 0;
        for (std::size_t col = 0; col < GameOfLife::width; ++col) {
            if (position < line.size() && line[position] == '-') {
                grid[row * GameOfLife::width + col] = 0;
                ++position;
            } else if (line.compare(position, 2, alive_symbol) == 0) {
                grid[row * GameOfLife::width + col] = 1;
                position += 2;
            } else {
                throw std::runtime_error("invalid cell in configuration: " + path);
            }
        }
        if (position != line.size()) {
            throw std::runtime_error("configuration row has extra cells: " + path);
        }
    }
    if (std::getline(input, line)) {
        throw std::runtime_error("configuration has too many rows: " + path);
    }
    if (!input.eof() && input.bad()) {
        throw std::runtime_error("failed to read configuration: " + path);
    }
    return grid;
}

void write_grid(const std::string& path, const Grid& grid) {
    std::ofstream output(path, std::ios::binary);
    if (!output) {
        throw std::runtime_error("cannot create configuration: " + path);
    }
    for (std::size_t row = 0; row < GameOfLife::height; ++row) {
        for (std::size_t col = 0; col < GameOfLife::width; ++col) {
            const auto cell = grid[row * GameOfLife::width + col];
            if (cell > 1) {
                throw std::runtime_error("invalid cell value in configuration: " + path);
            }
            output << (cell == 1 ? alive_symbol : "-");
        }
        output << '\n';
    }
    output.close();
    if (!output) {
        throw std::runtime_error("failed to write configuration: " + path);
    }
}
