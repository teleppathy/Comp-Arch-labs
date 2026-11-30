cmake_minimum_required(VERSION 3.10)
project(CalculatorProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Створення статичної бібліотеки
add_library(calculator STATIC calculator.cpp)
target_include_directories(calculator PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Створення виконуваного файлу та лінкування з бібліотекою
add_executable(calc_app main.cpp)
target_link_libraries(calc_app PRIVATE calculator)
