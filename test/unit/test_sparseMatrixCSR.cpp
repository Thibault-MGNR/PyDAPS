#include <gtest/gtest.h>
#include <vector>
#include "math/sparseMatrixCSR.hpp"
#include "type_defs.hpp"



TEST(sparseMatrixCSR, compressFromDense){
    std::vector<std::vector<PyDAPS::Index>> matDense = {
        {0, 0, 1, 2, 0},
        {1, 3, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {10, 0, 0, 0, 200}
    };

    std::vector<PyDAPS::Index> colIndices = {2, 3, 0, 1, 0, 4};
    std::vector<PyDAPS::Index> rowPtr = {0, 2, 4, 4, 6};
    std::vector<PyDAPS::Index> values = {1, 2, 1, 3, 10, 200};

    PyDAPS::math::SparseMatrixCSR<PyDAPS::Index> matCSR;
    matCSR.compressFromDense(matDense, 0);
    EXPECT_TRUE(matCSR.nnz() == 6);
    EXPECT_TRUE(matCSR.numCols() == 5);
    EXPECT_TRUE(matCSR.numRows() == 4);
    EXPECT_TRUE(matCSR.colIndices() == colIndices);
    EXPECT_TRUE(matCSR.rowPtr() == rowPtr);
    EXPECT_TRUE(matCSR.values() == values);
}