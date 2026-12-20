#pragma once

#include "sim/game_of_life.hpp"

class TerminalVisualizer {
public:
    void draw(const Grid& grid) const;
};
