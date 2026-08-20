#pragma once

#include "type_defs.hpp"
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace PyDAPS::math::geoUtilsHost {

inline Real computeArea(std::vector<Vec3> nodesPosition){
    if(nodesPosition.size() != 3){
        throw std::invalid_argument("Le calcul des aires sur des surfaces autre que des triangles n'est pas supporté");
    }

    const Vec3 AB = nodesPosition[1] - nodesPosition[0];
    const Vec3 AC = nodesPosition[2] - nodesPosition[0];

    return 0.5 * AB.cross(AC).abs();
}

// ------------------------------

inline Real computeLength(std::array<Vec3, 2> nodesPosition){
    Vec3 deltaVec = nodesPosition[1] - nodesPosition[0];
    return std::sqrt(deltaVec.dot(deltaVec));
}

// ------------------------------

inline Vec3 computeCentroid(std::vector<Vec3> nodesPosition){
    Vec3 result = Vec3{0.0, 0.0, 0.0};

    for(int i = 0; i < nodesPosition.size(); i++){
        result += nodesPosition[i];
    }

    const Real nbNodes = Real(nodesPosition.size());

    result.x = result.x / nbNodes;
    result.y = result.y / nbNodes;
    result.z = result.z / nbNodes;

    return result;
}

// ------------------------------

inline Real computeVolume(std::vector<Vec3> nodesPosition){
    if(nodesPosition.size() != 4){
        std::cerr << "Nombre de points recu: " << nodesPosition.size() << std::endl;
        throw std::invalid_argument("Le calcul des volumes autre que sur des t n'est pas supporté");
    }

    const Vec3 a = nodesPosition[1] - nodesPosition[0];
    const Vec3 b = nodesPosition[2] - nodesPosition[0];
    const Vec3 c = nodesPosition[3] - nodesPosition[0];

    return Real(1.0 / 6.0) * std::abs(a.cross(b).dot(c));
}
}