#pragma once

#include "type_defs.hpp"
#include "mesh/meshData/deviceScalar.cuh"
#include <thrust/device_vector.h>

template<typename T>
struct CSRMatrixCu {
    thrust::device_vector<PyDAPS::Index> row_ptr;
    thrust::device_vector<PyDAPS::Index> col_ind;
    thrust::device_vector<T> val;

    PyDAPS::Index num_rows;
    PyDAPS::Index num_cols;
    PyDAPS::Index nnz;
};

struct DeviceMesh{
    DeviceScalar<PyDAPS::Index> nCells;
    DeviceScalar<PyDAPS::Index> nFaces;
    DeviceScalar<PyDAPS::Index> nEdges;
    DeviceScalar<PyDAPS::Index> nVertexes;
    DeviceScalar<MeshDimension> dimension;

    // Raw data
    thrust::device_vector<Real> vertexPositionX;
    thrust::device_vector<Real> vertexPositionY;
    thrust::device_vector<Real> vertexPositionZ;
    thrust::device_vector<PyDAPS::Index> edgeVertexesIndexA;
    thrust::device_vector<PyDAPS::Index> edgeVertexesIndexB;
    CSRMatrixCu<PyDAPS::Index> faceEdgesIndex;
    CSRMatrixCu<PyDAPS::Index> cellFacesIndex;
    CSRMatrixCu<PyDAPS::Index> cellVertexesIndex;

    // Cells data
    thrust::device_vector<Real> cellCentroideX;
    thrust::device_vector<Real> cellCentroideY;
    thrust::device_vector<Real> cellCentroideZ;
    thrust::device_vector<Real> cellVolume;

    // Faces data
    thrust::device_vector<Real> faceNormalX;
    thrust::device_vector<Real> faceNormalY;
    thrust::device_vector<Real> faceNormalZ;
    thrust::device_vector<Real> faceCellToCellX;
    thrust::device_vector<Real> faceCellToCellY;
    thrust::device_vector<Real> faceCellToCellZ;
    thrust::device_vector<Real> faceCentroideX;
    thrust::device_vector<Real> faceCentroideY;
    thrust::device_vector<Real> faceCentroideZ;
    thrust::device_vector<Real> faceTangentX;  // Only used in 2D
    thrust::device_vector<Real> faceTangentY;
    thrust::device_vector<Real> faceTangentZ;
    thrust::device_vector<Real> faceArea;
    thrust::device_vector<Real> faceOrthogonalDistance;
    thrust::device_vector<PyDAPS::Index> faceCellOwner;
    thrust::device_vector<PyDAPS::Index> faceCellNeighbor;

    // Edges data
    thrust::device_vector<Real> edgeNormalX;
    thrust::device_vector<Real> edgeNormalY;
    thrust::device_vector<Real> edgeNormalZ;
    thrust::device_vector<Real> edgeTangentX;
    thrust::device_vector<Real> edgeTangentY;
    thrust::device_vector<Real> edgeTangentZ;
    thrust::device_vector<Real> edgeLength;

    // Vertexes data
    CSRMatrixCu<PyDAPS::Index> vertexEdgeNeighbour;
    CSRMatrixCu<PyDAPS::Index> vertexFaceNeighbour;
    CSRMatrixCu<PyDAPS::Index> vertexCellNeighbour;
};