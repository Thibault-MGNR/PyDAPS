#pragma once

#ifdef USE_DOUBLE_PRECISION
    using Real = double;
#else
    using Real = float;
#endif

// Python-Driven Accelerated Physical Solver
namespace PyDAPS
{
    using Index = unsigned int;
}

struct Vec3
{
    Real x, y, z;
};

enum class MeshDimension : unsigned int {
    DIM_1 = 1,
    DIM_2 = 2,
    DIM_3 = 3
};