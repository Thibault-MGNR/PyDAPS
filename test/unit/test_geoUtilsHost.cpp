#include <gtest/gtest.h>
#include <vector>
#include "math/geoUtilsHost.hpp"
#include "type_defs.hpp"

TEST(geoUtilsHost, computeArea) {
    std::vector<Vec3> a = {
        {0.0, 1.0, 0.0},
        {1.0, 0.0, 0.0},
        {0.0, 0.0, 0.0}
    };
    Real out = PyDAPS::math::geoUtilsHost::computeArea(a);
    EXPECT_FLOAT_EQ(out, 0.5);
}

// ------------------------------

TEST(geoUtilsHost, computeCentroid) {
    std::vector<Vec3> a = {
        {0.0, 1.0, 0.0},
        {1.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {1.0, 1.0, 0.0}
    };
    Vec3 out = PyDAPS::math::geoUtilsHost::computeCentroid(a);
    EXPECT_FLOAT_EQ(out.x, 0.5);
    EXPECT_FLOAT_EQ(out.y, 0.5);
    EXPECT_FLOAT_EQ(out.z, 0.0);
}

// ------------------------------

TEST(geoUtilsHost, computeLength) {
    std::array<Vec3, 2> a = {
        Vec3{1.0, 0.0, 0.0},
        Vec3{0.0, 1.0, 0.0}
    };
    Real out = PyDAPS::math::geoUtilsHost::computeLength(a);
    EXPECT_FLOAT_EQ(out, std::sqrt(2.0));
}

// ------------------------------

// TEST(geoUtilsHost, computeVolume) {
// }

// ------------------------------