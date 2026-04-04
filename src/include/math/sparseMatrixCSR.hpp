#pragma once

#include <vector>
#include <iostream>
#include <limits>

#define _UINT_MAX std::numeric_limits<unsigned int>::max()

template <typename T>
class SparseMatrixCSR {
    public:
        SparseMatrixCSR(){
            _numCols = 0;
            _numRows = 0;
        }

        SparseMatrixCSR(const std::vector<std::vector<T>>& vectorsArray){
            compressToCSR(vectorsArray);
        }

        void compressToCSR(const std::vector<std::vector<T>>& vectorsArray){
            _rowPtr.push_back(0);
            int current_nnz = 0;

            _numRows = vectorsArray.size();
            _numCols = 0;

            for (int i = 0; i < vectorsArray.size(); i++) {
                for (int j = 0; j < vectorsArray[i].size(); j++) {
                    T value = vectorsArray[i][j];
                    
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