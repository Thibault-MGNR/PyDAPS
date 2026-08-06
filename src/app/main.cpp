#include <iostream>
#include <mesh/reader/gmshReader.hpp>
#include <spdlog/spdlog.h>

#include "cuda/kernels.hpp"
#include "math/sparseMatrixCSR.hpp"

#include "mesh/meshData/hostMeshBuilder.hpp"
#include "type_defs.hpp"

int main(){
    
    GmshReader reader;
    
    RawMeshConnectivity mesh;

    std::cout << "ok 0" << std::endl;

    reader.read("../src/app/meshs/maillage/barwith4holes.msh", mesh);

    std::cout << "ok 1" << std::endl;

    HostMesh hostMesh = HostMeshBuilder::buildFromRaw(mesh);

    std::cout << "ok 2" << std::endl;

    std::cout << "Dimension: " << static_cast<PyDAPS::Index>(mesh.dimension) << std::endl;
    std::cout << "Vertices: " << mesh.nVertexes << std::endl;
    std::cout << "Edges: " << mesh.nEdges << std::endl;
    std::cout << "Faces: " << mesh.nFaces << std::endl;
    std::cout << "Cells: " << mesh.nCells << std::endl;

    std::vector<float> data(1000, 1.0f);
    std::vector<float> result(1000);

    std::cout << "Lancement du calcul..." << std::endl;
    runCudaTask(data, result); // Appel au wrapper
    std::cout << "Terminé. data[0]: " << data[0] << " | Résultat[0]: " << result[0] << std::endl;

    // SparseMatrixCSR<std::size_t> mat;

    // std::vector<std::vector<PyDAPS::Index>> mat_vec = {
    //     {0, 1, 2, 3, 4},
    //     {5, 6},
    //     {7},
    //     {8, 9, 10, 11, 12, 13, 14, 15}
    // };

    // mat.compressFromAdjacency(mat_vec);

    // mat.print();

    return 0;
}