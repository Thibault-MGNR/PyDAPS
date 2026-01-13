#include <iostream>
#include <mesh/reader/gmshReader.hpp>
#include <spdlog/spdlog.h>

int main(){
    
    std::cout << "Hello world !";
    std::cout << std::endl;

    RawMesh mesh;

    GmshReader reader;

    reader.read("../extern/maillage/cylinderkey.msh", mesh);

    std::cout << "Dimension: " << mesh.dimension << std::endl;

    return 0;
}