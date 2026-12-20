cmake_minimum_required(VERSION 3.16)
project(genetic_algorithm_life LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(life_core
    src/sim/game_of_life.cpp
    src/ga/operators.cpp
    src/ga/fitness.cpp
    src/ga/genetic_algorithm.cpp
    src/io/config_io.cpp
)
target_include_directories(life_core PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_executable(genetic_algorithm_life src/main.cpp)
target_link_libraries(genetic_algorithm_life PRIVATE life_core)

add_executable(life_visualizer src/visualize_main.cpp src/ui/terminal_visualizer.cpp)
target_link_libraries(life_visualizer PRIVATE life_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(life_tests tests/game_of_life_test.cpp)
    target_link_libraries(life_tests PRIVATE life_core)
    add_test(NAME life_tests COMMAND life_tests)

    add_executable(ga_tests tests/genetic_algorithm_test.cpp)
    target_link_libraries(ga_tests PRIVATE life_core)
    add_test(NAME ga_tests COMMAND ga_tests)

    add_executable(io_tests tests/config_io_test.cpp)
    target_link_libraries(io_tests PRIVATE life_core)
    add_test(NAME io_tests COMMAND io_tests)
endif()
