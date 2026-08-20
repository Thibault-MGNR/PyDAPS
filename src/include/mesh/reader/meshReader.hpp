#pragma once

#include <string>
#include "mesh/meshData/rawMeshConnectivity.hpp"

namespace PyDAPS::mesh {

class MeshReader{
    public:
        virtual ~MeshReader() = default;

        virtual void read(const std::string& filename, RawMeshConnectivity& mesh) = 0;

    protected:
        void computeInverseConnectivity(RawMeshConnectivity& mesh);

};

}