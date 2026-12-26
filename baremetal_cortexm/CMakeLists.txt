cmake_minimum_required(VERSION 3.16...3.31)
project(baremetal_cortexm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Match harness convention: output binaries to $(OUT_DIR)/bin/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(main)

target_sources(main PRIVATE
    src/main.cpp
    src/startup.cpp
    src/system_state.cpp
    include/app/scheduler.hpp
    include/app/system_state.hpp
    include/hal/critical_section.hpp
    include/hal/gpio.hpp
    include/hal/register.hpp
    include/hal/systick.hpp
)

target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Bare-metal C++ compiler flags (no OS runtime, no heap exceptions/RTTI, no thread-safe static locks)
target_compile_options(main PRIVATE
    -ffreestanding
    -fno-exceptions
    -fno-rtti
    -fno-threadsafe-statics
    -fdata-sections
    -ffunction-sections
)

include(CheckLinkerFlag)
check_linker_flag(CXX "-Wl,--no-warn-rwx-segments" HAS_NO_WARN_RWX)

# Use custom vector table (src/startup.cpp) and memory map (linker.ld) instead of Newlib crt0.o
target_link_options(main PRIVATE
    -nostartfiles
    -Wl,--gc-sections
    -Wl,-z,norelro
    $<$<BOOL:${HAS_NO_WARN_RWX}>:-Wl,--no-warn-rwx-segments>
    -T${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
)

# Re-link automatically if linker.ld is modified
set_target_properties(main PROPERTIES
    LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
)

# Optional: also generate raw .bin firmware image alongside the ELF executable
find_program(OBJCOPY_BIN arm-none-eabi-objcopy llvm-objcopy)
if(OBJCOPY_BIN)
    add_custom_command(TARGET main POST_BUILD
        COMMAND ${OBJCOPY_BIN} -O binary $<TARGET_FILE:main> ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/main.bin
        COMMENT "Generating raw binary image main.bin"
    )
endif()
