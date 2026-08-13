#include "math/geoUtilsDevice.cuh"
#include "math/sparseMatrixCSR.hpp"
#include "mesh/meshData/deviceMeshBuilder.hpp"
#include "type_defs.hpp"
#include <cassert>
#include <stdexcept>
#include <vector>

// ------------------------------

__global__ void compute2DCellsData(
    Real* vertexesPositionsX,
    Real* vertexesPositionsY,
    Real* vertexesPositionsZ,
    Real* cellVolume,
    Real* cellCentroideX,
    Real* cellCentroideY,
    Real* cellCentroideZ,
    PyDAPS::Index* cellVertexesIndexRowPtr,
    PyDAPS::Index* cellVertexesIndexColPtr,
    PyDAPS::Index* cellVertexesIndexValPtr,
    PyDAPS::Index cellVertexesIndexNRows,
    PyDAPS::Index cellVertexesIndexNCols,
    PyDAPS::Index cellVertexesIndexNNZ
) {
    const PyDAPS::Index idx = threadIdx.x + blockIdx.x * blockDim.x;
    if (idx >= cellVertexesIndexNRows) return;

    const PyDAPS::Index start_idx = cellVertexesIndexRowPtr[idx];
    const PyDAPS::Index end_idx   = cellVertexesIndexRowPtr[idx + 1];

    Real centroid_x_acc = 0.0;
    Real centroid_y_acc = 0.0;
    const PyDAPS::Index num_vertices = end_idx - start_idx;

    if (num_vertices != 3) {
        printf("Erreur CUDA : Seuls les triangles sont supportés sur le GPU. Reçu : %d sommets pour idx=%d\n", num_vertices, idx);
        // assert(0);
    }
    
    Vec3 a = {1.0, 0.0, 0.0};
    Vec3 b = {0.0, 1.0, 0.0};

    for (PyDAPS::Index i = start_idx; i < end_idx; ++i) {
        const PyDAPS::Index vertex_id = cellVertexesIndexColPtr[i];

        const Real v_x = vertexesPositionsX[vertex_id];
        const Real v_y = vertexesPositionsY[vertex_id];

        centroid_x_acc += v_x;
        centroid_y_acc += v_y;
    }
    
    if (num_vertices > 0) {
        cellCentroideX[idx] = centroid_x_acc / Real(num_vertices);
        cellCentroideY[idx] = centroid_y_acc / Real(num_vertices);

        cellVolume[idx] = geoUtilsDevice::computeAreaTriangle(a, b);
    }


}

// ------------------------------

__global__ void compute2DFacesData(float* tableau) {
    // int idx = threadIdx.x + blockIdx.x * blockDim.x;
    
    /*

        TO DO

    */
}

// ------------------------------

__global__ void compute2DVertexesData(float* tableau) {
    // int idx = threadIdx.x + blockIdx.x * blockDim.x;
    
    /*

        TO DO

    */
}

// ------------------------------

void DeviceMeshBuilder::allocateMemory(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    mesh.nCells.set(raw.nCells);
    mesh.nFaces.set(raw.nFaces);
    mesh.nEdges.set(raw.nEdges);
    mesh.nVertexes.set(raw.nVertexes);
    mesh.dimension.set(raw.dimension);

    // Raw data
    mesh.vertexPositionX.resize(raw.nVertexes);
    mesh.vertexPositionY.resize(raw.nVertexes);
    mesh.vertexPositionZ.resize(raw.nVertexes);
    mesh.edgeVertexesIndexA.resize(raw.nEdges);
    mesh.edgeVertexesIndexB.resize(raw.nEdges);
    // mesh.faceEdgesIndex.resize(raw.nEdges);
    // mesh.cellFacesIndex.resize(raw.nEdges);

    // Cells data
    mesh.cellCentroideX.resize(raw.nCells);
    mesh.cellCentroideY.resize(raw.nCells);
    mesh.cellCentroideZ.resize(raw.nCells);
    mesh.cellVolume.resize(raw.nCells);

    // Faces data
    mesh.faceNormalX.resize(raw.nFaces);
    mesh.faceNormalY.resize(raw.nFaces);
    mesh.faceNormalZ.resize(raw.nFaces);
    mesh.faceCellToCellX.resize(raw.nFaces);
    mesh.faceCellToCellY.resize(raw.nFaces);
    mesh.faceCellToCellZ.resize(raw.nFaces);
    mesh.faceCentroideX.resize(raw.nFaces);
    mesh.faceCentroideY.resize(raw.nFaces);
    mesh.faceCentroideZ.resize(raw.nFaces);
    mesh.faceTangentX.resize(raw.nFaces);
    mesh.faceTangentY.resize(raw.nFaces);
    mesh.faceTangentZ.resize(raw.nFaces);
    mesh.faceArea.resize(raw.nFaces);
    mesh.faceOrthogonalDistance.resize(raw.nFaces);
    mesh.faceCellOwner.resize(raw.nFaces);
    mesh.faceCellNeighbor.resize(raw.nFaces);

    // Edges data
    mesh.edgeNormalX.resize(raw.nEdges);
    mesh.edgeNormalY.resize(raw.nEdges);
    mesh.edgeNormalZ.resize(raw.nEdges);
    mesh.edgeTangentX.resize(raw.nEdges);
    mesh.edgeTangentY.resize(raw.nEdges);
    mesh.edgeTangentZ.resize(raw.nEdges);
    mesh.edgeLength.resize(raw.nEdges);

    // Vertexes data
    // mesh.vertexEdgeNeighbour.
    // mesh.vertexFaceNeighbour
    // mesh.vertexCellNeighbour
}

// ------------------------------

void DeviceMeshBuilder::buildCSRData(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    SparseMatrixCSR<PyDAPS::Index> _faceEdgesIndex;
    SparseMatrixCSR<PyDAPS::Index> _cellFacesIndex;
    const SparseMatrixCSR<PyDAPS::Index> _cellVertexesIndex(raw.cellVertexesIndex);

    _faceEdgesIndex.compressFromAdjacency(raw.faceEdgesIndex);
    _cellFacesIndex.compressFromAdjacency(raw.cellFacesIndex);

    mesh.faceEdgesIndex.nnz = _faceEdgesIndex.nnz();
    mesh.faceEdgesIndex.num_cols = _faceEdgesIndex.numCols();
    mesh.faceEdgesIndex.num_rows = _faceEdgesIndex.numRows();
    mesh.faceEdgesIndex.val = _faceEdgesIndex.values();
    mesh.faceEdgesIndex.col_ind = _faceEdgesIndex.colIndices();
    mesh.faceEdgesIndex.row_ptr = _faceEdgesIndex.rowPtr();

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
    mesh.vertexPositionX = posX;
    mesh.vertexPositionY = posY;
    mesh.vertexPositionZ = posZ;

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
    const int N = raw.nCells;
    const int numBlocks = (N + maxThreads - 1) / maxThreads;

    compute2DCellsData<<<maxThreads, numBlocks>>>(
        thrust::raw_pointer_cast(mesh.vertexPositionX.data()),
        thrust::raw_pointer_cast(mesh.vertexPositionY.data()),
        thrust::raw_pointer_cast(mesh.vertexPositionZ.data()),
        thrust::raw_pointer_cast(mesh.cellVolume.data()),
        thrust::raw_pointer_cast(mesh.cellCentroideX.data()),
        thrust::raw_pointer_cast(mesh.cellCentroideY.data()),
        thrust::raw_pointer_cast(mesh.cellCentroideZ.data()),
        thrust::raw_pointer_cast(mesh.cellVertexesIndex.row_ptr.data()),
        thrust::raw_pointer_cast(mesh.cellVertexesIndex.col_ind.data()),
        thrust::raw_pointer_cast(mesh.cellVertexesIndex.val.data()),
        mesh.cellVertexesIndex.num_rows,
        mesh.cellVertexesIndex.num_cols,
        mesh.cellVertexesIndex.nnz
    );
}

// ------------------------------

void DeviceMeshBuilder::compute3DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw){
    throw std::runtime_error("Les maillages 3D ne sont pas encore supporté sur GPU");
}

// ------------------------------
