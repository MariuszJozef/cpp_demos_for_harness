cmake_minimum_required(VERSION 3.16...3.31)
project(linux_aarch64_armhf_riscv64 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Match harness convention: output binaries to $(OUT_DIR)/bin/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(Threads REQUIRED)

add_executable(main)

target_sources(main PRIVATE
    src/main.cpp
    src/epoll_reactor.cpp
    src/glibc_diag.cpp
    include/diag/glibc_diag.hpp
    include/linux_io/epoll_reactor.hpp
    include/linux_io/fd_guard.hpp
)

target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(main PRIVATE
    Threads::Threads
)

# Export dynamic symbols so glibc's backtrace_symbols() prints function names
target_link_options(main PRIVATE
    -rdynamic
)
