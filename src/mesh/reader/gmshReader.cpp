#include "mesh/reader/gmshReader.hpp"
#include "mesh/reader/gmshUtils.hpp"
#include "type_defs.hpp"

#include <exception>
#include <iostream>
#include <spdlog/spdlog.h>
#include <gmsh.h>
#include <algorithm>

enum class GmshElementType : int
{
    LINE_2N                   = 1,
    TRIANGLE_3N               = 2,
    QUADRANGLE_4N             = 3,
    TETRAHEDRON_4N            = 4,
    HEXAHEDRON_8N             = 5,
    PRISM_6N                  = 6,
    PYRAMID_5N                = 7,
    POINT_1N                  = 15
};

// ------------------------------

GmshReader::GmshReader(){

}

// ------------------------------

void GmshReader::handleNodes(RawMeshConnectivity& mesh){
    std::vector<std::size_t> _nodeTags;
    std::vector<PyDAPS::Index> nodeTags;
    std::vector<double> nodeCoords;
    std::vector<double> parametricCoords;
    gmsh::model::mesh::getNodes(_nodeTags, nodeCoords, parametricCoords);

    nodeTags = PyDAPS::convert_gmsh_tags(_nodeTags);

    for(PyDAPS::Index i = 0; i < nodeTags.size(); i++){
        this->gmshToSolverVertexIndex[nodeTags[i]] = i;
        this->solverToGmshVertexIndex[i] = nodeTags[i];
    }

    mesh.vertexPosition.resize(nodeTags.size());
    for (PyDAPS::Index i = 0; i < nodeTags.size(); i++){
        mesh.vertexPosition[i].x = nodeCoords[i*3];
        mesh.vertexPosition[i].y = nodeCoords[i*3 + 1];
        mesh.vertexPosition[i].z = nodeCoords[i*3 + 2];
    }
}

// ------------------------------

void GmshReader::read(const std::string& filename, RawMeshConnectivity& mesh){
    gmsh::initialize();

    try {
        gmsh::open(filename);
    } catch (std::exception& e){
        std::cerr << "Impossible d'ouvrir le fichier " << filename << "raison : " << e.what() << std::endl;
    }

    mesh.dimension = static_cast<MeshDimension>(gmsh::model::getDimension());

    // ------------ Nodes ------------

    handleNodes(mesh);

    // ------------ Elements ------------

    std::vector<int> elementTypes;
    std::vector<std::vector<std::size_t>> _elementTags, _elementNodeTags;
    std::vector<std::vector<PyDAPS::Index>> elementTags, elementNodeTags;

    gmsh::model::mesh::getElements(elementTypes, _elementTags, _elementNodeTags, -1, -1);
    
    elementTags.reserve(_elementTags.size());
    elementNodeTags.reserve(_elementNodeTags.size());

    for(int i = 0; i < elementTags.size(); i++){
        elementTags.push_back(PyDAPS::convert_gmsh_tags(_elementTags[i]));
    }

    for(int i = 0; i < elementNodeTags.size(); i++){
        elementTags.push_back(PyDAPS::convert_gmsh_tags(_elementNodeTags[i]));
    }

    // Boucle sur les différents type d'éléments présents dans le maillage
    for (PyDAPS::Index i = 0; i < elementTypes.size(); i++){
        int type = elementTypes[i];
        const auto &tags = elementTags[i];
        const auto &nodes = elementNodeTags[i];

        switch (static_cast<GmshElementType>(type)){
            case GmshElementType::LINE_2N:
                /* code */
                std::cout << "LINE_2N" << std::endl;
                break;
            
            case GmshElementType::TRIANGLE_3N:
                /* code */
                handleTriangles(mesh, tags, nodes);
                break;
            
            case GmshElementType::QUADRANGLE_4N:
                /* code */
                std::cout << "QUADRANGLE_4N" << std::endl;
                break;
            
            case GmshElementType::TETRAHEDRON_4N:
                handleTetrahedron(mesh, tags, nodes);
                break;

            case GmshElementType::HEXAHEDRON_8N:
                /* code */
                std::cout << "HEXAHEDRON_8N" << std::endl;
                break;

            case GmshElementType::PRISM_6N:
                /* code */
                std::cout << "PRISM_6N" << std::endl;
                break;

            case GmshElementType::PYRAMID_5N:
                /* code */
                std::cout << "PYRAMID_5N" << std::endl;
                break;

            case GmshElementType::POINT_1N:
                /* code */
                std::cout << "POINT_1N" << std::endl;
                break;
            
            default:
                std::cerr << "Type: " << type << " n'est pas traité" << std::endl;
                break;
        }
    }

    mesh.nFaces = mesh.faceVertexesIndex.size();
    mesh.nEdges = mesh.edgeVertexesIndex.size();
    mesh.nVertexes = mesh.vertexPosition.size();

    computeInverseConnectivity(mesh);

    gmsh::finalize();
}

// ------------------------------

// Associe les index uniques des nœuds (vertices) à une face donnée
void GmshReader::setFaceVertices(RawMeshConnectivity& mesh, PyDAPS::Index faceIndex, const std::vector<PyDAPS::Index>& faceVertices) {
    if (mesh.faceVertexesIndex.size() <= faceIndex) {
        mesh.faceVertexesIndex.resize(faceIndex + 1);
    }
    
    // Si la liste des nœuds pour cette face est vide, on l'initialise
    if (mesh.faceVertexesIndex[faceIndex].empty()) {
        // Copie des index des nœuds constituant la face
        mesh.faceVertexesIndex[faceIndex] = faceVertices;
    }
}

// ------------------------------

// Associe les index uniques des nœuds (vertices) à une cellule donnée
void GmshReader::setCellVertices(RawMeshConnectivity& mesh, PyDAPS::Index cellIndex, const std::vector<PyDAPS::Index>& cellVertices) {
    if (mesh.cellVertexesIndex.size() <= cellIndex) {
        mesh.cellVertexesIndex.resize(cellIndex + 1);
    }
    
    // Si la liste des nœuds pour cette cellule est vide, on l'initialise
    if (mesh.cellVertexesIndex[cellIndex].empty()) {
        mesh.cellVertexesIndex[cellIndex] = cellVertices;
    }
}

// ------------------------------

// Calcule le nombre de noeuds par élément en trouvant l'index maximum + 1
PyDAPS::Index GmshReader::calculateNodesPerElement(const std::vector<std::vector<PyDAPS::Index>>& subElements) const {
    PyDAPS::Index nodesPerElement = 0;
    for (const auto& subEl : subElements) {
        auto it = std::max_element(subEl.begin(), subEl.end());
        if (it != subEl.end() && *it > nodesPerElement) {
            nodesPerElement = *it;
        }
    }
    return nodesPerElement + 1;
}

// ------------------------------

// Ajoute un sous-index à un index principal uniquement s'il n'existe pas déjà
void GmshReader::addUniqueRelation(std::vector<std::vector<PyDAPS::Index>>& indexMap, PyDAPS::Index parentIndex, PyDAPS::Index childIndex) {
    if (indexMap.size() <= parentIndex) {
        indexMap.resize(parentIndex + 1);
    }
    auto& children = indexMap[parentIndex];
    if (std::find(children.begin(), children.end(), childIndex) == children.end()) {
        children.push_back(childIndex);
    }
}

// ------------------------------

void GmshReader::extract3DElementsMeshConnectivity(
    RawMeshConnectivity& mesh, 
    const std::vector<PyDAPS::Index>& tags, 
    const std::vector<PyDAPS::Index>& nodes,
    const std::vector<std::vector<PyDAPS::Index>>& faces,
    const std::vector<std::vector<std::vector<PyDAPS::Index>>>& edges)
    
{
    mesh.nCells += tags.size();
    PyDAPS::Index nodesPerElement = calculateNodesPerElement(faces);

    // Pré-allocation pour optimiser les performances
    std::vector<PyDAPS::Index> face(faces[0].size(), 0);
    std::vector<PyDAPS::Index> edge(2, 0);
    std::vector<PyDAPS::Index> cellVertices(nodesPerElement, 0);

    for (PyDAPS::Index e = 0; e < tags.size(); e++) {
        PyDAPS::Index gmshCellIndex = tags[e];
        PyDAPS::Index cellIndex = getCellIndex(gmshCellIndex);
        int nodePadding = e * nodesPerElement;

        for (PyDAPS::Index i = 0; i < nodesPerElement; i++) {
            cellVertices[i] = gmshToSolverVertexIndex[nodes[nodePadding + i]];
        }
        setCellVertices(mesh, cellIndex, cellVertices);

        for (PyDAPS::Index f = 0; f < faces.size(); f++) {
            
            // 1. Traitement des faces
            for (PyDAPS::Index j = 0; j < faces[0].size(); j++) {
                face[j] = gmshToSolverVertexIndex[nodes[nodePadding + faces[f][j]]];
            }
            
            PyDAPS::Index faceIndex = getFaceIndex(face);
            setFaceVertices(mesh, faceIndex, face);
            addUniqueRelation(mesh.cellFacesIndex, cellIndex, faceIndex);

            // 2. Traitement des arêtes liées à la face
            for (PyDAPS::Index ed = 0; ed < edges[0].size(); ed++) {
                edge[0] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][ed][0]]];
                edge[1] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][ed][1]]];
                
                PyDAPS::Index edgeIndex = getEdgeIndex(edge);
                
                // Enregistre l'arête dans la face si elle n'y est pas
                PyDAPS::Index currentEdgesCount = mesh.faceEdgesIndex.size() > faceIndex ? mesh.faceEdgesIndex[faceIndex].size() : 0;
                addUniqueRelation(mesh.faceEdgesIndex, faceIndex, edgeIndex);
                
                // Si la taille a augmenté, c'est que l'arête a été ajoutée. On initialise donc ses sommets.
                if (mesh.faceEdgesIndex[faceIndex].size() > currentEdgesCount) {
                    if (mesh.edgeVertexesIndex.size() <= edgeIndex) {
                        mesh.edgeVertexesIndex.resize(edgeIndex + 1);
                    }
                    mesh.edgeVertexesIndex[edgeIndex][0] = edge[0];
                    mesh.edgeVertexesIndex[edgeIndex][1] = edge[1];
                }
            }
        }
    }
}

// ------------------------------

void GmshReader::extract2DElementsMeshConnectivity(
    RawMeshConnectivity& mesh, 
    const std::vector<PyDAPS::Index>& tags, 
    const std::vector<PyDAPS::Index>& nodes,
    const std::vector<std::vector<PyDAPS::Index>>& edges)
{
    mesh.nCells += tags.size();
    PyDAPS::Index nodesPerElement = edges.size();

    std::vector<PyDAPS::Index> face(2, 0); /// corresponds to an edge of the mesh
    std::vector<PyDAPS::Index> cellVertices(nodesPerElement, 0);

    // Loop over each elements
    for (PyDAPS::Index e = 0; e < tags.size(); e++) {
        PyDAPS::Index gmshCellIndex = tags[e];
        PyDAPS::Index cellIndex = getCellIndex(gmshCellIndex);
        int nodePadding = e * nodesPerElement;

        // fill cellVertices with corresponding nodes indexes
        for (PyDAPS::Index i = 0; i < nodesPerElement; i++) {
            cellVertices[i] = gmshToSolverVertexIndex[nodes[nodePadding + i]];
        }

        setCellVertices(mesh, cellIndex, cellVertices);

        for (PyDAPS::Index f = 0; f < edges.size(); f++) {
            // En 2D, les "faces" bounding la cellule sont des arêtes (2 noeuds)
            face[0] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][0]]];
            face[1] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][1]]];

            PyDAPS::Index faceIndex = getFaceIndex(face);
            setFaceVertices(mesh, faceIndex, face);
            addUniqueRelation(mesh.cellFacesIndex, cellIndex, faceIndex);
        }
    }


}

// ------------------------------

void GmshReader::handleTetrahedron(RawMeshConnectivity& mesh, const std::vector<PyDAPS::Index>& tags, const std::vector<PyDAPS::Index>& nodes){
    std::vector<std::vector<PyDAPS::Index>> faces = {{
        {{0, 2, 3}},
        {{2, 1, 3}},
        {{0, 1, 3}},
        {{0, 2, 1}}
    }};

    std::vector<std::vector<std::vector<PyDAPS::Index>>> edges = {{
        {{{{0, 2}}, {{2, 3}}, {{3, 0}}}},
        {{{{2, 1}}, {{1, 3}}, {{3, 2}}}},
        {{{{0, 1}}, {{1, 3}}, {{3, 0}}}},
        {{{{0, 2}}, {{2, 1}}, {{1, 0}}}},
    }};

    extract3DElementsMeshConnectivity(mesh, tags, nodes, faces, edges);
}

// ------------------------------

PyDAPS::Index GmshReader::getFaceIndex(const std::vector<PyDAPS::Index>& face){
    std::vector<PyDAPS::Index> canonicalFace = face;
    std::sort(canonicalFace.begin(), canonicalFace.end());

    if(auto search = faceMap.find(canonicalFace); search != faceMap.end()){
        return faceMap[canonicalFace];
    }

    PyDAPS::Index index = faceMap.size();
    faceMap[canonicalFace] = index;
    return index;
}

// ------------------------------

PyDAPS::Index GmshReader::getEdgeIndex(const std::vector<PyDAPS::Index>& edge){
    std::vector<PyDAPS::Index> canonicalEdge = edge;
    std::sort(canonicalEdge.begin(), canonicalEdge.end());

    if(auto search = edgeMap.find(canonicalEdge); search != edgeMap.end()){
        return edgeMap[canonicalEdge];
    }

    PyDAPS::Index index = edgeMap.size();
    edgeMap[canonicalEdge] = index;
    return index;
}

// ------------------------------

PyDAPS::Index GmshReader::getCellIndex(PyDAPS::Index GmshCellIndex){
    if(auto search = cellMap.find(GmshCellIndex); search != cellMap.end()){
        return cellMap[GmshCellIndex];
    }

    PyDAPS::Index index = cellMap.size();
    cellMap[GmshCellIndex] = index;
    return index;
}

// ------------------------------

 void GmshReader::handleTriangles(RawMeshConnectivity& mesh, const std::vector<PyDAPS::Index>& tags, const std::vector<PyDAPS::Index>& nodes){
    std::vector<std::vector<PyDAPS::Index>> edges = {
        {{0, 1}}, 
        {{1, 2}}, 
        {{2, 0}}
    };

    extract2DElementsMeshConnectivity(mesh, tags, nodes, edges);
}

// ------------------------------

// ------------------------------

// ------------------------------

// ------------------------------