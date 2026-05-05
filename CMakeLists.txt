cmake_minimum_required(VERSION 3.20)
project(portfolio_service_graphs CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)


# === Executable: stack_test ===
# A small program that exercises the Stack implementation.
add_executable(stack_test src/stack_test.cpp
    include/ds/directed_graph.hpp)
target_include_directories(stack_test PRIVATE include)

# Adding a new program to the compiler:
# add_executable(queue_test src/queue_test.cpp)
# target_include_directories(queue_test PRIVATE include)

add_executable(main_test src/main.cpp
    include/ds/directed_graph.hpp)
target_include_directories(main_test PRIVATE include)

# requires running: cmake -B build




# When changing CMakeLists.txt run:
# cmake -B build            --> re-runs CMakeLists.txt
# cmake --build build       --> re-compiles source files & creates executable (here stack_test)
# ./build/main_test        --> runs the executable (name must match)

# When only changing source files run:
# cmake --build build
# ./build/main_test

# Or shorthand:
# cmake --build build && ./build/main_test
