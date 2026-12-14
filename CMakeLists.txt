cmake_minimum_required(VERSION 3.16)
project(hockey_team LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hockey_team
    src/exceptions.cpp
    src/input.cpp
    src/file_manager.cpp
    src/types.cpp
    src/date.cpp
    src/seasons.cpp
    src/player.cpp
    src/goalie.cpp
    src/field_player.cpp
    src/defender.cpp
    src/forward.cpp
    src/positions.cpp
    src/team.cpp
    src/main.cpp
)

target_include_directories(hockey_team PRIVATE src)

if(MSVC)
    target_compile_options(hockey_team PRIVATE /W4 /utf-8)
else()
    target_compile_options(hockey_team PRIVATE -Wall -Wextra -Wpedantic)
endif()
