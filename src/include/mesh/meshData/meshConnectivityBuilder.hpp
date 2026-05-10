#pragma once

#include "mesh/meshData/rawMeshConnectivity.hpp"

class MeshConnectivityBuilder {
    public:
        virtual ~MeshConnectivityBuilder() = default;

        virtual void build(const RawMeshConnectivity& raw) = 0;
};