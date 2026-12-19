#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

using Grid = std::array<std::uint8_t, 2500>;

class GameOfLife {
public:
    static constexpr std::size_t width = 50;
    static constexpr std::size_t height = 50;

    Grid step(const Grid& grid) const;
};
