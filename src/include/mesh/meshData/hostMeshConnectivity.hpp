#pragma once

#include <vector>

#include "type_defs.hpp"
#include "math/sparseMatrixCSR.hpp"

struct HostMeshConnectivity{
    PyDAPS::Index nCells = 0;
    PyDAPS::Index nFaces = 0;
    PyDAPS::Index nEdges = 0;
    PyDAPS::Index nVertexes = 0;
    MeshDimension dimension;

    std::vector<Vec3> vertexPosition;
    std::vector<std::array<PyDAPS::Index, 2>> edgeVertexesIndex;
    SparseMatrixCSR<PyDAPS::Index> faceEdgesIndex;
    SparseMatrixCSR<PyDAPS::Index> cellFacesIndex;
    SparseMatrixCSR<PyDAPS::Index> faceVertexesIndex;
    SparseMatrixCSR<PyDAPS::Index> cellVertexesIndex;

    SparseMatrixCSR<PyDAPS::Index> vertexEdgesIndex;
    SparseMatrixCSR<PyDAPS::Index> edgeFacesIndex;
    SparseMatrixCSR<PyDAPS::Index> faceCellsIndex;
    SparseMatrixCSR<PyDAPS::Index> vertexFacesIndex;
    SparseMatrixCSR<PyDAPS::Index>  vertexCellsIndex;
};