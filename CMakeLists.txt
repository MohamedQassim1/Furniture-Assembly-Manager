cmake_minimum_required(VERSION 3.16)
project(FurnitureAssemblyManager LANGUAGES CXX)

# All team implementation files are compiled into one application.
add_executable(FurnitureAssemblyManager
    src/main.cpp
    src/Algorithms.cpp
    src/BST.cpp
    src/FurnitureManager.cpp
    src/LinkedList.cpp
    src/Queue.cpp
    src/Stack.cpp
)

# The project uses standard C++17 features.
target_compile_features(FurnitureAssemblyManager PRIVATE cxx_std_17)
target_include_directories(FurnitureAssemblyManager PRIVATE include)

# Enable useful warnings during development.
if(MSVC)
    target_compile_options(FurnitureAssemblyManager PRIVATE /W4)
else()
    target_compile_options(FurnitureAssemblyManager PRIVATE -Wall -Wextra -Wpedantic)
endif()
