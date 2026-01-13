#include "mesh/meshData/meshGraph.hpp"

#include <limits>
#include <stdexcept>
#include <vector>


/** Règles de suppression
 * 
 * Tout vertex isolé
 * Tout edges ayant moins de 2 vertexes
 * 
 * 
 */

// ------------------------------

MeshGraph::MeshGraph(){
    this->dimension_ = std::numeric_limits<uint32_t>::max();
}

// ------------------------------

void MeshGraph::addVertex(const uint32_t index){
    if(this->dimension_ == std::numeric_limits<uint32_t>::max())
        this->dimension_ = 0;
    
    if(!vertexExists(index)){
        Vertex vertex;
        vertex.index = index;
        this->vertices_.push_back(std::make_shared<Vertex>(vertex));
    } else {
        throw std::invalid_argument("Vertex index already exists");
    }
}

// ------------------------------

void MeshGraph::addVertices(const std::vector<uint32_t>& indexes){
    for(std::size_t i = 0; i < indexes.size(); i++){
        const uint32_t index = indexes[i];
        addVertex(index);
    }
}

// ------------------------------

void MeshGraph::addEdge(const uint32_t index, const std::vector<uint32_t>& verticesLinked){
    if(verticesLinked.size() != 2)
        throw std::invalid_argument("An edge connects two vertices");
    
    if(!(vertexExists(verticesLinked[0]) && vertexExists(verticesLinked[1])))
        throw std::invalid_argument("Unknown vertex indices");
    
    if(!edgeExists(index)){
        auto edge_ptr = std::make_shared<Edge>();
        this->edges_.push_back(edge_ptr);

        edge_ptr->index = index;

        for(std::size_t i = 0; i < verticesLinked.size(); i++){
            auto vertex_sptr = findVertex(verticesLinked[i]).lock();

            edge_ptr->vertices_ptr.push_back(vertex_sptr);
            vertex_sptr->edges_ptr.push_back(edge_ptr);
        }

    } else {
        throw std::invalid_argument("Edge index already exists");
    }

    if(this->dimension_ < 1)
        this->dimension_ = 1;
}

// ------------------------------

void MeshGraph::addEdges(const std::vector<uint32_t>& indexes, const std::vector<std::vector<uint32_t>>& verticesLinked){
    if(indexes.size() != verticesLinked.size())
        throw std::invalid_argument("Each edge must be connected to two vertices");

    for(std::size_t i = 0; i < indexes.size(); i++){
        const uint32_t index = indexes[i];
        addEdge(index, verticesLinked[i]);
    }
}

// ------------------------------

void MeshGraph::addFace(const uint32_t index, const std::vector<uint32_t>& edgesLinked){
    if(edgesLinked.size() < 3)
        throw std::invalid_argument("A face must be connected to at least three edges");
    
    for(std::size_t i = 0; i < edgesLinked.size(); i++){
        if(!edgeExists(edgesLinked[i]))
            throw std::invalid_argument("Unknown edge index");
    }
    
    if(!faceExists(index)){
        auto face_ptr = std::make_shared<Face>();
        this->faces_.push_back(face_ptr);

        face_ptr->index = index;

        for(std::size_t i = 0; i < edgesLinked.size(); i ++){
            auto edge_sptr = findEdge(edgesLinked[i]).lock();

            face_ptr->edges_ptr.push_back(edge_sptr);
            edge_sptr->faces_ptr.push_back(face_ptr);
        }

    } else {
        throw std::invalid_argument("Face index already exists");
    }

    if(this->dimension_ < 2)
        this->dimension_ = 2;
}

// ------------------------------

void MeshGraph::addFaces(const std::vector<uint32_t>& indexes, const std::vector<std::vector<uint32_t>>& edgesLinked){
    if(indexes.size() != edgesLinked.size())
        throw std::invalid_argument("Each face must be connected to at least three edges");

    for(std::size_t i = 0; i < indexes.size(); i++){
        const uint32_t index = indexes[i];
        addFace(index, edgesLinked[i]);
    }
}

// ------------------------------

void MeshGraph::addCell(const uint32_t index, const std::vector<uint32_t>& facesLinked){
    if(facesLinked.size() < 4)
        throw std::invalid_argument("A cell must be connected to at least four faces");
    
    for(std::size_t i = 0; i < facesLinked.size(); i++){
        if(!faceExists(facesLinked[i]))
            throw std::invalid_argument("Unknown face index");
    }
    
    if(!cellExists(index)){
        auto cell_ptr = std::make_shared<Cell>();
        this->cells_.push_back(cell_ptr);

        cell_ptr->index = index;
        
        for(std::size_t i = 0; i < facesLinked.size(); i ++){
            auto face_sptr = findFace(facesLinked[i]).lock();

            face_sptr->cells_ptr.push_back(cell_ptr);
            cell_ptr->faces_ptr.push_back(face_sptr);
        }

    } else {
        throw std::invalid_argument("Cell index already exists");
    }

    if(this->dimension_ < 3)
        this->dimension_ = 3;

}

// ------------------------------

void MeshGraph::addCells(const std::vector<uint32_t>& indexes, const std::vector<std::vector<uint32_t>>& facesLinked){
    if(indexes.size() != facesLinked.size())
        throw std::invalid_argument("Each cell must be connected to at least four faces");

    for(std::size_t i = 0; i < indexes.size(); i++){
        const uint32_t index = indexes[i];
        addCell(index, facesLinked[i]);
    }
}

// ------------------------------

bool MeshGraph::vertexExists(const uint32_t index) const noexcept{
    for(std::size_t i = 0; i < this->vertices_.size(); i++){
        const auto vertex = this->vertices_[i];
        if(vertex->index == index){
            return true;
        }
    }
    return false;
}

// ------------------------------

bool MeshGraph::edgeExists(const uint32_t index) const noexcept{
    for(std::size_t i = 0; i < this->edges_.size(); i++){
        const auto edge = this->edges_[i];
        if(edge->index == index){
            return true;
        }
    }
    return false;
}

// ------------------------------

bool MeshGraph::faceExists(const uint32_t index) const noexcept{
    for(std::size_t i = 0; i < this->faces_.size(); i++){
        const auto face = this->faces_[i];
        if(face->index == index){
            return true;
        }
    }
    return false;
}

// ------------------------------

bool MeshGraph::cellExists(const uint32_t index) const noexcept{
    for(std::size_t i = 0; i < this->cells_.size(); i++){
        const auto cell = this->cells_[i];
        if(cell->index == index){
            return true;
        }
    }
    return false;
}

// ------------------------------

std::weak_ptr<Vertex> MeshGraph::findVertex(const uint32_t index) const noexcept{
    for(std::size_t i = 0; i < this->vertices_.size(); i++){
        const auto& vertex = this->vertices_[i];
        if (vertex->index == index){
            return vertex;
        }
    }

    return {};
}

// ------------------------------

std::weak_ptr<Edge> MeshGraph::findEdge(const uint32_t index) const noexcept{
    for(std::size_t i = 0; i < this->edges_.size(); i++){
        const auto& edge = this->edges_[i];
        if (edge->index == index){
            return edge;
        }
    }

    return {};
}

// ------------------------------

std::weak_ptr<Face> MeshGraph::findFace(const uint32_t index) const noexcept{
    for(std::size_t i = 0; i < this->faces_.size(); i++){
        const auto& face = this->faces_[i];
        if (face->index == index){
            return face;
        }
    }

    return {};
}

// ------------------------------

std::weak_ptr<Cell> MeshGraph::findCell(const uint32_t index) const noexcept{
    for(std::size_t i = 0; i < this->cells_.size(); i++){
        const auto& cell = this->cells_[i];
        if (cell->index == index){
            return cell;
        }
    }

    return {};
}

// ------------------------------

// void MeshGraph::deleteVertex(uint32_t index) {
//     if (auto vertex = findVertex(index).lock()) {
//         for (auto& weak_edge : vertex->edges_ptr)
//             if (auto edge = weak_edge.lock())
//                 std::erase_if(this->edges_, [&](const auto& e){ return e->index == edge->index;});
//     }

//     std::erase_if(this->vertices_, [&](const auto& v){ return v->index == index; });
// }

// ------------------------------

// void MeshGraph::deleteEdge(const uint32_t index){
//     if (auto edge = findEdge(index).lock()) {
//         for (auto& weak_face : edge->faces_ptr)
//             if (auto face = weak_face.lock())
//                 std::erase_if(this->faces_, [&](const auto& f){ return f->index == face->index;});
        
//         for (auto& weak_vertex : edge->vertices_ptr)
//             if (auto vertex = weak_vertex.lock())
//                 std::erase_if(this->faces_, [&](const auto& f){ return f->index == face->index;});
//     }

//     std::erase_if(this->edges_, [&](const auto& v){ return v->index == index;});
// }

// ------------------------------

// void MeshGraph::deleteFace(const uint32_t index){

// }

// ------------------------------

// void MeshGraph::deleteCell(const uint32_t index){

// }

// ------------------------------

void MeshGraph::_delVertex(const uint32_t index){
    for(int i = 0; i < this->vertices_.size(); i++){
        if(this->vertices_[i]->index == index){
            this->vertices_.erase(this->vertices_.begin() + i);
            return;
        }
    }
}

// ------------------------------

void MeshGraph::_delEdge(const uint32_t index){
    for(int i = 0; i < this->edges_.size(); i++){
        if(this->edges_[i]->index == index){
            this->edges_.erase(this->edges_.begin() + i);
            return;
        }
    }
}

// ------------------------------

void MeshGraph::_delFace(const uint32_t index){
    for(int i = 0; i < this->faces_.size(); i++){
        if(this->faces_[i]->index == index){
            this->faces_.erase(this->faces_.begin() + i);
            return;
        }
    }
}

// ------------------------------

void MeshGraph::_delCell(const uint32_t index){
    for(int i = 0; i < this->cells_.size(); i++){
        if(this->cells_[i]->index == index){
            this->cells_.erase(this->cells_.begin() + i);
            return;
        }
    }
}

// ------------------------------


