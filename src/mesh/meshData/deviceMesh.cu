#include "mesh/meshData/deviceMesh.cuh"

namespace PyDAPS::mesh {

// ------------------------------

Vec3SoAConstView DeviceVec3Field::view() const {
    return Vec3SoAConstView{
        thrust::raw_pointer_cast(x.data()),
        thrust::raw_pointer_cast(y.data()),
        thrust::raw_pointer_cast(z.data())
    };
}

// ------------------------------

Vec3SoAView DeviceVec3Field::view() {
    return Vec3SoAView{
        thrust::raw_pointer_cast(x.data()),
        thrust::raw_pointer_cast(y.data()),
        thrust::raw_pointer_cast(z.data())
    };
}

// ------------------------------

void DeviceVec3Field::resize(PyDAPS::Index n) {
    x.resize(n); y.resize(n); z.resize(n);
}

// ------------------------------

}