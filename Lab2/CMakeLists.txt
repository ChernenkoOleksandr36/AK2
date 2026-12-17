cmake_minimum_required(VERSION 3.16)
project(CalculatorProject CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall)

add_library(calculator STATIC src/calculator.cpp)
target_include_directories(calculator PUBLIC src)

add_executable(calc src/main.cpp)
target_link_libraries(calc PRIVATE calculator)
