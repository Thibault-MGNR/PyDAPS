#include "math/geoUtilsDevice.cuh"

namespace PyDAPS::math::geoUtilsDevice {

__device__ Real computeAreaTriangle(Vec3 a, Vec3 b){
    return a.cross(b).abs();
}

__device__ Real computeLength(Vec3 a, Vec3 b){
    return (b - a).abs();
}

__device__ Real computeVolume(Vec3 a, Vec3 b, Vec3 c){
    return 0.0;
}

}