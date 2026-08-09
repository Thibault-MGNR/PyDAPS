#pragma once

#include "type_defs.hpp"

template<typename T>
struct CSRMatrixCu {
    int* row_ptr;
    int* col_ind;
    T* val;

    int* num_rows;
    int* num_cols;
    int* nnz;
};

struct DeviceMesh{
    PyDAPS::Index* nCells;
    PyDAPS::Index* nFaces;
    PyDAPS::Index* nEdges;
    PyDAPS::Index* nVertexes;
    MeshDimension* dimension;

    // Raw data
    Real* vertexPositionX;
    Real* vertexPositionY;
    Real* vertexPositionZ;
    PyDAPS::Index* edgeVertexesIndexA;
    PyDAPS::Index* edgeVertexesIndexB;
    CSRMatrixCu<PyDAPS::Index> faceEdgesIndex;
    CSRMatrixCu<PyDAPS::Index> cellFacesIndex;

    // Cells data
    Real* cellCentroideX;
    Real* cellCentroideY;
    Real* cellCentroideZ;
    Real* cellVolume;

    // Faces data
    Real* faceNormalX;
    Real* faceNormalY;
    Real* faceNormalZ;
    Real* faceCellToCellX;
    Real* faceCellToCellY;
    Real* faceCellToCellZ;
    Real* faceCentroideX;
    Real* faceCentroideY;
    Real* faceCentroideZ;
    Real* faceTangentX;  // Only used in 2D
    Real* faceTangentY;
    Real* faceTangentZ;
    Real* faceArea;
    Real* faceOrthogonalDistance;
    PyDAPS::Index* faceCellOwner;
    PyDAPS::Index* faceCellNeighbor;

    // Edges data
    Real* edgeNormalX;
    Real* edgeNormalY;
    Real* edgeNormalZ;
    Real* edgeTangentX;
    Real* edgeTangentY;
    Real* edgeTangentZ;
    Real* edgeLength;

    // Vertexes data
    CSRMatrixCu<PyDAPS::Index> vertexEdgeNeighbour;
    CSRMatrixCu<PyDAPS::Index> vertexFaceNeighbour;
    CSRMatrixCu<PyDAPS::Index> vertexCellNeighbour;
};