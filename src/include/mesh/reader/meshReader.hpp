#pragma once

#include <string>
#include <vector>
#include <array>

#include "type_defs.hpp"
#include "math/sparseMatrixCSR.hpp"

/**
 * Temporary structure to store
 */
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
};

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
    SparseMatrixCSR<unsigned int> faceVertexesIndex;
    SparseMatrixCSR<unsigned int> cellVertexesIndex;
};

struct DeviceMeshConnectivity{
    /*
    
    To Complete
    
    */
};

class MeshReader{
    public:
        virtual ~MeshReader() = default;

        virtual void read(const std::string& filename, RawMeshConnectivity& mesh) = 0;
};