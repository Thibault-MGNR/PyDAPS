#pragma once

#include <gmsh.h>
#include <unordered_map>

#include "mesh/reader/meshReader.hpp"
#include "utils/hashUtils.hpp"

class GmshReader : public  MeshReader {
    public:
        GmshReader();
        void read(const std::string& filename, RawMeshConnectivity& mesh) override;

        std::unordered_map<std::size_t, unsigned int> gmshToSolverVertexIndex;
        std::unordered_map<std::size_t, unsigned int> solverToGmshVertexIndex;

        std::unordered_map<std::size_t, unsigned int> cellMap;
        std::unordered_map<std::vector<std::size_t>, unsigned int, VectorHash> faceMap;
        std::unordered_map<std::vector<std::size_t>, unsigned int, VectorHash> edgeMap;

    private:
        void handleNodes(RawMeshConnectivity& mesh);
        void handleTriangles(
            RawMeshConnectivity& mesh, 
            const std::vector<std::size_t>& tags, 
            const std::vector<std::size_t>& nodes);
        void handleTetrahedron(
            RawMeshConnectivity& mesh, 
            const std::vector<std::size_t>& tags, 
            const std::vector<std::size_t>& nodes);

        void extract3DElementsMeshConnectivity(
            RawMeshConnectivity& mesh, 
            const std::vector<std::size_t>& tags, 
            const std::vector<std::size_t>& nodes,
            const std::vector<std::vector<std::size_t>>& faces,
            const std::vector<std::vector<std::vector<std::size_t>>>& edges);
        void extract2DElementsMeshConnectivity(
            RawMeshConnectivity& mesh, 
            const std::vector<std::size_t>& tags, 
            const std::vector<std::size_t>& nodes,
            const std::vector<std::vector<std::size_t>>& edges);

        unsigned int getCellIndex(std::size_t GmshCellIndex);
        unsigned int getFaceIndex(const std::vector<std::size_t>& face);
        unsigned int getEdgeIndex(const std::vector<std::size_t>& edge);
        std::size_t calculateNodesPerElement(const std::vector<std::vector<std::size_t>>& subElements) const;
        void addUniqueRelation(std::vector<std::vector<unsigned int>>& indexMap, unsigned int parentIndex, unsigned int childIndex);
        void setFaceVertices(RawMeshConnectivity& mesh, unsigned int faceIndex, const std::vector<std::size_t>& faceVertices);
        void setCellVertices(RawMeshConnectivity& mesh, unsigned int cellIndex, const std::vector<std::size_t>& cellVertices);
};