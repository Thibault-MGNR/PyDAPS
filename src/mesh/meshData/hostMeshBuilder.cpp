#include "mesh/meshData/hostMeshBuilder.hpp"

#include <iostream>
#include <limits>

void HostMeshBuilder::allocateMemory(HostMesh& mesh, const RawMesh& raw){
    mesh.nCells = raw.nCells;
    mesh.nFaces = raw.nFaces;
    mesh.nEdges = raw.nEdges;
    mesh.nVertexes = raw.nVertexes;
    mesh.dimension = raw.dimension;

    mesh.cellCentroide.resize(mesh.nCells, Vec3{0.0, 0.0, 0.0});
    mesh.cellVolume.resize(mesh.nCells, 0.0);

    mesh.faceNormal.resize(mesh.nFaces, Vec3{0.0, 0.0, 0.0});
    mesh.faceCellToCell.resize(mesh.nFaces, Vec3{0.0, 0.0, 0.0});
    mesh.faceCentroide.resize(mesh.nFaces, Vec3{0.0, 0.0, 0.0});
    mesh.faceArea.resize(mesh.nFaces, 0.0);
    mesh.faceCellOwner.resize(mesh.nFaces, std::numeric_limits<unsigned int>::max());
    mesh.faceCellNeighbor.resize(mesh.nFaces, std::numeric_limits<unsigned int>::max());

    mesh.edgeNormal.resize(mesh.nEdges, Vec3{0.0, 0.0, 0.0});
    mesh.edgeTangent.resize(mesh.nEdges, Vec3{0.0, 0.0, 0.0});
    mesh.edgeCellToCell.resize(mesh.nEdges, Vec3{0.0, 0.0, 0.0});
    mesh.edgeLength.resize(mesh.nEdges, 0.0);
    mesh.edgeFaceOwner.resize(mesh.nEdges, std::numeric_limits<unsigned int>::max());
    mesh.edgeFaceNeighbor.resize(mesh.nEdges, std::numeric_limits<unsigned int>::max());
}

// ------------------------------

void HostMeshBuilder::buildCSRData(HostMesh& mesh, const RawMesh& raw){
    mesh.faceEdgesIndex.compressToCSR(raw.faceEdgesIndex);
    mesh.cellFacesIndex.compressToCSR(raw.cellFacesIndex);
}

// ------------------------------

void HostMeshBuilder::buildConnectivity(HostMesh& mesh, const RawMesh& raw){

}

// ------------------------------

void HostMeshBuilder::computeGeometry(HostMesh& mesh, const RawMesh& raw){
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

void HostMeshBuilder::compute1DGeometry(HostMesh& mesh, const RawMesh& raw){

}

// ------------------------------

void HostMeshBuilder::compute2DGeometry(HostMesh& mesh, const RawMesh& raw){

}

// ------------------------------

void HostMeshBuilder::compute3DGeometry(HostMesh& mesh, const RawMesh& raw){

}
