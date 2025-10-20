cmake_minimum_required(VERSION 3.15...4.0)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

project(
    TreeViz
    VERSION 1.0
    LANGUAGES CXX)


add_compile_options(-Wall -Wextra -pedantic -Werror -D_GLIBCXX_ASSERTIONS)
add_executable(TreeViz src/main.cpp)