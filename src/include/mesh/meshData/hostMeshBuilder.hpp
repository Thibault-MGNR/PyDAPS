#pragma once

#include "mesh/meshData/hostMesh.hpp"
#include "mesh/reader/meshReader.hpp"

class HostMeshBuilder {
    public:
        static HostMesh buildFromRaw(const RawMesh& raw){
            HostMesh mesh;
        
            allocateMemory(mesh, raw);
            buildCSRData(mesh, raw);
            buildConnectivity(mesh, raw);
            computeGeometry(mesh, raw);
            
            return mesh;
        };

    private:
        static void allocateMemory(HostMesh& mesh, const RawMesh& raw);
        static void buildCSRData(HostMesh& mesh, const RawMesh& raw);
        static void buildConnectivity(HostMesh& mesh, const RawMesh& raw);
        
        // Sous-fonctions géométriques
        static void computeGeometry(HostMesh& mesh, const RawMesh& raw);
        static void compute1DGeometry(HostMesh& mesh, const RawMesh& raw);
        static void compute2DGeometry(HostMesh& mesh, const RawMesh& raw);
        static void compute3DGeometry(HostMesh& mesh, const RawMesh& raw);
};