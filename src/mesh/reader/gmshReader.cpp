#include "mesh/reader/gmshReader.hpp"

#include <iostream>
#include <spdlog/spdlog.h>

GmshReader::GmshReader(){

}

// ------------------------------

void GmshReader::read(const std::string& filename, RawMesh& mesh){
    gmsh::initialize();

    try {
        gmsh::open(filename);
    } catch (...){
        std::cerr << "Impossible d'ouvrir le fichier " << filename << std::endl;
    }

    mesh.dimension = gmsh::model::getDimension();
    

    gmsh::finalize();
}

// ------------------------------