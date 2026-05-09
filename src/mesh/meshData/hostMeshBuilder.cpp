#include "mesh/meshData/hostMeshBuilder.hpp"

#include <iostream>
#include <limits>

#include "math/geoUtils.hpp"

void HostMeshBuilder::allocateMemory(HostMesh& mesh, const RawMeshConnectivity& raw){
    mesh.nCells = raw.nCells;
    mesh.nFaces = raw.nFaces;
    mesh.nEdges = raw.nEdges;
    mesh.nVertexes = raw.nVertexes;
    mesh.dimension = raw.dimension;


    mesh.cellCentroide = std::vector<Vec3>(mesh.nCells, Vec3{0.0, 0.0, 0.0});
    mesh.cellCentroide = std::vector<Vec3>(mesh.nCells, Vec3{0.0, 0.0, 0.0});
    mesh.cellVolume = std::vector<Real>(mesh.nCells, 0.0);

    mesh.faceNormal = std::vector<Vec3>(mesh.nFaces, Vec3{0.0, 0.0, 0.0});
    mesh.faceCellToCell = std::vector<Vec3>(mesh.nFaces, Vec3{0.0, 0.0, 0.0});
    mesh.faceCentroide = std::vector<Vec3>(mesh.nFaces, Vec3{0.0, 0.0, 0.0});
    mesh.faceTangent = std::vector<Vec3>(mesh.nFaces, Vec3{0.0, 0.0, 0.0});
    mesh.faceArea = std::vector<Real>(mesh.nFaces, 0.0);
    mesh.faceCellOwner = std::vector<unsigned int>(mesh.nFaces, _UINT_MAX);
    mesh.faceCellNeighbor = std::vector<unsigned int>(mesh.nFaces, _UINT_MAX);

    mesh.edgeNormal = std::vector<Vec3>(mesh.nEdges, Vec3{0.0, 0.0, 0.0});
    mesh.edgeTangent = std::vector<Vec3>(mesh.nEdges, Vec3{0.0, 0.0, 0.0});
    mesh.edgeLength = std::vector<Real>(mesh.nEdges, 0.0);
}

// ------------------------------

void HostMeshBuilder::buildCSRData(HostMesh& mesh, const RawMeshConnectivity& raw){
    mesh.faceEdgesIndex.compressToCSR(raw.faceEdgesIndex);
    mesh.cellFacesIndex.compressToCSR(raw.cellFacesIndex);
}

// ------------------------------

void HostMeshBuilder::buildConnectivity(HostMesh& mesh, const RawMeshConnectivity& raw){
    for (unsigned int cellId = 0; cellId < mesh.nCells; cellId++){
        auto facesOfCell = raw.cellFacesIndex[cellId];
        for (unsigned int faceId : facesOfCell){
            std::cout << faceId << " --> " << mesh.faceCellOwner.size() << std::endl;
            if (mesh.faceCellOwner[faceId] == _UINT_MAX){
                mesh.faceCellOwner[faceId] = cellId;
            } else {
                mesh.faceCellNeighbor[faceId] = cellId;
            }
        }
    }
}

// ------------------------------

void HostMeshBuilder::computeGeometry(HostMesh& mesh, const RawMeshConnectivity& raw){
    mesh.vertexPosition = raw.vertexPosition;
    mesh.edgeVertexesIndex = raw.edgeVertexesIndex;

    switch (mesh.dimension){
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
            throw std::invalid_argument("Erreur HostMeshBuilder : Dimension de maillage non supportée ou non initialisée (doit être 1D, 2D ou 3D).");
    }
}

// ------------------------------

void HostMeshBuilder::compute1DGeometry(HostMesh& mesh, const RawMeshConnectivity& raw){
    throw std::runtime_error("Les maillages en 1D ne sont pas encore supporté");
}

// ------------------------------

void HostMeshBuilder::compute2DGeometry(HostMesh& mesh, const RawMeshConnectivity& raw){
    // Cells
    for(int i = 0; i < mesh.nCells; i++){
        // mesh.cellCentroide[i] = geoUtils::computeCentroid(raw.cellVertexesIndex[i]);
    }

    // Faces

    // Nodes


}

// ------------------------------

void HostMeshBuilder::compute3DGeometry(HostMesh& mesh, const RawMeshConnectivity& raw){
    throw std::runtime_error("Les maillages en 3D ne sont pas encore supporté");
}
