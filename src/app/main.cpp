#include <iostream>
#include <mesh/reader/gmshReader.hpp>
#include <spdlog/spdlog.h>


#include "mesh/meshData/deviceMesh.cuh"
#include "mesh/meshData/deviceMeshBuilder.hpp"
#include "mesh/meshData/hostMeshBuilder.hpp"
#include "type_defs.hpp"

int main(){
    
    GmshReader reader;
    
    RawMeshConnectivity mesh;

    reader.read("../src/app/meshs/maillage/barwith4holes.msh", mesh);

    HostMesh hostMesh = HostMeshBuilder::buildFromRaw(mesh);

    DeviceMesh deviceMesh = DeviceMeshBuilder::buildFromRaw(mesh);

    std::cout << "Dimension: " << static_cast<PyDAPS::Index>(mesh.dimension) << std::endl;
    std::cout << "Vertices: " << mesh.nVertexes << std::endl;
    std::cout << "Edges: " << mesh.nEdges << std::endl;
    std::cout << "Faces: " << mesh.nFaces << std::endl;
    std::cout << "Cells: " << mesh.nCells << std::endl;

    std::cout << "=========== END ===========" << std::endl;

    return 0;
}