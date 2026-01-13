#pragma once

#include "type_defs.hpp"
#include "mesh/reader/meshReader.hpp"

#include <vector>
#include <array>

template<typename T>
struct CSR{
    std::vector<T> data;
    std::vector<unsigned int> offsets;

    CSR() {
        offsets.push_back(0);
    }
};

/**
 * Classe contenant les données d'un mesh sur le CPU
 * On enregistre les données pour chaque face avec 
 * une architecture du type owner/neighbor sur les faces
 */
class HostMesh{
    unsigned int nCells;
    unsigned int nFaces;
    unsigned int nEdges;
    unsigned int nVertexes;
    unsigned int dimension;

    // Raw data
    std::vector<Vec3> vertexPosition;
    CSR<unsigned int> faceEdgesIndex;
    CSR<unsigned int> cellFacesIndex;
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
    CSR<unsigned int> vertexEdgeNeighbour;
    CSR<unsigned int> vertexFaceNeighbour;
    CSR<unsigned int> vertexCellNeighbour;
};
