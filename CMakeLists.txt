cmake_minimum_required(VERSION 3.10)
project(project)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wformat=2
#                     -Wfloat-equal -Wconversion -Wno-unused-parameter
#                     -DCMAKE_BUILD_TYPE=Release -DNDEBUG -03)

add_compile_options(-DCMAKE_BUILD_TYPE=Release -DNDEBUG)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/benchmark.cpp
)

set(BUILD_TESTING OFF CACHE BOOL "Disable building tests for dependencies")
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "Disable benchmark's own tests")

add_subdirectory(benchmark)
add_subdirectory(gperftools)

target_include_directories(${PROJECT_NAME} PRIVATE gperftools/src/)

target_link_libraries(${PROJECT_NAME} PRIVATE tcmalloc profiler benchmark::benchmark)

install(TARGETS ${PROJECT_NAME} DESTINATION build)
