#include "mesh/meshData/hostMeshBuilder.hpp"
#include "math/geoUtilsHost.hpp"
#include "math/sparseMatrixCSR.hpp"
#include "type_defs.hpp"
#include <stdexcept>
#include <string>
#include <vector>

namespace PyDAPS::mesh {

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
    mesh.faceCellOwner = std::vector<PyDAPS::Index>(mesh.nFaces, _UINT_MAX);
    mesh.faceCellNeighbor = std::vector<PyDAPS::Index>(mesh.nFaces, _UINT_MAX);
    mesh.faceOrthogonalDistance = std::vector<Real>(mesh.nFaces, 0.0);

    mesh.edgeNormal = std::vector<Vec3>(mesh.nEdges, Vec3{0.0, 0.0, 0.0});
    mesh.edgeTangent = std::vector<Vec3>(mesh.nEdges, Vec3{0.0, 0.0, 0.0});
    mesh.edgeLength = std::vector<Real>(mesh.nEdges, 0.0);
}

// ------------------------------

void HostMeshBuilder::buildCSRData(HostMesh& mesh, const RawMeshConnectivity& raw){
    mesh.faceEdgesIndex.compressFromAdjacency(raw.faceEdgesIndex);
    mesh.cellFacesIndex.compressFromAdjacency(raw.cellFacesIndex);
}

// ------------------------------

void HostMeshBuilder::buildConnectivity(HostMesh& mesh, const RawMeshConnectivity& raw){
    for (PyDAPS::Index cellId = 0; cellId < mesh.nCells; cellId++){
        auto facesOfCell = raw.cellFacesIndex[cellId];
        for (PyDAPS::Index faceId : facesOfCell){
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
    throw std::runtime_error("Les maillages 1D ne sont pas encore supporté sur CPU");
}

// ------------------------------

void HostMeshBuilder::compute2DGeometry(HostMesh& mesh, const RawMeshConnectivity& raw){
    // Cells
    std::vector<Vec3> vertexesPositions;
    vertexesPositions.reserve(10);
    for(int i = 0; i < mesh.nCells; i++){
        vertexesPositions.clear();
        for(int j = 0; j < raw.cellVertexesIndex[i].size(); j++){
            vertexesPositions.push_back(raw.vertexPosition[raw.cellVertexesIndex[i][j]]);
        }

        mesh.cellCentroide[i] = PyDAPS::math::geoUtilsHost::computeCentroid(vertexesPositions);
        mesh.cellVolume[i] = PyDAPS::math::geoUtilsHost::computeArea(vertexesPositions); // En 2D l'aire sert de volume
    }

    // Faces

    for(int i = 0; i < mesh.nFaces; i++){
        const Vec3 vertexAPosition = raw.vertexPosition[raw.faceVertexesIndex[i][0]];
        const Vec3 vertexBPosition = raw.vertexPosition[raw.faceVertexesIndex[i][1]];

        // En 2D l'aire de la face correspond à la longueur de l'arête
        mesh.faceArea[i] = PyDAPS::math::geoUtilsHost::computeLength(std::array<Vec3, 2>{vertexAPosition, vertexBPosition});
        mesh.faceCentroide[i] = PyDAPS::math::geoUtilsHost::computeCentroid(std::vector<Vec3>{vertexAPosition, vertexBPosition});
        
        mesh.faceTangent[i] = vertexBPosition - vertexAPosition;
        mesh.faceTangent[i].x = mesh.faceTangent[i].x / mesh.faceArea[i];
        mesh.faceTangent[i].y = mesh.faceTangent[i].y / mesh.faceArea[i];

        if(mesh.faceCellOwner[i] == _UINT_MAX){
            throw std::domain_error("La face " + std::to_string(i) + " n'a pas de cell d'appartenance");
        }

        if(mesh.faceCellNeighbor[i] == _UINT_MAX){
            mesh.faceCellToCell[i] = mesh.faceCentroide[i] - mesh.cellCentroide[mesh.faceCellOwner[i]];
        } else {
            mesh.faceCellToCell[i] = mesh.cellCentroide[mesh.faceCellNeighbor[i]] - mesh.cellCentroide[mesh.faceCellOwner[i]];
        }

        mesh.faceNormal[i].x = -mesh.faceTangent[i].y;
        mesh.faceNormal[i].y = mesh.faceTangent[i].x;
        if(mesh.faceNormal[i].dot(mesh.faceCellToCell[i]) < 0.0){
            mesh.faceNormal[i] = -mesh.faceNormal[i];
        }

        mesh.faceOrthogonalDistance[i] = mesh.faceNormal[i].dot(mesh.faceCellToCell[i]);
    }

    // Nodes
    mesh.vertexCellNeighbour.compressFromDense(raw.vertexCellsIndex);
    mesh.vertexFaceNeighbour.compressFromDense(raw.vertexFacesIndex);
}

// ------------------------------

void HostMeshBuilder::compute3DGeometry(HostMesh& mesh, const RawMeshConnectivity& raw){
    throw std::runtime_error("Les maillages 3D ne sont pas encore supporté CPU");
}

}