#pragma once

#include <gmsh.h>
#include <unordered_map>

#include "mesh/reader/meshReader.hpp"
#include "type_defs.hpp"
#include "utils/hashUtils.hpp"

namespace PyDAPS::mesh {

class GmshReader : public  MeshReader {
    public:
        GmshReader();
        void read(const std::string& filename, RawMeshConnectivity& mesh) override;

        std::unordered_map<PyDAPS::Index, PyDAPS::Index> gmshToSolverVertexIndex;
        std::unordered_map<PyDAPS::Index, PyDAPS::Index> solverToGmshVertexIndex;

        std::unordered_map<PyDAPS::Index, PyDAPS::Index> cellMap;
        std::unordered_map<std::vector<PyDAPS::Index>, PyDAPS::Index, VectorHash> faceMap;
        std::unordered_map<std::vector<PyDAPS::Index>, PyDAPS::Index, VectorHash> edgeMap;

    private:
        void handleNodes(RawMeshConnectivity& mesh);
        void handleTriangles(
            RawMeshConnectivity& mesh, 
            const std::vector<PyDAPS::Index>& tags, 
            const std::vector<PyDAPS::Index>& nodes);
        void handleTetrahedron(
            RawMeshConnectivity& mesh, 
            const std::vector<PyDAPS::Index>& tags, 
            const std::vector<PyDAPS::Index>& nodes);

        void extract3DElementsMeshConnectivity(
            RawMeshConnectivity& mesh, 
            const std::vector<PyDAPS::Index>& tags, 
            const std::vector<PyDAPS::Index>& nodes,
            const std::vector<std::vector<PyDAPS::Index>>& faces,
            const std::vector<std::vector<std::vector<PyDAPS::Index>>>& edges);
        void extract2DElementsMeshConnectivity(
            RawMeshConnectivity& mesh, 
            const std::vector<PyDAPS::Index>& tags, 
            const std::vector<PyDAPS::Index>& nodes,
            const std::vector<std::vector<PyDAPS::Index>>& edges);

        PyDAPS::Index getCellIndex(PyDAPS::Index GmshCellIndex);
        PyDAPS::Index getFaceIndex(const std::vector<PyDAPS::Index>& face);
        PyDAPS::Index getEdgeIndex(const std::vector<PyDAPS::Index>& edge);
        PyDAPS::Index calculateNodesPerElement(const std::vector<std::vector<PyDAPS::Index>>& subElements) const;
        void addUniqueRelation(std::vector<std::vector<PyDAPS::Index>>& indexMap, PyDAPS::Index parentIndex, PyDAPS::Index childIndex);
        void setFaceVertices(RawMeshConnectivity& mesh, PyDAPS::Index faceIndex, const std::vector<PyDAPS::Index>& faceVertices);
        void setCellVertices(RawMeshConnectivity& mesh, PyDAPS::Index cellIndex, const std::vector<PyDAPS::Index>& cellVertices);
};

}