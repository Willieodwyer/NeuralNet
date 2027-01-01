cmake_minimum_required(VERSION 3.28)
project(NeuralNet)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenMP REQUIRED)

add_executable(NeuralNet main.cpp)
target_link_libraries(NeuralNet PRIVATE OpenMP::OpenMP_CXX)
