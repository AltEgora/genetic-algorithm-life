#pragma once

#include "ga/fitness.hpp"
#include "ga/operators.hpp"

#include <cstddef>
#include <memory>
#include <optional>
#include <random>

struct BestSolution {
    Grid initial_grid{};
    std::size_t alive_100 = 0;
    Grid grid_100{};
};

class GeneticAlgorithm {
public:
    GeneticAlgorithm(std::unique_ptr<Selection> selection,
                     std::unique_ptr<Crossover> crossover,
                     std::unique_ptr<Mutation> mutation,
                     std::unique_ptr<FitnessFunction> fitness,
                     double mutation_probability,
                     std::mt19937& rng);

    GeneticAlgorithm(const GeneticAlgorithm&) = delete;
    GeneticAlgorithm& operator=(const GeneticAlgorithm&) = delete;

    std::optional<BestSolution> run();
    std::size_t generations() const { return generations_; }

private:
    void initialize();
    bool evaluate_population();
    void next_generation();

    Population population_;
    std::unique_ptr<Selection> selection_;
    std::unique_ptr<Crossover> crossover_;
    std::unique_ptr<Mutation> mutation_;
    std::unique_ptr<FitnessFunction> fitness_;
    double mutation_probability_;
    std::mt19937& rng_;
    std::optional<BestSolution> best_;
    std::size_t generations_ = 0;
};
