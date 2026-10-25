cmake_minimum_required(VERSION 3.11)

project(CMAKE_1)

include_directories(./includes)

add_executable(cmake_study_1 ./src/cmake_study.cpp ./tools/h3.cpp)