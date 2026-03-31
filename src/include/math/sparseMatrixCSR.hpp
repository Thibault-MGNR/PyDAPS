#pragma once

#include <vector>
#include <iostream>

template <typename T>
class SparseMatrixCSR {
    public:
        SparseMatrixCSR(){
            _numCols = 0;
            _numRows = 0;
        }

        SparseMatrixCSR(const std::vector<std::vector<T>>& denseMatrix){
            compressToCSR(denseMatrix);
        }

        void compressToCSR(const std::vector<std::vector<T>>& denseMatrix){
            _rowPtr.push_back(0);
            int current_nnz = 0;

            _numRows = denseMatrix.size();
            _numCols = 0;

            for (int i = 0; i < denseMatrix.size(); i++) {
                for (int j = 0; j < denseMatrix[i].size(); j++) {
                    T value = denseMatrix[i][j];
                    
                    if (value != 0) {
                        _values.push_back(value);
                        _colIndices.push_back(j);
                        current_nnz++;

                        if(_numCols < j)
                            _numCols = j;
                    }
                }

                _rowPtr.push_back(current_nnz);
            }
        }

        void print(){
            std::cout << "Values: ";
            for(int i = 0; i < _values.size(); i++){
                std::cout << _values[i] << ", ";
            }

            std::cout << std::endl;

            std::cout << "rowPtr: ";
            for(int i = 0; i < _rowPtr.size(); i++){
                std::cout << _rowPtr[i] << ", ";
            }

            std::cout << std::endl;

            std::cout << "col indices : ";
            for(int i = 0; i < _colIndices.size(); i++){
                std::cout << _colIndices[i] << ", ";
            }

            std::cout << std::endl;
        }
    
    private:
        std::vector<T> _values;
        std::vector<unsigned int> _colIndices;
        std::vector<unsigned int> _rowPtr;
        
        unsigned int _numRows;
        unsigned int _numCols;
};