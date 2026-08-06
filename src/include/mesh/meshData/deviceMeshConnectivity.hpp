#pragma once

#include <vector>

struct CSRMatrix {
    std::vector<int>   row_ptr;  // taille : num_cells + 1
    std::vector<int>   col_ind;  // taille : nnz  (indices des nœuds)
    std::vector<float> val;      // taille : nnz  (1.0f = connecté)

    int num_rows;  // nombre de cellules
    int num_cols;  // nombre de nœuds (max node index + 1)
    int nnz;       // nombre de non-zéros (= total des connectivités)
};


struct DeviceMeshConnectivity{
    /*
    
    To Complete
    
    */
};