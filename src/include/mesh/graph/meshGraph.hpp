#pragma once

#include <vector>
#include <memory>
#include <cstdint>

struct Vertex;
struct Edge;
struct Face;
struct Cell;

struct Vertex{
    uint32_t index;

    std::vector<std::weak_ptr<Edge>> edges_ptr;
};

struct Edge{
    uint32_t index;

    std::vector<std::weak_ptr<Vertex>> vertices_ptr;
    std::vector<std::weak_ptr<Face>> faces_ptr;
};

struct Face{
    uint32_t index;

    std::vector<std::weak_ptr<Edge>> edges_ptr;
    std::vector<std::weak_ptr<Cell>> cells_ptr;
};

struct Cell{
    uint32_t index;

    std::vector<std::weak_ptr<Face>> faces_ptr;
};

class MeshGraph{
    public:
        MeshGraph();

        void addVertex(const uint32_t index);
        void addEdge(const uint32_t index, const std::vector<uint32_t>& verticesLinked);
        void addFace(const uint32_t index, const std::vector<uint32_t>& edgesLinked);
        void addCell(const uint32_t index, const std::vector<uint32_t>& facesLinked);
        
        void addVertices(const std::vector<uint32_t>& indexes);
        void addEdges(const std::vector<uint32_t>& indexes, const std::vector<std::vector<uint32_t>>& verticesLinked);
        void addFaces(const std::vector<uint32_t>& indexes, const std::vector<std::vector<uint32_t>>& edgesLinked);
        void addCells(const std::vector<uint32_t>& indexes, const std::vector<std::vector<uint32_t>>& facesLinked);
        
        void deleteVertex(const uint32_t index);
        void deleteEdge(const uint32_t index);
        void deleteFace(const uint32_t index);
        void deleteCell(const uint32_t index);

        void deleteVertices(const uint32_t index);
        void deleteEdges(const uint32_t index);
        void deleteFaces(const uint32_t index);
        void deleteCells(const uint32_t index);

        bool vertexExists(const uint32_t index) const noexcept;
        bool edgeExists(const uint32_t index) const noexcept;
        bool faceExists(const uint32_t index) const noexcept;
        bool cellExists(const uint32_t index) const noexcept;

        std::weak_ptr<Vertex> findVertex(const uint32_t index) const noexcept;
        std::weak_ptr<Edge> findEdge(const uint32_t index) const noexcept;
        std::weak_ptr<Face> findFace(const uint32_t index) const noexcept;
        std::weak_ptr<Cell> findCell(const uint32_t index) const noexcept;
        
    private:
        uint32_t dimension_;
        std::vector<std::shared_ptr<Vertex>> vertices_;
        std::vector<std::shared_ptr<Edge>> edges_;
        std::vector<std::shared_ptr<Face>> faces_;
        std::vector<std::shared_ptr<Cell>> cells_;
};