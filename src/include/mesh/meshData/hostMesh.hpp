#pragma once

#include "type_defs.hpp"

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

 namespace PyDAPS::mesh {

struct HostMesh{
    PyDAPS::Index nCells;
    PyDAPS::Index nFaces;
    PyDAPS::Index nEdges;
    PyDAPS::Index nVertexes;
    MeshDimension dimension;

    // Raw data
    std::vector<Vec3> vertexPosition;
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> faceEdgesIndex;
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> cellFacesIndex;
    std::vector<std::array<PyDAPS::Index, 2>> edgeVertexesIndex;
    // add cellVertexesIndex

    // Cells data
    std::vector<Vec3> cellCentroide;
    std::vector<Real> cellVolume;

    // Faces data
    std::vector<Vec3> faceNormal;
    std::vector<Vec3> faceCellToCell;
    std::vector<Vec3> faceCentroide;
    std::vector<Vec3> faceTangent;  // Only use in 2D
    std::vector<Real> faceArea;
    std::vector<Real> faceOrthogonalDistance;
    std::vector<PyDAPS::Index> faceCellOwner;
    std::vector<PyDAPS::Index> faceCellNeighbor;

    // Edges data
    std::vector<Vec3> edgeNormal;
    std::vector<Vec3> edgeTangent;
    std::vector<Real> edgeLength;

    // Vertexes data
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> vertexEdgeNeighbour;
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> vertexFaceNeighbour;
    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> vertexCellNeighbour;
};

 }