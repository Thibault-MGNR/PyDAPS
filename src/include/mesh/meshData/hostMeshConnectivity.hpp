#pragma once

#include <vector>

#include "type_defs.hpp"
#include "math/sparseMatrixCSR.hpp"

struct HostMeshConnectivity{
    unsigned int nCells = 0;
    unsigned int nFaces = 0;
    unsigned int nEdges = 0;
    unsigned int nVertexes = 0;
    MeshDimension dimension;

    std::vector<Vec3> vertexPosition;
    std::vector<std::array<unsigned int, 2>> edgeVertexesIndex;
    SparseMatrixCSR<unsigned int> faceEdgesIndex;
    SparseMatrixCSR<unsigned int> cellFacesIndex;
    SparseMatrixCSR<std::size_t> faceVertexesIndex;
    SparseMatrixCSR<std::size_t> cellVertexesIndex;

    SparseMatrixCSR<std::size_t> vertexEdgesIndex;
    SparseMatrixCSR<std::size_t> edgeFacesIndex;
    SparseMatrixCSR<std::size_t> faceCellsIndex;
    SparseMatrixCSR<std::size_t> vertexFacesIndex;
    SparseMatrixCSR<std::size_t>  vertexCellsIndex;
};