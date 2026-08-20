#pragma once

#include <cmath>

#ifdef USE_DOUBLE_PRECISION
    using Real = double;
#else
    using Real = float;
#endif

#if defined(__CUDACC__)
    // Si compilé avec nvcc (fichiers .cu)
    #define CUDA_CALLABLE_MEMBER __host__ __device__
#else
    // Si compilé avec GCC/Clang (fichiers .cpp)
    #define CUDA_CALLABLE_MEMBER
#endif

// Python-Driven Accelerated Physical Solver
namespace PyDAPS
{
    using Index = unsigned int;
}

CUDA_CALLABLE_MEMBER inline float math_sqrt(float v) noexcept { 
    return sqrtf(v); 
}

CUDA_CALLABLE_MEMBER inline double math_sqrt(double v) noexcept { 
    return sqrt(v); 
}

struct Vec3
{
    Real x, y, z;

    CUDA_CALLABLE_MEMBER Real abs() const noexcept
    {
        return math_sqrt(x*x + y*y + z*z);
    }

    CUDA_CALLABLE_MEMBER constexpr Real dot(const Vec3& vec) const noexcept
    {
        return vec.x*x + vec.y*y + vec.z*z;
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3 cross(const Vec3& vec) const noexcept
    {
        return Vec3{vec.y*z-vec.z*y, vec.z*x-vec.x*z, vec.x*y-vec.y*x};
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3 operator+(const Vec3& rhs) const noexcept
    {
        return {x + rhs.x, y + rhs.y, z + rhs.z};
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3 operator-(const Vec3& rhs) const noexcept
    {
        return {x - rhs.x, y - rhs.y, z - rhs.z};
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3 operator-() const noexcept
    {
        return {-x, -y, -z};
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3& operator+=(const Vec3& rhs) noexcept
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3& operator-=(const Vec3& rhs) noexcept
    {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3& operator*=(const float rhs) noexcept
    {
        x = x * rhs;
        y = y * rhs;
        z = z * rhs;
        return *this;
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3& operator/=(const float rhs) noexcept
    {
        x = x / rhs;
        y = y / rhs;
        z = z / rhs;
        return *this;
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3& operator*=(const double rhs) noexcept
    {
        x = x * rhs;
        y = y * rhs;
        z = z * rhs;
        return *this;
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3& operator/=(const double rhs) noexcept
    {
        x = x / rhs;
        y = y / rhs;
        z = z / rhs;
        return *this;
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3& operator*(const double rhs) noexcept
    {
        x = x * rhs;
        y = y * rhs;
        z = z * rhs;
        return *this;
    }

    CUDA_CALLABLE_MEMBER constexpr Vec3& operator/(const double rhs) noexcept
    {
        x = x / rhs;
        y = y / rhs;
        z = z / rhs;
        return *this;
    }
};

enum class MeshDimension : PyDAPS::Index{
    DIM_1 = 1,
    DIM_2 = 2,
    DIM_3 = 3
};