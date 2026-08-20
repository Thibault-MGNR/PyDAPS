#include "mesh/reader/meshReader.hpp"

namespace PyDAPS::mesh {

void MeshReader::computeInverseConnectivity(RawMeshConnectivity& mesh){
    // --- vertexEdgesIndex : pour chaque arête, ses 2 sommets pointent vers elle ---
    mesh.vertexEdgesIndex.assign(mesh.nVertexes, {});
    for (std::size_t e = 0; e < mesh.edgeVertexesIndex.size(); ++e)
        for (PyDAPS::Index v : mesh.edgeVertexesIndex[e])
            mesh.vertexEdgesIndex[v].push_back(e);

    // --- edgeFacesIndex : pour chaque face, ses arêtes pointent vers elle ---
    mesh.edgeFacesIndex.assign(mesh.nEdges, {});
    for (std::size_t f = 0; f < mesh.faceEdgesIndex.size(); ++f)
        for (PyDAPS::Index e : mesh.faceEdgesIndex[f])
            mesh.edgeFacesIndex[e].push_back(f);

    // --- faceCellsIndex : pour chaque cellule, ses faces pointent vers elle ---
    mesh.faceCellsIndex.assign(mesh.nFaces, {});
    for (std::size_t c = 0; c < mesh.cellFacesIndex.size(); ++c)
        for (PyDAPS::Index f : mesh.cellFacesIndex[c])
            mesh.faceCellsIndex[f].push_back(c);

    // --- vertexFacesIndex : pour chaque face, ses sommets pointent vers elle ---
    mesh.vertexFacesIndex.assign(mesh.nVertexes, {});
    for (std::size_t f = 0; f < mesh.faceVertexesIndex.size(); ++f)
        for (std::size_t v : mesh.faceVertexesIndex[f])
            mesh.vertexFacesIndex[v].push_back(f);

    // --- vertexCellsIndex : pour chaque cellule, ses sommets pointent vers elle ---
    mesh.vertexCellsIndex.assign(mesh.nVertexes, {});
    for (std::size_t c = 0; c < mesh.cellVertexesIndex.size(); ++c)
        for (std::size_t v : mesh.cellVertexesIndex[c])
            mesh.vertexCellsIndex[v].push_back(c);
}

// ------------------------------

}