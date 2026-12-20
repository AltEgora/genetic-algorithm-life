#pragma once

#include "sim/game_of_life.hpp"

class TerminalVisualizer {
public:
    TerminalVisualizer();
    ~TerminalVisualizer();
    TerminalVisualizer(const TerminalVisualizer&) = delete;
    TerminalVisualizer& operator=(const TerminalVisualizer&) = delete;

    void draw(const Grid& grid) const;
};
