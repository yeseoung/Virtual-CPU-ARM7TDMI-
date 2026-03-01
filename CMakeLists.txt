cmake_minimum_required(VERSION 3.10)
project(Virtual_CPU C)

include_directories(.)

# SDL2 설정 (macOS Homebrew 환경)
find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})

add_executable(CPU
    cpu.c 
    decoder.c
    execute.c
)

target_link_libraries(CPU ${SDL2_LIBRARIES})