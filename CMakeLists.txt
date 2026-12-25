cmake_minimum_required(VERSION 3.16)
project(quantum_computing LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

add_library(entities STATIC
    Entities/AtomArray.cpp
    Entities/AtomArray.hpp
    Entities/Camera.cpp
    Entities/Camera.hpp
    Entities/Frame.cpp
    Entities/Frame.hpp
    Entities/Laser.cpp
    Entities/Laser.hpp
)
target_compile_features(entities PUBLIC cxx_std_20)
target_include_directories(entities PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_library(controller STATIC
    Controller/Controller.cpp
    Controller/Controller.hpp
)
target_link_libraries(controller PUBLIC entities)
