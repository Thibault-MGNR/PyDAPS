#pragma once

#include <gmsh.h>
#include <unordered_map>

#include "mesh/reader/meshReader.hpp"
#include "utils/hashUtils.hpp"

class GmshReader : public  MeshReader {
    public:
        GmshReader();
        void read(const std::string& filename, RawMesh& mesh) override;

        std::unordered_map<std::size_t, unsigned int> gmshToSolverVertexIndex;
        std::unordered_map<std::size_t, unsigned int> solverToGmshVertexIndex;

        std::unordered_map<std::size_t, unsigned int> cellMap;
        std::unordered_map<std::vector<std::size_t>, unsigned int, VectorHash> faceMap;
        std::unordered_map<std::vector<std::size_t>, unsigned int, VectorHash> edgeMap;

    private:
        void handleNodes(RawMesh& mesh);
        void handleTriangles(
            RawMesh& mesh, 
            const std::vector<std::size_t>& tags, 
            const std::vector<std::size_t>& nodes);
        void handleTetrahedron(
            RawMesh& mesh, 
            const std::vector<std::size_t>& tags, 
            const std::vector<std::size_t>& nodes);

        void extract3DElementsMeshConnectivity(
            RawMesh& mesh, 
            const std::vector<std::size_t>& tags, 
            const std::vector<std::size_t>& nodes,
            const std::vector<std::vector<std::size_t>>& faces,
            const std::vector<std::vector<std::vector<std::size_t>>>& edges);
        void extract2DElementsMeshConnectivity(
            RawMesh& mesh, 
            const std::vector<std::size_t>& tags, 
            const std::vector<std::size_t>& nodes,
            const std::vector<std::vector<std::size_t>>& edges);

        unsigned int getCellIndex(std::size_t GmshCellIndex);
        unsigned int getFaceIndex(const std::vector<std::size_t>& face);
        unsigned int getEdgeIndex(const std::vector<std::size_t>& edge);

};