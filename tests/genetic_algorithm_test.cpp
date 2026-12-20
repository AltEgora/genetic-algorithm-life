#include "ga/genetic_algorithm.hpp"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>

void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "Failed: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

class ConstantFitness final : public FitnessFunction {
public:
    explicit ConstantFitness(bool feasible) : feasible_(feasible) {}

    FitnessResult evaluate(const Individual&) const override {
        return {feasible_ ? 7u : 2508u, 7, feasible_, {}};
    }

private:
    bool feasible_;
};

std::unique_ptr<GeneticAlgorithm> make_algorithm(bool feasible, std::mt19937& rng) {
    return std::make_unique<GeneticAlgorithm>(
        std::make_unique<RandomSelection>(),
        std::make_unique<OnePointCrossover>(),
        std::make_unique<BitFlipMutation>(),
        std::make_unique<ConstantFitness>(feasible), 0.0004, rng);
}

int main() {
    GameOfLifeFitness fitness;
    Individual empty;
    const auto empty_result = fitness.evaluate(empty);
    require(!empty_result.feasible && empty_result.score == 2501, "empty field penalty");

    Individual block;
    block.genome[10 * 50 + 10] = 1;
    block.genome[10 * 50 + 11] = 1;
    block.genome[11 * 50 + 10] = 1;
    block.genome[11 * 50 + 11] = 1;
    const auto block_result = fitness.evaluate(block);
    require(!block_result.feasible && block_result.alive_100 == 4 &&
            block_result.score == 2505, "stationary field penalty");

    Individual blinker;
    blinker.genome[20 * 50 + 19] = 1;
    blinker.genome[20 * 50 + 20] = 1;
    blinker.genome[20 * 50 + 21] = 1;
    const auto blinker_result = fitness.evaluate(blinker);
    require(blinker_result.feasible && blinker_result.score == 3 &&
            blinker_result.grid_100 == blinker.genome, "oscillator is feasible");

    std::mt19937 rng(123);
    Population population(100);
    RandomSelection selection;
    require(selection.select(population, rng) < 100, "selection index");
    Individual ones;
    ones.genome.fill(1);
    OnePointCrossover crossover;
    const auto children = crossover.cross(empty, ones, rng);
    require(children.first.genome.front() == 0 && children.first.genome.back() == 1 &&
            children.second.genome.front() == 1 && children.second.genome.back() == 0,
            "one-point crossover");
    BitFlipMutation mutation;
    mutation.mutate(empty, 1.0, rng);
    require(empty.genome == ones.genome, "bit-flip mutation");

    std::mt19937 run_rng(42);
    auto algorithm = make_algorithm(true, run_rng);
    const auto best = algorithm->run();
    require(best && best->alive_100 == 7 && algorithm->generations() == 50,
            "best solution retained for 50 generations");

    std::mt19937 repeat_rng(42);
    auto repeat = make_algorithm(true, repeat_rng);
    const auto repeated_best = repeat->run();
    require(repeated_best && repeated_best->initial_grid == best->initial_grid,
            "same seed reproduces the best genome");

    std::mt19937 no_solution_rng(42);
    auto no_solution = make_algorithm(false, no_solution_rng);
    require(!no_solution->run() && no_solution->generations() == 50,
            "stop with no feasible solution");

    try {
        GeneticAlgorithm invalid(nullptr, std::make_unique<OnePointCrossover>(),
            std::make_unique<BitFlipMutation>(), std::make_unique<ConstantFitness>(true),
            0.0004, rng);
        require(false, "null operator rejected");
    } catch (const std::invalid_argument&) {
    }
}
