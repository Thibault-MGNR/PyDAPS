#pragma once

#include "type_defs.hpp"

namespace PyDAPS::math::geoUtilsDevice {

__device__ Real computeAreaTriangle(Vec3 a, Vec3 b);

__device__ Real computeLength(Vec3 a, Vec3 b);

__device__ Real computeVolume(Vec3 a, Vec3 b, Vec3 c); 

}