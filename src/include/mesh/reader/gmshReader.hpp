#pragma once

#include <gmsh.h>

#include "mesh/reader/meshReader.hpp"

class GmshReader : public  MeshReader {
    public:
        GmshReader();
        void read(const std::string& filename, RawMesh& mesh) override;
};