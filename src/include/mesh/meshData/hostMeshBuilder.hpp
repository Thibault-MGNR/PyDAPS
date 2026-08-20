#pragma once

#include "mesh/meshData/hostMesh.hpp"
#include "mesh/meshData/rawMeshConnectivity.hpp"

namespace PyDAPS::mesh {

class HostMeshBuilder {
    public:
        static HostMesh buildFromRaw(const RawMeshConnectivity& raw){
            HostMesh mesh;
        
            allocateMemory(mesh, raw);
            buildCSRData(mesh, raw);
            buildConnectivity(mesh, raw);
            computeGeometry(mesh, raw);
            
            return mesh;
        };

    private:
        static void allocateMemory(HostMesh& mesh, const RawMeshConnectivity& raw);
        static void buildCSRData(HostMesh& mesh, const RawMeshConnectivity& raw);
        static void buildConnectivity(HostMesh& mesh, const RawMeshConnectivity& raw);
        
        // Sous-fonctions géométriques
        static void computeGeometry(HostMesh& mesh, const RawMeshConnectivity& raw);
        static void compute1DGeometry(HostMesh& mesh, const RawMeshConnectivity& raw);
        static void compute2DGeometry(HostMesh& mesh, const RawMeshConnectivity& raw);
        static void compute3DGeometry(HostMesh& mesh, const RawMeshConnectivity& raw);
};

}