cmake_minimum_required(VERSION 3.20)

project(portfolio_service_graphs CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)

# === Native executables ===

# Adding a new program to the compiler:
# add_executable(queue_test src/queue_test.cpp)
# target_include_directories(queue_test PRIVATE include)

if(NOT EMSCRIPTEN)
    add_executable(main_test src/main.cpp
        include/ds/directed_graph.hpp)
    target_include_directories(main_test PRIVATE include)
endif()

# === WASM target (only when building with emcmake) ===
# This block is skipped entirely during normal native builds.
# To build WASM:
#   emcmake cmake -B build-wasm
#   cmake --build build-wasm
# Outputs: build-wasm/graph_service.js and build-wasm/graph_service.wasm

if(EMSCRIPTEN)
    add_executable(graph_service src/bindings.cpp)
    target_include_directories(graph_service PRIVATE include)

    set_target_properties(graph_service PROPERTIES
        OUTPUT_NAME "graph_service"
        SUFFIX ".js"
    )

    target_link_options(graph_service PRIVATE
        --bind
        "-sMODULARIZE=1"
        "-sEXPORT_ES6=1"
        "-sEXPORT_NAME=createGraphServiceModule"
        "-sALLOW_MEMORY_GROWTH=1"
    )
endif()


# === Workflow notes ===
#
# Native (your normal workflow):
#   cmake -B build              --> re-runs CMakeLists.txt
#   cmake --build build         --> compiles
#   ./build/main_test           --> runs
#
# Or shorthand:
#   cmake --build build && ./build/main_test
#
# WASM (only when shipping to frontend):
#   emcmake cmake -B build-wasm
#   cmake --build build-wasm
#   --> produces build-wasm/graph_service.js + .wasm