#pragma once

#ifdef __CUDACC__
  #define HOST_DEVICE __host__ __device__
#else
  #define HOST_DEVICE
#endif

#include "type_defs.hpp"
#include "mesh/meshData/deviceScalar.cuh"
#include <thrust/device_vector.h>

namespace PyDAPS::mesh {

// ------------------------------

template<typename T>
struct CSRMatrixCuView {
    PyDAPS::Index* row_ptr;
    PyDAPS::Index* col_ind;
    T* val;

    PyDAPS::Index num_rows;
    PyDAPS::Index num_cols;
    PyDAPS::Index nnz;
};

// ------------------------------

template<typename T>
struct CSRMatrixCu {
    thrust::device_vector<PyDAPS::Index> row_ptr;
    thrust::device_vector<PyDAPS::Index> col_ind;
    thrust::device_vector<T> val;

    PyDAPS::Index num_rows;
    PyDAPS::Index num_cols;
    PyDAPS::Index nnz;

    CSRMatrixCuView<T> view() {
        return CSRMatrixCuView<T>{
            thrust::raw_pointer_cast(row_ptr.data()),
            thrust::raw_pointer_cast(col_ind.data()),
            thrust::raw_pointer_cast(val.data()),
            num_rows,
            num_cols,
            nnz
        };
    }
};


// ------------------------------

template <typename T>
struct Vec3SoAViewT {
    T* x; T* y; T* z;

    HOST_DEVICE Vec3 get(PyDAPS::Index i) const { return {x[i], y[i], z[i]}; }

    template <typename U = T>
    HOST_DEVICE void set(PyDAPS::Index i, const Vec3& v) {
        static_assert(!std::is_const<U>::value,
            "Vec3SoAViewT<const Real>::set() est interdit : cette vue est en lecture seule (Vec3SoAConstView).");
        x[i] = v.x; y[i] = v.y; z[i] = v.z;
    }
};

using Vec3SoAView      = Vec3SoAViewT<Real>;
using Vec3SoAConstView = Vec3SoAViewT<const Real>;

// ------------------------------

struct DeviceVec3Field {
    thrust::device_vector<Real> x;
    thrust::device_vector<Real> y;
    thrust::device_vector<Real> z;

    Vec3SoAConstView view() const;

    Vec3SoAView view();

    void resize(PyDAPS::Index n);
};

// ------------------------------

struct DeviceMesh{
    DeviceScalar<PyDAPS::Index> nCells;
    DeviceScalar<PyDAPS::Index> nFaces;
    DeviceScalar<PyDAPS::Index> nEdges;
    DeviceScalar<PyDAPS::Index> nVertexes;
    DeviceScalar<MeshDimension> dimension;

    // Raw data
    DeviceVec3Field vertexPosition;
    thrust::device_vector<PyDAPS::Index> edgeVertexesIndexA;
    thrust::device_vector<PyDAPS::Index> edgeVertexesIndexB;
    CSRMatrixCu<PyDAPS::Index> faceEdgesIndex;
    CSRMatrixCu<PyDAPS::Index> faceVertexesIndex;
    CSRMatrixCu<PyDAPS::Index> cellFacesIndex;
    CSRMatrixCu<PyDAPS::Index> cellVertexesIndex;

    // Cells data
    DeviceVec3Field cellCentroide;
    thrust::device_vector<Real> cellVolume;

    // Faces data
    DeviceVec3Field faceNormal;
    DeviceVec3Field faceCellToCell;
    DeviceVec3Field faceCentroide;
    DeviceVec3Field faceTangent; // Only used in 2D
    thrust::device_vector<Real> faceArea;
    thrust::device_vector<Real> faceOrthogonalDistance;
    thrust::device_vector<PyDAPS::Index> faceCellOwner;
    thrust::device_vector<PyDAPS::Index> faceCellNeighbor;

    // Edges data
    DeviceVec3Field edgeNormal;
    DeviceVec3Field edgeTangent;
    thrust::device_vector<Real> edgeLength;

    // Vertexes data
    CSRMatrixCu<PyDAPS::Index> vertexEdgeNeighbour;
    CSRMatrixCu<PyDAPS::Index> vertexFaceNeighbour;
    CSRMatrixCu<PyDAPS::Index> vertexCellNeighbour;
};

}