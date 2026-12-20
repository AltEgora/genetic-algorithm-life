#pragma once

#include "ga/individual.hpp"

#include <cstddef>

struct FitnessResult {
    std::size_t score = 0;
    std::size_t alive_100 = 0;
    bool feasible = false;
    Grid grid_100{};
};

class FitnessFunction {
public:
    virtual ~FitnessFunction() = default;
    virtual FitnessResult evaluate(const Individual& individual) const = 0;
};

class GameOfLifeFitness final : public FitnessFunction {
public:
    FitnessResult evaluate(const Individual& individual) const override;
};
