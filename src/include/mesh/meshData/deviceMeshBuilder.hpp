#pragma once

#include "mesh/meshData/deviceMesh.cuh"
#include "mesh/meshData/rawMeshConnectivity.hpp"

namespace PyDAPS::mesh {

class DeviceMeshBuilder {
    public:
        static DeviceMesh buildFromRaw(const RawMeshConnectivity& raw){
            DeviceMesh mesh;
        
            allocateMemory(mesh, raw);
            buildCSRData(mesh, raw);
            buildConnectivity(mesh, raw);
            computeGeometry(mesh, raw);
            
            return mesh;
        };

    private:
        static void allocateMemory(DeviceMesh& mesh, const RawMeshConnectivity& raw);
        static void buildCSRData(DeviceMesh& mesh, const RawMeshConnectivity& raw);
        static void buildConnectivity(DeviceMesh& mesh, const RawMeshConnectivity& raw);
        
        // Sous-fonctions géométriques
        static void computeGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw);
        static void compute1DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw);
        static void compute2DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw);
        static void compute3DGeometry(DeviceMesh& mesh, const RawMeshConnectivity& raw);
};

}