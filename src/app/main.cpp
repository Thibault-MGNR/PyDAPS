#include <iostream>
#include <gmsh.h>

#include "mesh/graph/meshGraph.hpp"


int main(){
    std::cout << "Hello world !";

    gmsh::initialize();
    gmsh::finalize();

    std::cout << std::endl;

    MeshGraph graph;

    return 0;
}