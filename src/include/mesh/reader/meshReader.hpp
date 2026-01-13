#pragma once

#include <string>
#include <vector>
#include <array>

#include "type_defs.hpp"

struct Vec3
{
    Real x, y, z;
};

struct RawMesh{
    unsigned int nCells;
    unsigned int nFaces;
    unsigned int nEdges;
    unsigned int nVertexes;
    unsigned int dimension;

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