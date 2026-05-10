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
 * 
 * =========================================================================================
 * | Entité FVM | Rôle dans le solveur        | Géométrie 2D        | Géométrie 3D         |
 * |------------|-----------------------------|---------------------|----------------------|
 * | Cell       | Volume de contrôle (stocke) | Polygone (Surface)  | Polyèdre (Volume)    |
 * | Face       | Interface de flux           | Segment (Ligne)     | Polygone (Surface)   |
 * | Edge       | Contour de l'interface      | N/A (Ignoré en 2D)  | Segment (Ligne)      |
 * | Vertex     | Nœud spatial absolu         | Point (0D)          | Point (0D)           |
 * =========================================================================================
 */
struct HostMesh{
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
    std::vector<Vec3> faceTangent;  // Only use in 2D
    std::vector<Real> faceArea;
    std::vector<unsigned int> faceCellOwner;
    std::vector<unsigned int> faceCellNeighbor;

    // Edges data
    std::vector<Vec3> edgeNormal;
    std::vector<Vec3> edgeTangent;
    std::vector<Real> edgeLength;

    // Vertexes data
    SparseMatrixCSR<unsigned int> vertexEdgeNeighbour;
    SparseMatrixCSR<unsigned int> vertexFaceNeighbour;
    SparseMatrixCSR<unsigned int> vertexCellNeighbour;
};
