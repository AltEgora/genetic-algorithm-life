#pragma once

#include "sim/game_of_life.hpp"

#include <string>

Grid read_grid(const std::string& path);
void write_grid(const std::string& path, const Grid& grid);
