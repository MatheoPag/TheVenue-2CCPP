# Minimum CMake version: 3.16 ships with every recent Linux/macOS/Windows toolchain
cmake_minimum_required(VERSION 3.16)

# The project name and the language we use (CXX = C++)
project(Venue CXX)

# Every file of the module is written in C++17 — no extensions, no older dialect
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# One executable, built from these source files (headers are found by #include)
add_executable(Venue
    src/main.cpp
    src/App.cpp
    src/Data.cpp
    src/Room.cpp
    src/Booking.cpp
    src/Event.cpp
    src/Concert.cpp
    src/Play.cpp
    src/Screening.cpp
    src/Utils.cpp
)

# Warnings are part of the build: a project that builds with warnings is not finished
target_compile_options(Venue PRIVATE -Wall -Wextra)
