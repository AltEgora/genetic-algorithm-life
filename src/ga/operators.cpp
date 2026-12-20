#include "ga/operators.hpp"

#include <stdexcept>

std::size_t RandomSelection::select(const Population& population, std::mt19937& rng) const {
    if (population.empty()) {
        throw std::invalid_argument("cannot select from an empty population");
    }
    std::uniform_int_distribution<std::size_t> distribution(0, population.size() - 1);
    return distribution(rng);
}

std::pair<Individual, Individual> OnePointCrossover::cross(
    const Individual& first, const Individual& second, std::mt19937& rng) const {
    std::uniform_int_distribution<std::size_t> distribution(1, first.genome.size() - 1);
    const std::size_t cut = distribution(rng);
    Individual child1 = first;
    Individual child2 = second;
    for (std::size_t index = cut; index < first.genome.size(); ++index) {
        child1.genome[index] = second.genome[index];
        child2.genome[index] = first.genome[index];
    }
    return {child1, child2};
}

void BitFlipMutation::mutate(Individual& individual, double probability, std::mt19937& rng) const {
    if (probability < 0.0 || probability > 1.0) {
        throw std::invalid_argument("mutation probability must be between 0 and 1");
    }
    std::bernoulli_distribution flip(probability);
    for (auto& bit : individual.genome) {
        if (flip(rng)) {
            bit = static_cast<std::uint8_t>(1 - bit);
        }
    }
}
