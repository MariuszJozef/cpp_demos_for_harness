cmake_minimum_required(VERSION 3.16...3.31)
project(linux_musl_vs_glibc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Match harness convention: output binaries to $(OUT_DIR)/bin/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(Threads REQUIRED)

add_executable(main)

target_sources(main PRIVATE
    src/main.cpp
    src/platform_info.cpp
    src/thread_pool.cpp
    include/sys/platform_info.hpp
    include/worker/thread_pool.hpp
)

target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(main PRIVATE
    Threads::Threads
)
