cmake_minimum_required(VERSION 3.16)
project(FurnitureAssemblyManager LANGUAGES CXX)

# Data structures and algorithms are implemented in their own header files.
add_executable(FurnitureAssemblyManager
    src/main.cpp
    src/FurnitureManager.cpp
)

target_compile_features(FurnitureAssemblyManager PRIVATE cxx_std_17)
target_include_directories(FurnitureAssemblyManager PRIVATE include)

if(MSVC)
    target_compile_options(FurnitureAssemblyManager PRIVATE /W4)
else()
    target_compile_options(FurnitureAssemblyManager PRIVATE -Wall -Wextra -Wpedantic)
endif()
