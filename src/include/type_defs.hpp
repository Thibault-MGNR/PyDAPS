#pragma once

#include <cmath>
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

    constexpr Real abs() const noexcept
    {
        return std::sqrt(x*x + y*y + z*z);
    }

    constexpr Real dot(const Vec3& vec) const noexcept
    {
        return vec.x*x + vec.y*y + vec.z*z;
    }

    constexpr Vec3 cross(const Vec3& vec) const noexcept
    {
        return Vec3{vec.y*z-vec.z*y, vec.z*x-vec.x*z, vec.x*y-vec.y*x};
    }

    constexpr Vec3 operator+(const Vec3& rhs) const noexcept
    {
        return {x + rhs.x, y + rhs.y, z + rhs.z};
    }

    constexpr Vec3 operator-(const Vec3& rhs) const noexcept
    {
        return {x - rhs.x, y - rhs.y, z - rhs.z};
    }

    constexpr Vec3 operator-() const noexcept
    {
        return {-x, -y, -z};
    }

    constexpr Vec3& operator+=(const Vec3& rhs) noexcept
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    constexpr Vec3& operator-=(const Vec3& rhs) noexcept
    {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }
};

enum class MeshDimension : unsigned int {
    DIM_1 = 1,
    DIM_2 = 2,
    DIM_3 = 3
};