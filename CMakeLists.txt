cmake_minimum_required(VERSION 3.16)
project(parallel_search LANGUAGES CXX)

set(THREADS_PREFER_PTHREAD_FLAG TRUE)
find_package(Threads REQUIRED)

add_library(parallel_search STATIC
        parallel_search.cpp
        parallel_search.h
)
target_compile_features(parallel_search PUBLIC cxx_std_14)
target_include_directories(parallel_search PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(parallel_search PRIVATE Threads::Threads)

add_executable(tests
        tests.cpp
        sequential.cpp
)
target_link_libraries(tests PRIVATE parallel_search)

add_executable(benchmark
        benchmark.cpp
        sequential.cpp
)
target_link_libraries(benchmark PRIVATE parallel_search)
