#pragma once

#include "mesh/meshData/hostMesh.hpp"

namespace PyDAPS::mesh {

class GeometryKernel {
public:
    virtual ~GeometryKernel() = default;

    // On passe le HostMesh complet pour avoir accès aux données
    // Note : On utilise const HostMesh& pour les lectures et HostMesh& pour les écritures
    virtual void computeEdgeProperties(HostMesh& mesh) = 0;
    virtual void computeFaceProperties(HostMesh& mesh) = 0;
    virtual void computeCellProperties(HostMesh& mesh) = 0;
};

}