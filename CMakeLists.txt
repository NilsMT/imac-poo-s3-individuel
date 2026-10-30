cmake_minimum_required(VERSION 3.10)
project(ProjetPOO LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(projetpoo
    src/main.cpp
    src/Frame.hpp
    src/MinimalFrame.hpp
    src/PrimitiveFrame.hpp
    src/Frame3D.hpp
    src/VectorD.hpp
)

target_include_directories(projetpoo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
    target_compile_options(projetpoo PRIVATE /W4)
else()
    target_compile_options(projetpoo PRIVATE -Wall -Wextra)
endif()