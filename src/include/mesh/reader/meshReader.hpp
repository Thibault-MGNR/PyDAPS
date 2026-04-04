#pragma once

#include <string>
#include <vector>
#include <array>

#include "type_defs.hpp"

struct RawMesh{
    unsigned int nCells = 0;
    unsigned int nFaces = 0;
    unsigned int nEdges = 0;
    unsigned int nVertexes = 0;
    MeshDimension dimension;

    std::vector<Vec3> vertexPosition;
    std::vector<std::array<unsigned int, 2>> edgeVertexesIndex;
    std::vector<std::vector<unsigned int>> faceEdgesIndex;
    std::vector<std::vector<unsigned int>> cellFacesIndex;
};

class MeshReader{
    public:
        virtual ~MeshReader() = default;

        virtual void read(const std::string& filename, RawMesh& mesh) = 0;
};