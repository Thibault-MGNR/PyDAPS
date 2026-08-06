#pragma once

#include <limits>
#include <stdexcept>
#include <vector>

#include "type_defs.hpp"

namespace PyDAPS {
    inline Index from_gmsh(std::size_t gmsh_id) {
        if (gmsh_id > std::numeric_limits<Index>::max()) {
            throw std::out_of_range("Identifiant Gmsh hors limites pour MySolver::Index");
        }
        return static_cast<Index>(gmsh_id);
    }

    std::vector<Index> convert_gmsh_tags(const std::vector<std::size_t>& gmsh_tags);
}

