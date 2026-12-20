#include "io/config_io.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "Failed: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

int main() {
    const std::string path = "config_io_test.txt";
    Grid grid{};
    grid[0] = 1;
    grid[49] = 1;
    grid[2499] = 1;
    write_grid(path, grid);
    require(read_grid(path) == grid, "UTF-8 grid round trip");

    {
        std::ofstream output(path, std::ios::binary);
        output << "X\n";
    }
    try {
        read_grid(path);
        require(false, "reject invalid symbol");
    } catch (const std::runtime_error&) {
    }
    std::remove(path.c_str());
}
