#include "mesh/reader/gmshReader.hpp"

#include <iostream>
#include <spdlog/spdlog.h>
#include <gmsh.h>
#include <algorithm>
#include <array>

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
    std::vector<std::size_t> nodeTags;
    std::vector<double> nodeCoords;
    std::vector<double> parametricCoords;
    gmsh::model::mesh::getNodes(nodeTags, nodeCoords, parametricCoords);

    for(std::size_t i = 0; i < nodeTags.size(); i++){
        this->gmshToSolverVertexIndex[nodeTags[i]] = i;
        this->solverToGmshVertexIndex[i] = nodeTags[i];
    }

    mesh.vertexPosition.resize(nodeTags.size());
    for (std::size_t i = 0; i < nodeTags.size(); i++){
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
    } catch (...){
        std::cerr << "Impossible d'ouvrir le fichier " << filename << std::endl;
    }

    mesh.dimension = static_cast<MeshDimension>(gmsh::model::getDimension());

    // ------------ Nodes ------------

    handleNodes(mesh);

    // ------------ Elements ------------

    std::vector<int> elementTypes;
    std::vector<std::vector<std::size_t>> elementTags, elementNodeTags;

    gmsh::model::mesh::getElements(elementTypes, elementTags, elementNodeTags, -1, -1);

    // Boucle sur les différents type d'éléments présents dans le maillage
    for (std::size_t i = 0; i < elementTypes.size(); i++){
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

    gmsh::finalize();
}

// ------------------------------

// Associe les index uniques des nœuds (vertices) à une face donnée
void GmshReader::setFaceVertices(RawMeshConnectivity& mesh, unsigned int faceIndex, const std::vector<std::size_t>& faceVertices) {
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
void GmshReader::setCellVertices(RawMeshConnectivity& mesh, unsigned int cellIndex, const std::vector<std::size_t>& cellVertices) {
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
std::size_t GmshReader::calculateNodesPerElement(const std::vector<std::vector<std::size_t>>& subElements) const {
    std::size_t nodesPerElement = 0;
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
void GmshReader::addUniqueRelation(std::vector<std::vector<unsigned int>>& indexMap, unsigned int parentIndex, unsigned int childIndex) {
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
    const std::vector<std::size_t>& tags, 
    const std::vector<std::size_t>& nodes,
    const std::vector<std::vector<std::size_t>>& faces,
    const std::vector<std::vector<std::vector<std::size_t>>>& edges)
    
{
    mesh.nCells += tags.size();
    std::size_t nodesPerElement = calculateNodesPerElement(faces);

    // Pré-allocation pour optimiser les performances
    std::vector<std::size_t> face(faces[0].size(), 0);
    std::vector<std::size_t> edge(2, 0);
    std::vector<std::size_t> cellVertices(nodesPerElement, 0);

    for (std::size_t e = 0; e < tags.size(); e++) {
        unsigned int gmshCellIndex = tags[e];
        unsigned int cellIndex = getCellIndex(gmshCellIndex);
        int nodePadding = e * nodesPerElement;

        for (std::size_t i = 0; i < nodesPerElement; i++) {
            cellVertices[i] = gmshToSolverVertexIndex[nodes[nodePadding + i]];
        }
        setCellVertices(mesh, cellIndex, cellVertices);

        for (std::size_t f = 0; f < faces.size(); f++) {
            
            // 1. Traitement des faces
            for (std::size_t j = 0; j < faces[0].size(); j++) {
                face[j] = gmshToSolverVertexIndex[nodes[nodePadding + faces[f][j]]];
            }
            
            unsigned int faceIndex = getFaceIndex(face);
            setFaceVertices(mesh, faceIndex, face);
            addUniqueRelation(mesh.cellFacesIndex, cellIndex, faceIndex);

            // 2. Traitement des arêtes liées à la face
            for (std::size_t ed = 0; ed < edges[0].size(); ed++) {
                edge[0] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][ed][0]]];
                edge[1] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][ed][1]]];
                
                unsigned int edgeIndex = getEdgeIndex(edge);
                
                // Enregistre l'arête dans la face si elle n'y est pas
                std::size_t currentEdgesCount = mesh.faceEdgesIndex.size() > faceIndex ? mesh.faceEdgesIndex[faceIndex].size() : 0;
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
    const std::vector<std::size_t>& tags, 
    const std::vector<std::size_t>& nodes,
    const std::vector<std::vector<std::size_t>>& edges)
{
    mesh.nCells += tags.size();
    std::size_t nodesPerElement = edges.size();

    std::vector<std::size_t> face(2, 0); /// corresponds to an edge of the mesh
    std::vector<std::size_t> cellVertices(nodesPerElement, 0);

    // Loop over each elements
    for (std::size_t e = 0; e < tags.size(); e++) {
        unsigned int gmshCellIndex = tags[e];
        unsigned int cellIndex = getCellIndex(gmshCellIndex);
        int nodePadding = e * nodesPerElement;

        // fill cellVertices with corresponding nodes indexes
        for (std::size_t i = 0; i < nodesPerElement; i++) {
            cellVertices[i] = gmshToSolverVertexIndex[nodes[nodePadding + i]];
        }

        setCellVertices(mesh, cellIndex, cellVertices);

        for (std::size_t f = 0; f < edges.size(); f++) {
            // En 2D, les "faces" bounding la cellule sont des arêtes (2 noeuds)
            face[0] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][0]]];
            face[1] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][1]]];

            unsigned int faceIndex = getFaceIndex(face);
            setFaceVertices(mesh, faceIndex, face);
            addUniqueRelation(mesh.cellFacesIndex, cellIndex, faceIndex);
        }
    }


}

// ------------------------------

void GmshReader::handleTetrahedron(RawMeshConnectivity& mesh, const std::vector<std::size_t>& tags, const std::vector<std::size_t>& nodes){
    std::vector<std::vector<std::size_t>> faces = {{
        {{0, 2, 3}},
        {{2, 1, 3}},
        {{0, 1, 3}},
        {{0, 2, 1}}
    }};

    std::vector<std::vector<std::vector<std::size_t>>> edges = {{
        {{{{0, 2}}, {{2, 3}}, {{3, 0}}}},
        {{{{2, 1}}, {{1, 3}}, {{3, 2}}}},
        {{{{0, 1}}, {{1, 3}}, {{3, 0}}}},
        {{{{0, 2}}, {{2, 1}}, {{1, 0}}}},
    }};

    extract3DElementsMeshConnectivity(mesh, tags, nodes, faces, edges);
}

// ------------------------------

unsigned int GmshReader::getFaceIndex(const std::vector<std::size_t>& face){
    std::vector<std::size_t> canonicalFace = face;
    std::sort(canonicalFace.begin(), canonicalFace.end());

    if(auto search = faceMap.find(canonicalFace); search != faceMap.end()){
        return faceMap[canonicalFace];
    }

    unsigned int index = faceMap.size();
    faceMap[canonicalFace] = index;
    return index;
}

// ------------------------------

unsigned int GmshReader::getEdgeIndex(const std::vector<std::size_t>& edge){
    std::vector<std::size_t> canonicalEdge = edge;
    std::sort(canonicalEdge.begin(), canonicalEdge.end());

    if(auto search = edgeMap.find(canonicalEdge); search != edgeMap.end()){
        return edgeMap[canonicalEdge];
    }

    unsigned int index = edgeMap.size();
    edgeMap[canonicalEdge] = index;
    return index;
}

// ------------------------------

unsigned int GmshReader::getCellIndex(std::size_t GmshCellIndex){
    if(auto search = cellMap.find(GmshCellIndex); search != cellMap.end()){
        return cellMap[GmshCellIndex];
    }

    unsigned int index = cellMap.size();
    cellMap[GmshCellIndex] = index;
    return index;
}

// ------------------------------

 void GmshReader::handleTriangles(RawMeshConnectivity& mesh, const std::vector<std::size_t>& tags, const std::vector<std::size_t>& nodes){
    std::vector<std::vector<std::size_t>> edges = {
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

// ------------------------------

// ------------------------------