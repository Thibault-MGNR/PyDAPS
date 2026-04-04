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

void GmshReader::handleNodes(RawMesh& mesh){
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

void GmshReader::read(const std::string& filename, RawMesh& mesh){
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

    mesh.nFaces = mesh.faceEdgesIndex.size();
    mesh.nEdges = mesh.edgeVertexesIndex.size();
    mesh.nVertexes = mesh.vertexPosition.size();

    gmsh::finalize();
}

// ------------------------------

void GmshReader::extract3DElementsMeshConnectivity(
    RawMesh& mesh, 
    const std::vector<std::size_t>& tags, 
    const std::vector<std::size_t>& nodes,
    const std::vector<std::vector<std::size_t>>& faces,
    const std::vector<std::vector<std::vector<std::size_t>>>& edges){

    mesh.nCells += tags.size();

    std::size_t nodesPerElement = 0;

    for (const auto& face : faces) {
        auto it = std::max_element(face.begin(), face.end());
        if (it != face.end() && *it > nodesPerElement)
            nodesPerElement = *it;
    }

    nodesPerElement++;

    for(std::size_t e = 0; e < tags.size(); e++){
        unsigned int gmshCellIndex = tags[e];
        unsigned int cellIndex = getCellIndex(gmshCellIndex);

        int nodePadding = e * nodesPerElement;
        std::vector<std::size_t> face = std::vector<std::size_t>(faces[0].size(), 0);
        std::vector<std::size_t> edge = {0, 0};

        for(int f = 0; f < int(faces.size()); f++){
            for(int j = 0; j < int(faces[0].size()); j++){
                face[j] = gmshToSolverVertexIndex[nodes[nodePadding + faces[f][j]]];
            }

            unsigned int faceIndex = getFaceIndex(face);

            if (mesh.cellFacesIndex.size() <= cellIndex)
                mesh.cellFacesIndex.resize(cellIndex + 1);

            if (std::find(mesh.cellFacesIndex[cellIndex].begin(), mesh.cellFacesIndex[cellIndex].end(), faceIndex) == mesh.cellFacesIndex[cellIndex].end()) {
                mesh.cellFacesIndex[cellIndex].push_back(faceIndex);
            }

            for(int ed = 0; ed < int(edges[0].size()); ed++){
                edge[0] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][ed][0]]];
                edge[1] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][ed][1]]];
                unsigned int edgeIndex = getEdgeIndex(edge);

                if (mesh.faceEdgesIndex.size() <= faceIndex)
                    mesh.faceEdgesIndex.resize(faceIndex + 1);

                if (std::find(mesh.faceEdgesIndex[faceIndex].begin(), mesh.faceEdgesIndex[faceIndex].end(), edgeIndex) == mesh.faceEdgesIndex[faceIndex].end()) {
                    mesh.faceEdgesIndex[faceIndex].push_back(edgeIndex);

                    if (mesh.edgeVertexesIndex.size() <= edgeIndex)
                        mesh.edgeVertexesIndex.resize(edgeIndex + 1);

                    mesh.edgeVertexesIndex[edgeIndex][0] = edge[0];
                    mesh.edgeVertexesIndex[edgeIndex][1] = edge[1];
                }
            }
        }
    }
}

// ------------------------------

void GmshReader::extract2DElementsMeshConnectivity(
    RawMesh& mesh, 
    const std::vector<std::size_t>& tags, 
    const std::vector<std::size_t>& nodes,
    const std::vector<std::vector<std::size_t>>& edges){

    mesh.nCells += tags.size();

    std::size_t nodesPerElement = 0;

    for (const auto& edge : edges) {
        auto it = std::max_element(edge.begin(), edge.end());
        if (*it > nodesPerElement)
            nodesPerElement = *it;
    }

    nodesPerElement++;

    std::cout << "edges[0].size(): " << edges[0].size() << std::endl;

    for(std::size_t e = 0; e < tags.size(); e++){
        unsigned int gmshCellIndex = tags[e];
        unsigned int cellIndex = getCellIndex(gmshCellIndex);

        int nodePadding = e * nodesPerElement;
        std::vector<std::size_t> face = std::vector<std::size_t>(2, 0);
        std::vector<std::size_t> edge = {0, 0};

        for(int f = 0; f < int(edges.size()); f++){
            for(int j = 0; j < 2; j++){
                face[j] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][j]]];
            }

            unsigned int faceIndex = getFaceIndex(face);

            if (mesh.cellFacesIndex.size() <= cellIndex)
                mesh.cellFacesIndex.resize(cellIndex + 1);

            if (std::find(mesh.cellFacesIndex[cellIndex].begin(), mesh.cellFacesIndex[cellIndex].end(), faceIndex) == mesh.cellFacesIndex[cellIndex].end()) {
                mesh.cellFacesIndex[cellIndex].push_back(faceIndex);
            }

            edge[0] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][0]]];
            edge[1] = gmshToSolverVertexIndex[nodes[nodePadding + edges[f][1]]];
            unsigned int edgeIndex = getEdgeIndex(edge);

            if (mesh.faceEdgesIndex.size() <= faceIndex)
                mesh.faceEdgesIndex.resize(faceIndex + 1);
        }
    }
}

// ------------------------------

void GmshReader::handleTetrahedron(RawMesh& mesh, const std::vector<std::size_t>& tags, const std::vector<std::size_t>& nodes){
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

 void GmshReader::handleTriangles(RawMesh& mesh, const std::vector<std::size_t>& tags, const std::vector<std::size_t>& nodes){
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