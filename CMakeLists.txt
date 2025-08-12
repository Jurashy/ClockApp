cmake_minimum_required(VERSION 3.10)
project(ClockApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

file(GLOB SRC_FILES src/*.cpp)

add_executable(clock, ${SRC_FILES})

target_link_libraries(clock sfml-graphics sfml-window sfml-system)

file(COPY fonts DESTINATION ${CMAKE_BINARY_DIR})
