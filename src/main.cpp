#include "ga/genetic_algorithm.hpp"
#include "io/config_io.hpp"

#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {
struct Options {
    unsigned series = 0;
    unsigned run = 0;
    std::uint32_t seed = 0;
};

unsigned long long parse_number(const std::string& text, const char* name) {
    if (text.empty() || text[0] == '-') {
        throw std::invalid_argument(std::string("invalid ") + name);
    }
    std::size_t consumed = 0;
    unsigned long long value = 0;
    try {
        value = std::stoull(text, &consumed, 10);
    } catch (const std::exception&) {
        throw std::invalid_argument(std::string("invalid ") + name);
    }
    if (consumed != text.size()) {
        throw std::invalid_argument(std::string("invalid ") + name);
    }
    return value;
}

Options parse_options(int argc, char* argv[]) {
    Options options;
    bool has_series = false;
    bool has_run = false;
    bool has_seed = false;
    for (int i = 1; i < argc; i += 2) {
        if (i + 1 >= argc) {
            throw std::invalid_argument("expected a value after " + std::string(argv[i]));
        }
        const std::string name = argv[i];
        const auto value = parse_number(argv[i + 1], name.c_str());
        if (name == "--series" && !has_series && value <= 9) {
            options.series = static_cast<unsigned>(value);
            has_series = true;
        } else if (name == "--run" && !has_run && value >= 1 && value <= 10) {
            options.run = static_cast<unsigned>(value);
            has_run = true;
        } else if (name == "--seed" && !has_seed && value <= UINT32_MAX) {
            options.seed = static_cast<std::uint32_t>(value);
            has_seed = true;
        } else {
            throw std::invalid_argument("unknown, duplicate or out-of-range option: " + name);
        }
    }
    if (!has_series || !has_run || !has_seed) {
        throw std::invalid_argument("usage: genetic_algorithm_life --series 0..9 --run 1..10 --seed 0..4294967295");
    }
    return options;
}
}

int main(int argc, char* argv[]) {
    try {
        const Options options = parse_options(argc, argv);
        const double probability = 0.0004 * std::pow(1.5, static_cast<int>(options.series));
        std::mt19937 rng(options.seed);
        GeneticAlgorithm algorithm(
            std::make_unique<RandomSelection>(),
            std::make_unique<OnePointCrossover>(),
            std::make_unique<BitFlipMutation>(),
            std::make_unique<GameOfLifeFitness>(), probability, rng);

        const std::clock_t started = std::clock();
        const auto best = algorithm.run();
        const std::clock_t finished = std::clock();
        if (started == static_cast<std::clock_t>(-1) ||
            finished == static_cast<std::clock_t>(-1)) {
            throw std::runtime_error("CPU time measurement failed");
        }
        const double cpu_time_ms = 1000.0 * static_cast<double>(finished - started) / CLOCKS_PER_SEC;

        if (best) {
            const std::string prefix = "series_" + std::to_string(options.series) +
                "_run_" + std::to_string(options.run) + "_sol";
            write_grid(prefix + ".txt", best->initial_grid);
            write_grid(prefix + "_after100.txt", best->grid_100);
        }

        std::cout << options.series << ',' << options.run << ',' << options.seed << ','
                  << std::setprecision(12) << probability << ',' << std::fixed
                  << std::setprecision(3) << cpu_time_ms << ',';
        if (best) {
            std::cout << best->alive_100;
        }
        std::cout << ',' << (best ? "ok" : "no_feasible_solution") << '\n';
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
