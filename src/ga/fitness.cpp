#include "ga/fitness.hpp"

#include "sim/game_of_life.hpp"

#include <algorithm>

FitnessResult GameOfLifeFitness::evaluate(const Individual& individual) const {
    const GameOfLife life;
    Grid grid = individual.genome;
    for (int step = 0; step < 100; ++step) {
        grid = life.step(grid);
    }
    const std::size_t alive = static_cast<std::size_t>(
        std::count(grid.begin(), grid.end(), std::uint8_t{1}));
    const bool feasible = alive > 0 && life.step(grid) != grid;
    return {feasible ? alive : 2501 + alive, alive, feasible, grid};
}
