cmake_minimum_required(VERSION 3.10)
project(autiepie)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(autiepie_lib src/lexer/lexer.cpp src/parser/parser.cpp src/automaton.cpp src/regex.cpp)
target_include_directories(autiepie_lib PUBLIC include)

add_executable(autiepie main.cpp)
target_link_libraries(autiepie PRIVATE autiepie_lib)

add_executable(autiepie_tests tests/test.cpp)
target_link_libraries(autiepie_tests PRIVATE autiepie_lib)
