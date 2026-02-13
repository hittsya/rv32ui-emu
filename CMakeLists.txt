cmake_minimum_required(VERSION 3.30.0)
project(riscv_emu)

set(CMAKE_CXX_STANDARD 20)
include(cmake/FetchCPM.cmake)
include(cmake/FetchSpdlog.cmake)

add_executable(riscv_emu
    src/main.cpp
    src/CPU.h++
    src/CPU.c++
    src/Memory.c++
    src/Memory.h++
    src/VirtualMachine.h++
    src/VirtualMachine.c++
    src/Opcodes.h++
    README.md
)

target_link_libraries(riscv_emu
        PRIVATE
            spdlog::spdlog
)
