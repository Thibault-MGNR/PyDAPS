#include "math/geoUtilsDevice.cuh"
#include "math/sparseMatrixCSR.hpp"
#include "mesh/meshData/deviceMeshBuilder.hpp"
#include "type_defs.hpp"
#include <cassert>
#include <stdexcept>
#include <vector>

namespace PyDAPS::mesh {

// ------------------------------

__global__ void compute2DCellsData(
    Vec3SoAView vertexesPositions,
    Real* cellVolume,
    Vec3SoAView cellCentroide,
    CSRMatrixCuView<PyDAPS::Index> cellVertexesIndex
){
    const PyDAPS::Index idx = threadIdx.x + blockIdx.x * blockDim.x;
    if (idx >= cellVertexesIndex.num_rows) return;

    const PyDAPS::Index start_idx = cellVertexesIndex.row_ptr[idx];
    const PyDAPS::Index end_idx   = cellVertexesIndex.row_ptr[idx + 1];

    Vec3 centroid_acc = {0.0, 0.0, 0.0};
    const PyDAPS::Index num_vertices = end_idx - start_idx;

    if (num_vertices != 3) {
        printf("Erreur CUDA : Seuls les triangles sont supportés sur le GPU. Reçu : %d sommets pour idx=%d\n", num_vertices, idx);
    }

    // vertexesPositionsX[cellVertexesIndexColPtr[i]]
    
    Vec3 a = vertexesPositions.get(cellVertexesIndex.col_ind[start_idx + 1]) - vertexesPositions.get(cellVertexesIndex.col_ind[start_idx]);
    Vec3 b = vertexesPositions.get(cellVertexesIndex.col_ind[start_idx + 2]) - vertexesPositions.get(cellVertexesIndex.col_ind[start_idx]);

    for (PyDAPS::Index i = start_idx; i < end_idx; ++i) {
        const PyDAPS::Index vertex_id = cellVertexesIndex.col_ind[i];
        const Vec3 v = vertexesPositions.get(vertex_id);
        centroid_acc += v;
    }
    
    if (num_vertices > 0) {
        cellCentroide.set(idx, centroid_acc / Real(num_vertices));
        cellVolume[idx] = PyDAPS::math::geoUtilsDevice::computeAreaTriangle(a, b);
    }


}

// ------------------------------

__global__ void compute2DFacesData(
    Vec3SoAView vertexesPositions,
    CSRMatrixCuView<PyDAPS::Index> faceVertexesIndex,
    PyDAPS::Index* faceCellOwner,
    PyDAPS::Index* faceCellNeighbor,
    Real* faceArea,
    Vec3SoAView faceCentroide,
    Vec3SoAView faceTangent,
    Vec3SoAView faceNormal,
    Vec3SoAView faceCellToCell,
    Real* faceOrthogonalDistance,
    Vec3SoAView cellCentroide
) {
    const int idx = threadIdx.x + blockIdx.x * blockDim.x;
    if (idx >= faceVertexesIndex.num_rows) return;
    const PyDAPS::Index start_idx = faceVertexesIndex.row_ptr[idx];
    const PyDAPS::Index end_idx   = faceVertexesIndex.row_ptr[idx + 1];
    const PyDAPS::Index num_vertices = end_idx - start_idx;
    if (num_vertices != 2) {
        printf("Erreur CUDA : En 2D une face ne peut être composé que de 2 Nodes. Reçu : %d nodes pour idx=%d\n", num_vertices, idx);
    }

    const Vec3 nodeA = vertexesPositions.get(faceVertexesIndex.col_ind[start_idx]);
    const Vec3 nodeB = vertexesPositions.get(faceVertexesIndex.col_ind[start_idx+1]);
    const Real faceLength = PyDAPS::math::geoUtilsDevice::computeLength(nodeA, nodeB);
    const Vec3 _faceTangent = (nodeB - nodeA) / faceLength;


    faceArea[idx] = faceLength;
    faceCentroide.set(idx, (nodeA + nodeB) / 2.0);
    faceTangent.set(idx, _faceTangent);

    if(faceCellOwner[idx] == _UINT_MAX){
        printf("Erreur Cuda: La face %d n'a pas de cell d'appartenance", idx);
    }

    if(faceCellNeighbor[idx] == _UINT_MAX){
        faceCellToCell.set(idx, faceCentroide.get(idx) - cellCentroide.get(faceCellOwner[idx]));
    } else {
        faceCellToCell.set(idx, cellCentroide.get(faceCellNeighbor[idx]) - cellCentroide.get(faceCellOwner[idx]));
    }

    Vec3 _faceNormal = {-_faceTangent.y, _faceTangent.x, 0.0};
    if(_faceNormal.dot(faceCellToCell.get(idx)) < 0.0)
        _faceNormal = -_faceNormal;

    faceNormal.set(idx, _faceNormal);
    faceOrthogonalDistance[idx] = _faceNormal.dot(faceCellToCell.get(idx));
}

// ------------------------------

void compute2DVertexesData(DeviceMesh& mesh, const RawMeshConnectivity& raw) {
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> _vertexEdgeNeighbour;
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> _vertexFaceNeighbour;
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> _vertexCellNeighbour;

    _vertexEdgeNeighbour.compressFromDense(raw.vertexEdgesIndex);
    _vertexFaceNeighbour.compressFromDense(raw.vertexFacesIndex);
    _vertexCellNeighbour.compressFromDense(raw.vertexCellsIndex);


    mesh.vertexEdgeNeighbour.nnz = _vertexEdgeNeighbour.nnz();
    mesh.vertexEdgeNeighbour.num_cols = _vertexEdgeNeighbour.numCols();
    mesh.vertexEdgeNeighbour.num_rows = _vertexEdgeNeighbour.numRows();
    mesh.vertexEdgeNeighbour.val = _vertexEdgeNeighbour.values();
    mesh.vertexEdgeNeighbour.col_ind = _vertexEdgeNeighbour.colIndices();
    mesh.vertexEdgeNeighbour.row_ptr = _vertexEdgeNeighbour.rowPtr();

    mesh.vertexFaceNeighbour.nnz = _vertexFaceNeighbour.nnz();
    mesh.vertexFaceNeighbour.num_cols = _vertexFaceNeighbour.numCols();
    mesh.vertexFaceNeighbour.num_rows = _vertexFaceNeighbour.numRows();
    mesh.vertexFaceNeighbour.val = _vertexFaceNeighbour.values();
    mesh.vertexFaceNeighbour.col_ind = _vertexFaceNeighbour.colIndices();
    mesh.vertexFaceNeighbour.row_ptr = _vertexFaceNeighbour.rowPtr();

    mesh.vertexCellNeighbour.nnz = _vertexCellNeighbour.nnz();
    mesh.vertexCellNeighbour.num_cols = _vertexCellNeighbour.numCols();
    mesh.vertexCellNeighbour.num_rows = _vertexCellNeighbour.numRows();
    mesh.vertexCellNeighbour.val = _vertexCellNeighbour.values();
    mesh.vertexCellNeighbour.col_ind = _vertexCellNeighbour.colIndices();
    mesh.vertexCellNeighbour.row_ptr = _vertexCellNeighbour.rowPtr();
}

// ------------------------------

void DeviceMeshBuilder::allocateMemory(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    mesh.nCells.set(raw.nCells);
    mesh.nFaces.set(raw.nFaces);
    mesh.nEdges.set(raw.nEdges);
    mesh.nVertexes.set(raw.nVertexes);
    mesh.dimension.set(raw.dimension);

    // Raw data
    mesh.vertexPosition.resize(raw.nVertexes);
    mesh.edgeVertexesIndexA.resize(raw.nEdges);
    mesh.edgeVertexesIndexB.resize(raw.nEdges);
    // mesh.faceEdgesIndex.resize(raw.nEdges);
    // mesh.cellFacesIndex.resize(raw.nEdges);

    // Cells data
    mesh.cellCentroide.resize(raw.nCells);
    mesh.cellVolume.resize(raw.nCells);

    // Faces data
    mesh.faceNormal.resize(raw.nFaces);
    mesh.faceCellToCell.resize(raw.nFaces);
    mesh.faceCentroide.resize(raw.nFaces);
    mesh.faceTangent.resize(raw.nFaces);
    mesh.faceArea.resize(raw.nFaces);
    mesh.faceOrthogonalDistance.resize(raw.nFaces);
    mesh.faceCellOwner.resize(raw.nFaces);
    mesh.faceCellNeighbor.resize(raw.nFaces);

    // Edges data
    mesh.edgeNormal.resize(raw.nEdges);
    mesh.edgeTangent.resize(raw.nEdges);
    mesh.edgeLength.resize(raw.nEdges);
}

// ------------------------------

void DeviceMeshBuilder::buildCSRData(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> _faceEdgesIndex;
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> _faceVertexesIndex;
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> _cellFacesIndex;
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> _cellVertexesIndex;
    
    _cellVertexesIndex.compressFromAdjacency(raw.cellVertexesIndex);
    _faceEdgesIndex.compressFromAdjacency(raw.faceEdgesIndex);
    _faceVertexesIndex.compressFromAdjacency(raw.faceVertexesIndex);
    _cellFacesIndex.compressFromAdjacency(raw.cellFacesIndex);

    mesh.faceEdgesIndex.nnz = _faceEdgesIndex.nnz();
    mesh.faceEdgesIndex.num_cols = _faceEdgesIndex.numCols();
    mesh.faceEdgesIndex.num_rows = _faceEdgesIndex.numRows();
    mesh.faceEdgesIndex.val = _faceEdgesIndex.values();
    mesh.faceEdgesIndex.col_ind = _faceEdgesIndex.colIndices();
    mesh.faceEdgesIndex.row_ptr = _faceEdgesIndex.rowPtr();

    mesh.faceVertexesIndex.nnz = _faceVertexesIndex.nnz();
    mesh.faceVertexesIndex.num_cols = _faceVertexesIndex.numCols();
    mesh.faceVertexesIndex.num_rows = _faceVertexesIndex.numRows();
    mesh.faceVertexesIndex.val = _faceVertexesIndex.values();
    mesh.faceVertexesIndex.col_ind = _faceVertexesIndex.colIndices();
    mesh.faceVertexesIndex.row_ptr = _faceVertexesIndex.rowPtr();

    mesh.cellFacesIndex.nnz = _cellFacesIndex.nnz();
    mesh.cellFacesIndex.num_cols = _cellFacesIndex.numCols();
    mesh.cellFacesIndex.num_rows = _cellFacesIndex.numRows();
    mesh.cellFacesIndex.val = _cellFacesIndex.values();
    mesh.cellFacesIndex.col_ind = _cellFacesIndex.colIndices();
    mesh.cellFacesIndex.row_ptr = _cellFacesIndex.rowPtr();

    mesh.cellVertexesIndex.nnz =_cellVertexesIndex.nnz();
    mesh.cellVertexesIndex.num_cols = _cellVertexesIndex.numCols();
    mesh.cellVertexesIndex.num_rows = _cellVertexesIndex.numRows();
    mesh.cellVertexesIndex.val = _cellVertexesIndex.values();
    mesh.cellVertexesIndex.col_ind = _cellVertexesIndex.colIndices();
    mesh.cellVertexesIndex.row_ptr = _cellVertexesIndex.rowPtr();
}

// ------------------------------

void DeviceMeshBuilder::buildConnectivity(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    std::vector<PyDAPS::Index> _faceCellOwner = std::vector<PyDAPS::Index>(raw.nFaces, _UINT_MAX);
    std::vector<PyDAPS::Index> _faceCellNeighbor = std::vector<PyDAPS::Index>(raw.nFaces, _UINT_MAX);

    for (PyDAPS::Index cellId = 0; cellId < raw.nCells; cellId++){
        auto facesOfCell = raw.cellFacesIndex[cellId];
        for (PyDAPS::Index faceId : facesOfCell){
            if (_faceCellOwner[faceId] == _UINT_MAX){
                _faceCellOwner[faceId] = cellId;
            } else {
                _faceCellNeighbor[faceId] = cellId;
            }
        }
    }

    mesh.faceCellNeighbor = _faceCellNeighbor;
    mesh.faceCellOwner = _faceCellOwner;
}

// ------------------------------

void DeviceMeshBuilder::computeGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    std::vector<Real> posX = std::vector<Real>(raw.nVertexes, 0.0);
    std::vector<Real> posY = std::vector<Real>(raw.nVertexes, 0.0);
    std::vector<Real> posZ = std::vector<Real>(raw.nVertexes, 0.0);

    for(int i = 0; i < raw.nVertexes; i++){
        posX[i] = raw.vertexPosition[i].x;
        posY[i] = raw.vertexPosition[i].y;
        posZ[i] = raw.vertexPosition[i].z;
    }
    mesh.vertexPosition.x = posX;
    mesh.vertexPosition.y = posY;
    mesh.vertexPosition.z = posZ;

    std::vector<PyDAPS::Index> _edgeVertexesIndexA = std::vector<PyDAPS::Index>(raw.nEdges, 0);
    std::vector<PyDAPS::Index> _edgeVertexesIndexB = std::vector<PyDAPS::Index>(raw.nEdges, 0);

    for(int i = 0; i < raw.nEdges; i++){
        _edgeVertexesIndexA[i] = raw.edgeVertexesIndex[i][0];
        _edgeVertexesIndexB[i] = raw.edgeVertexesIndex[i][1];
    }
    mesh.edgeVertexesIndexA = _edgeVertexesIndexA;
    mesh.edgeVertexesIndexB = _edgeVertexesIndexB;

    switch (raw.dimension){
        case MeshDimension::DIM_1:
            compute1DGeometry(mesh, raw);
            break;
        
        case MeshDimension::DIM_2:
            compute2DGeometry(mesh, raw);
            break;

        case MeshDimension::DIM_3:
            compute3DGeometry(mesh, raw);
            break;
        
        default:
            throw std::invalid_argument("Erreur DeviceMeshBuilder : Dimension de maillage non supportée ou non initialisée (doit être 1D, 2D ou 3D).");
    }
}

// ------------------------------

void DeviceMeshBuilder::compute1DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    throw std::runtime_error("Les maillages 1D ne sont pas encore supporté sur GPU");
}

// ------------------------------

void DeviceMeshBuilder::compute2DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    int deviceId;
    cudaDeviceProp prop;
    cudaGetDevice(&deviceId); 
    cudaGetDeviceProperties(&prop, deviceId);
    const int maxThreads = prop.maxThreadsPerBlock;
    int N = raw.nCells;
    int numBlocks = (N + maxThreads - 1) / maxThreads;

    compute2DCellsData<<<maxThreads, numBlocks>>>(
        mesh.vertexPosition.view(),
        thrust::raw_pointer_cast(mesh.cellVolume.data()),
        mesh.cellCentroide.view(),
        mesh.cellVertexesIndex.view()
    );

    N = raw.nFaces;
    numBlocks = (N + maxThreads - 1) / maxThreads;
    compute2DFacesData<<<maxThreads, numBlocks>>>(
        mesh.vertexPosition.view(),
        mesh.faceVertexesIndex.view(),
        thrust::raw_pointer_cast(mesh.faceCellOwner.data()),
        thrust::raw_pointer_cast(mesh.faceCellNeighbor.data()),
        thrust::raw_pointer_cast(mesh.faceArea.data()),
        mesh.faceCentroide.view(),
        mesh.faceTangent.view(),
        mesh.faceNormal.view(),
        mesh.faceCellToCell.view(),
        thrust::raw_pointer_cast(mesh.faceOrthogonalDistance.data()),
        mesh.cellCentroide.view()
    );
}

// ------------------------------

void DeviceMeshBuilder::compute3DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    throw std::runtime_error("Les maillages 3D ne sont pas encore supporté sur GPU");
}

// ------------------------------

}