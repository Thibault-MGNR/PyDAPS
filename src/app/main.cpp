#include <iostream>
#include <mesh/reader/gmshReader.hpp>
#include <spdlog/spdlog.h>

#include "cuda/kernels.hpp"

#include "mesh/meshData/hostMeshBuilder.hpp"

int main(){
    
    GmshReader reader;
    
    RawMeshConnectivity mesh;

    reader.read("../src/app/meshs/maillage/barwith4holes.msh", mesh);

    HostMesh hostMesh = HostMeshBuilder::buildFromRaw(mesh);

    std::cout << "Dimension: " << static_cast<unsigned int>(mesh.dimension) << std::endl;
    std::cout << "Vertices: " << mesh.nVertexes << std::endl;
    std::cout << "Edges: " << mesh.nEdges << std::endl;
    std::cout << "Faces: " << mesh.nFaces << std::endl;
    std::cout << "Cells: " << mesh.nCells << std::endl;

    std::vector<float> data(1000, 1.0f);
    std::vector<float> result(1000);

    std::cout << "Lancement du calcul..." << std::endl;
    runCudaTask(data, result); // Appel au wrapper
    std::cout << "Terminé. data[0]: " << data[0] << " | Résultat[0]: " << result[0] << std::endl;

    return 0;
}