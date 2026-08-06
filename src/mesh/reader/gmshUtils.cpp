#include "mesh/reader/gmshUtils.hpp"

namespace PyDAPS {
    std::vector<Index> convert_gmsh_tags(const std::vector<std::size_t>& gmsh_tags) {
        std::vector<Index> result;
        result.reserve(gmsh_tags.size()); // Évite les réallocations

        const std::size_t max_uint = static_cast<std::size_t>(std::numeric_limits<Index>::max());

        for (std::size_t tag : gmsh_tags) {
            if (tag > max_uint) {
                throw std::overflow_error("Tag Gmsh incompatible avec Index (64-bit -> 32-bit).");
            }
            result.push_back(static_cast<Index>(tag));
        }

        return result;
    }
}