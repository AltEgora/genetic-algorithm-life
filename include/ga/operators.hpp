#pragma once

#include "ga/population.hpp"

#include <cstddef>
#include <random>
#include <utility>

class Selection {
public:
    virtual ~Selection() = default;
    virtual std::size_t select(const Population& population, std::mt19937& rng) const = 0;
};

class Crossover {
public:
    virtual ~Crossover() = default;
    virtual std::pair<Individual, Individual> cross(
        const Individual& first, const Individual& second, std::mt19937& rng) const = 0;
};

class Mutation {
public:
    virtual ~Mutation() = default;
    virtual void mutate(Individual& individual, double probability, std::mt19937& rng) const = 0;
};

class RandomSelection final : public Selection {
public:
    std::size_t select(const Population& population, std::mt19937& rng) const override;
};

class OnePointCrossover final : public Crossover {
public:
    std::pair<Individual, Individual> cross(
        const Individual& first, const Individual& second, std::mt19937& rng) const override;
};

class BitFlipMutation final : public Mutation {
public:
    void mutate(Individual& individual, double probability, std::mt19937& rng) const override;
};
