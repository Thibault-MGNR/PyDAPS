#pragma once

#include <vector>
#include <array>
#include "type_defs.hpp"

struct RawMeshConnectivity{
    unsigned int nCells = 0;
    unsigned int nFaces = 0;
    unsigned int nEdges = 0;
    unsigned int nVertexes = 0;
    MeshDimension dimension;

    std::vector<Vec3> vertexPosition;
    std::vector<std::array<unsigned int, 2>> edgeVertexesIndex;
    std::vector<std::vector<unsigned int>> faceEdgesIndex;
    std::vector<std::vector<unsigned int>> cellFacesIndex;
    std::vector<std::vector<std::size_t>> faceVertexesIndex;
    std::vector<std::vector<std::size_t>>  cellVertexesIndex;

    std::vector<std::vector<std::size_t>> vertexEdgesIndex;
    std::vector<std::vector<std::size_t>> edgeFacesIndex;
    std::vector<std::vector<std::size_t>> faceCellsIndex;
    std::vector<std::vector<std::size_t>> vertexFacesIndex;
    std::vector<std::vector<std::size_t>>  vertexCellsIndex;
};
