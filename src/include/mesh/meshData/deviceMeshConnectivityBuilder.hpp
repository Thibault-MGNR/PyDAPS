#pragma once

#include "mesh/meshData/meshConnectivityBuilder.hpp"
#include "mesh/meshData/deviceMeshConnectivity.hpp"

class DeviceMeshConnectivityBuilder : public MeshConnectivityBuilder {
    public:
        void build(const RawMeshConnectivity& raw) override;
        const DeviceMeshConnectivity& get() const { return connectivity_; }

    private:
        DeviceMeshConnectivity connectivity_;
};