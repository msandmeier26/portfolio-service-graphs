cmake_minimum_required(VERSION 3.20)
project(service_template CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 17)

find_package(Drogon CONFIG REQUIRED)

add_executable(service
    src/main.cpp
)

target_include_directories(service PRIVATE include)
target_link_libraries(service PRIVATE Drogon::Drogon)
