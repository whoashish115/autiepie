cmake_minimum_required(VERSION 3.10)
project(autiepie)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(autiepie main.cpp src/lexer/lexer.cpp src/parser/parser.cpp src/automaton.cpp src/regex.cpp)
