cmake_minimum_required(VERSION 3.20)

set(CMAKE_BUILD_TYPE Debug)

# Nom du projet et langage
project(FvmCudaExplorer LANGUAGES CXX CUDA)

# Options générales
set(CMAKE_CXX_STANDARD 17)

# Configuration des options CUDA
set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_ARCHITECTURES 75 80 86)

# Configuration de clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CUDA_USE_RESPONSE_FILE_FOR_INCLUDES OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

enable_testing()

# Active les warnings par défaut
# if (MSVC)
#     add_compile_options(/W4 /permissive-)
# else()
#     add_compile_options(-Wall -Wextra -Wpedantic)
# endif()

# Ajoute le sous-dossier src
add_subdirectory(src)
add_subdirectory(test)