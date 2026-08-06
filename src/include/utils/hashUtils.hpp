#pragma once

#include "type_defs.hpp"
#include <vector>

struct VectorHash {
    size_t operator()(const std::vector<int>& v) const {
        std::size_t seed = 0;
        for (int i : v) {
            // Algorithme "hash_combine" classique (inspiré de Boost)
            // Il mélange les bits pour éviter les collisions
            seed ^= std::hash<int>{}(i) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
    }

    size_t operator()(const std::vector<std::size_t>& v) const {
        std::size_t seed = 0;
        for (std::size_t i : v) {
            // Algorithme "hash_combine" classique (inspiré de Boost)
            // Il mélange les bits pour éviter les collisions
            seed ^= std::hash<std::size_t>{}(i) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
    }

    size_t operator()(const std::vector<PyDAPS::Index>& v) const {
        std::size_t seed = 0;
        for (PyDAPS::Index i : v) {
            // Algorithme "hash_combine" classique (inspiré de Boost)
            // Il mélange les bits pour éviter les collisions
            seed ^= std::hash<PyDAPS::Index>{}(i) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
};