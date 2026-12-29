cmake_minimum_required(VERSION 3.12) # describe the minimum cmake version
project(hellocmake LANGUAGES CXX)    # describe the project name, and lan

add_subdirectory(config) # because mainlib links against config

add_subdirectory(src) 
add_subdirectory(simulators/merchant)
add_subdirectory(simulators/bank)

add_executable(a.out src/main.cpp)
target_link_libraries(a.out PRIVATE mainlib)