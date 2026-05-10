#pragma once

#include "mesh/meshData/meshConnectivityBuilder.hpp"
#include "mesh/meshData/hostMeshConnectivity.hpp"

class HostMeshConnectivityBuilder : public MeshConnectivityBuilder {
    public:
        void build(const RawMeshConnectivity& raw) override;
        const HostMeshConnectivity& get() const { return connectivity_; }

    private:
        HostMeshConnectivity connectivity_;
};