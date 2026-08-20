#pragma once

#include <vector>
#include <array>
#include "type_defs.hpp"

namespace PyDAPS::mesh {

struct RawMeshConnectivity{
    PyDAPS::Index nCells = 0;
    PyDAPS::Index nFaces = 0;
    PyDAPS::Index nEdges = 0;
    PyDAPS::Index nVertexes = 0;
    MeshDimension dimension;

    std::vector<Vec3> vertexPosition;
    std::vector<std::array<PyDAPS::Index, 2>> edgeVertexesIndex;
    std::vector<std::vector<PyDAPS::Index>> faceEdgesIndex;
    std::vector<std::vector<PyDAPS::Index>> cellFacesIndex;
    std::vector<std::vector<PyDAPS::Index>> faceVertexesIndex;
    std::vector<std::vector<PyDAPS::Index>>  cellVertexesIndex;

    std::vector<std::vector<PyDAPS::Index>> vertexEdgesIndex;
    std::vector<std::vector<PyDAPS::Index>> edgeFacesIndex;
    std::vector<std::vector<PyDAPS::Index>> faceCellsIndex;
    std::vector<std::vector<PyDAPS::Index>> vertexFacesIndex;
    std::vector<std::vector<PyDAPS::Index>>  vertexCellsIndex;
};

}