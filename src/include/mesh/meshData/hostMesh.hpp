#pragma once

#include "type_defs.hpp"
#include "mesh/reader/meshReader.hpp"
#include "math/sparseMatrixCSR.hpp"

#include <vector>
#include <array>

/**
 * Classe contenant les données d'un mesh sur le CPU
 * On enregistre les données pour chaque face avec 
 * une architecture du type owner/neighbor sur les faces
 */
class HostMesh{
    public:
    unsigned int nCells;
    unsigned int nFaces;
    unsigned int nEdges;
    unsigned int nVertexes;
    MeshDimension dimension;

    // Raw data
    std::vector<Vec3> vertexPosition;
    SparseMatrixCSR<unsigned int> faceEdgesIndex;
    SparseMatrixCSR<unsigned int> cellFacesIndex;
    std::vector<std::array<unsigned int, 2>> edgeVertexesIndex;

    // Cells data
    std::vector<Vec3> cellCentroide;
    std::vector<Real> cellVolume;

    // Faces data
    std::vector<Vec3> faceNormal;
    std::vector<Vec3> faceCellToCell;
    std::vector<Vec3> faceCentroide;
    std::vector<Real> faceArea;
    std::vector<unsigned int> faceCellOwner;
    std::vector<unsigned int> faceCellNeighbor;

    // Edges data
    std::vector<Vec3> edgeNormal;
    std::vector<Vec3> edgeTangent;
    std::vector<Vec3> edgeCellToCell;
    std::vector<Real> edgeLength;
    std::vector<unsigned int> edgeFaceOwner;
    std::vector<unsigned int> edgeFaceNeighbor;

    // Vertexes data
    SparseMatrixCSR<unsigned int> vertexEdgeNeighbour;
    SparseMatrixCSR<unsigned int> vertexFaceNeighbour;
    SparseMatrixCSR<unsigned int> vertexCellNeighbour;
};
