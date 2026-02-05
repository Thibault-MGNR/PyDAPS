#include <iostream>
#include <mesh/reader/gmshReader.hpp>
#include <spdlog/spdlog.h>

int main(){
    RawMesh mesh;

    GmshReader reader;

    reader.read("../src/app/meshs/maillage/cylinderkey.msh", mesh);

    std::cout << "Dimension: " << mesh.dimension << std::endl;
    std::cout << "Vertices: " << mesh.nVertexes << std::endl;
    std::cout << "Edges: " << mesh.nEdges << std::endl;
    std::cout << "Faces: " << mesh.nFaces << std::endl;
    std::cout << "Cells: " << mesh.nCells << std::endl;

    return 0;
}