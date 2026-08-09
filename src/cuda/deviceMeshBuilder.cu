#include "mesh/meshData/deviceMeshBuilder.hpp"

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

}

// ------------------------------

void DeviceMeshBuilder::buildConnectivity(DeviceMesh& mesh, const RawMeshConnectivity& raw){

}

// ------------------------------

void DeviceMeshBuilder::computeGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw){

}

// ------------------------------

void DeviceMeshBuilder::compute1DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw){

}

// ------------------------------

void DeviceMeshBuilder::compute2DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw){

}

// ------------------------------

void DeviceMeshBuilder::compute3DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw){

}

// ------------------------------
