#include "ga/genetic_algorithm.hpp"

#include <stdexcept>
#include <utility>

GeneticAlgorithm::GeneticAlgorithm(std::unique_ptr<Selection> selection,
                                   std::unique_ptr<Crossover> crossover,
                                   std::unique_ptr<Mutation> mutation,
                                   std::unique_ptr<FitnessFunction> fitness,
                                   double mutation_probability,
                                   std::mt19937& rng)
    : selection_(std::move(selection)), crossover_(std::move(crossover)),
      mutation_(std::move(mutation)), fitness_(std::move(fitness)),
      mutation_probability_(mutation_probability), rng_(rng) {
    if (!selection_ || !crossover_ || !mutation_ || !fitness_) {
        throw std::invalid_argument("genetic algorithm requires all operators and fitness");
    }
    if (mutation_probability < 0.0 || mutation_probability > 1.0) {
        throw std::invalid_argument("mutation probability must be between 0 and 1");
    }
}

void GeneticAlgorithm::initialize() {
    population_.clear();
    population_.reserve(100);
    std::bernoulli_distribution alive(0.75);
    for (std::size_t i = 0; i < 100; ++i) {
        Individual individual;
        for (auto& bit : individual.genome) {
            bit = static_cast<std::uint8_t>(alive(rng_));
        }
        population_.push_back(std::move(individual));
    }
}

bool GeneticAlgorithm::evaluate_population() {
    bool improved = false;
    for (const Individual& individual : population_) {
        const FitnessResult result = fitness_->evaluate(individual);
        if (result.feasible && (!best_ || result.alive_100 < best_->alive_100)) {
            best_ = BestSolution{individual.genome, result.alive_100, result.grid_100};
            improved = true;
        }
    }
    return improved;
}

void GeneticAlgorithm::next_generation() {
    Population next;
    next.reserve(population_.size());
    std::bernoulli_distribution do_crossover(0.8);
    while (next.size() < population_.size()) {
        const Individual& first = population_[selection_->select(population_, rng_)];
        const Individual& second = population_[selection_->select(population_, rng_)];
        std::pair<Individual, Individual> children = do_crossover(rng_)
            ? crossover_->cross(first, second, rng_)
            : std::make_pair(first, second);
        mutation_->mutate(children.first, mutation_probability_, rng_);
        mutation_->mutate(children.second, mutation_probability_, rng_);
        next.push_back(std::move(children.first));
        if (next.size() < population_.size()) {
            next.push_back(std::move(children.second));
        }
    }
    population_ = std::move(next);
}

std::optional<BestSolution> GeneticAlgorithm::run() {
    best_.reset();
    generations_ = 0;
    initialize();
    evaluate_population();
    std::size_t without_improvement = 0;
    while (without_improvement < 50) {
        next_generation();
        ++generations_;
        without_improvement = evaluate_population() ? 0 : without_improvement + 1;
    }
    return best_;
}
