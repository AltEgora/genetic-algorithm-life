#include "io/config_io.hpp"
#include "ui/terminal_visualizer.hpp"

#include <chrono>
#include <csignal>
#include <exception>
#include <iostream>
#include <string_view>
#include <thread>

namespace {
volatile std::sig_atomic_t interrupted = 0;

void stop_animation(int) {
    interrupted = 1;
}
}

int main(int argc, char* argv[]) {
    if (argc != 3 || std::string_view(argv[1]) != "--input") {
        std::cerr << "Usage: life_visualizer --input <path_to_sol.txt>\n";
        return 1;
    }

    try {
        Grid grid = read_grid(argv[2]);
        const GameOfLife life;
        std::signal(SIGINT, stop_animation);
        const TerminalVisualizer visualizer;
        visualizer.draw(grid);
        auto deadline = std::chrono::steady_clock::now();
        for (int step = 1; step <= 100 && !interrupted; ++step) {
            grid = life.step(grid);
            deadline += std::chrono::milliseconds(500);
            std::this_thread::sleep_until(deadline);
            visualizer.draw(grid);
        }
        if (!interrupted) {
            std::this_thread::sleep_until(deadline + std::chrono::milliseconds(500));
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
