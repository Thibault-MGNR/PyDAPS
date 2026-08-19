# # Crée une bibliothèque statique
# # add_library(fvmExplorerLib STATIC math.cpp)

# # Indique que les headers se trouvent dans ce dossier
# # target_include_directories(fvmExplorerLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/include)

# set(gmsh_DIR "/usr/local/share/gmsh")
# find_package(gmsh REQUIRED)
# find_package(CUDAToolkit REQUIRED)


# set(SOURCES
#     app/main.cpp
#     mesh/reader/gmshReader.cpp
#     mesh/reader/gmshUtils.cpp
#     mesh/meshData/hostMeshBuilder.cpp
#     mesh/reader/meshReader.cpp
#     mesh/meshData/deviceMeshBuilder.cu
#     "math/geoUtilsDevice.cu"
#     mesh/meshData/deviceMesh.cu
# )

# # Si la cible n'existe pas, on la crée à la main
# if(NOT TARGET Gmsh::gmsh)
#     add_library(Gmsh::gmsh SHARED IMPORTED)
#     set_target_properties(Gmsh::gmsh PROPERTIES
#         IMPORTED_LOCATION /usr/local/lib/libgmsh.so
#         INTERFACE_INCLUDE_DIRECTORIES /usr/local/include
#     )
# endif()

# # Crée l’exécutable
# add_executable(fvm_cuda ${SOURCES})

# target_include_directories(fvm_cuda PRIVATE
#     ${CMAKE_SOURCE_DIR}/src/include
#     ${CMAKE_SOURCE_DIR}/extern/spdlog/include
#     ${CMAKE_CUDA_TOOLKIT_INCLUDE_DIRECTORIES}
#     "/usr/local/cuda/include/cccl"
# )

# target_link_libraries(fvm_cuda 
#     PRIVATE 
#         Gmsh::gmsh
#         CUDA::cublas
#         CUDA::cudart
# )

# set_target_properties(fvm_cuda PROPERTIES CUDA_SEPARABLE_COMPILATION ON)

# set_target_properties(fvm_cuda PROPERTIES CUDA_ARCHITECTURES "native")

# get_cmake_property(_targets TARGETS)
# message(STATUS "Targets found: ${_targets}")

# # Lie l’exécutable à la bibliothèque
# # target_link_libraries(fvm_cuda PRIVATE fvmExplorerLib)

set(gmsh_DIR "/usr/local/share/gmsh")
find_package(gmsh REQUIRED)
find_package(CUDAToolkit REQUIRED)

if(NOT TARGET Gmsh::gmsh)
    add_library(Gmsh::gmsh SHARED IMPORTED)
    set_target_properties(Gmsh::gmsh PROPERTIES
        IMPORTED_LOCATION /usr/local/lib/libgmsh.so
        INTERFACE_INCLUDE_DIRECTORIES /usr/local/include
    )
endif()

# --- Bibliothèque : TOUT sauf main.cpp ---
set(LIB_SOURCES
    mesh/reader/gmshReader.cpp
    mesh/reader/gmshUtils.cpp
    mesh/meshData/hostMeshBuilder.cpp
    mesh/reader/meshReader.cpp
    mesh/meshData/deviceMeshBuilder.cu
    math/geoUtilsDevice.cu
    mesh/meshData/deviceMesh.cu
)

add_library(fvm_core STATIC ${LIB_SOURCES})

target_include_directories(fvm_core PUBLIC
    ${CMAKE_SOURCE_DIR}/src/include
    ${CMAKE_SOURCE_DIR}/extern/spdlog/include
    "/usr/local/cuda/include/cccl"
)

target_link_libraries(fvm_core PUBLIC
    Gmsh::gmsh
    CUDA::cublas
    CUDA::cudart
)

set_target_properties(fvm_core PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
    CUDA_ARCHITECTURES native
    POSITION_INDEPENDENT_CODE ON
)

# --- Exécutable : juste main.cpp + la lib ---
add_executable(fvm_cuda app/main.cpp)
target_link_libraries(fvm_cuda PRIVATE fvm_core)

set_target_properties(fvm_cuda PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
    CUDA_ARCHITECTURES native
)