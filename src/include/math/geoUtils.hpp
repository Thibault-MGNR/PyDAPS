#pragma once

#include "type_defs.hpp"
#include <vector>
#include <array>

namespace geoUtils {

inline Real computeArea(std::vector<Vec3> nodesPosition);

inline Real computeLength(std::array<Real, 2> nodesPosition);

inline Vec3 computeCentroid(std::vector<Vec3> nodesPosition);

inline Real computeVolume(std::vector<Vec3> nodesPosition);

}