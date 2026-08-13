#pragma once

#include <climits>
#include <vector>
#include <iostream>
#include <cstddef>
#include <limits>

#include "type_defs.hpp"

constexpr PyDAPS::Index _UINT_MAX = std::numeric_limits<PyDAPS::Index>::max();

template <typename T>
class SparseMatrixCSR {
    public:
        SparseMatrixCSR() : _numRows(0), _numCols(0) {}

        // Entrée : matrice dense  vector<vector<T>>
        // Stocke les éléments non-nuls avec leurs indices de colonne
        explicit SparseMatrixCSR(const std::vector<std::vector<T>>& denseMatrix) {
            compressFromDense(denseMatrix);
        }

        // Entrée : liste d'adjacence  vector<vector<size_t>>
        // Chaque valeur interne EST un indice de colonne → val = fill_value
        explicit SparseMatrixCSR(const std::vector<std::vector<std::size_t>>& adjacency,
                                T fill_value = T{1}) {
            compressFromAdjacency(adjacency, fill_value);
        }

        // void compressFromDense(const std::vector<std::vector<T>>& denseMatrix) {

        //     _clear();
        //     _rowPtr.push_back(0u);
        //     PyDAPS::Index current_nnz = 0u;
        //     _numRows = static_cast<PyDAPS::Index>(denseMatrix.size());

        //     for (PyDAPS::Index i = 0; i < _numRows; ++i) {
        //         const PyDAPS::Index row_size =
        //             static_cast<PyDAPS::Index>(denseMatrix[i].size());

        //         if (row_size > _numCols)
        //             _numCols = row_size;

        //         for (PyDAPS::Index j = 0; j < row_size; ++j) {
        //             const T value = denseMatrix[i][j];
        //             if (value != T{0}) {
        //                 _values.push_back(value);
        //                 _colIndices.push_back(j);
        //                 ++current_nnz;
        //             }
        //         }
        //         _rowPtr.push_back(current_nnz);
        //     }
        // }

        void compressFromDense(const std::vector<std::vector<T>>& denseMatrix, T emptyValue = std::numeric_limits<T>::max()){
            _clear();

            _numRows = static_cast<PyDAPS::Index>(denseMatrix.size());
            _numCols = PyDAPS::Index{0};

            _rowPtr.reserve(_numRows + 1);
            _rowPtr.push_back(PyDAPS::Index{0});

            PyDAPS::Index current_nnz = PyDAPS::Index{0};

            for (PyDAPS::Index i = 0; i < _numRows; ++i) {
                const PyDAPS::Index row_size =
                    static_cast<PyDAPS::Index>(denseMatrix[i].size());

                if (row_size > _numCols)
                    _numCols = row_size;

                for (PyDAPS::Index j = 0; j < row_size; ++j) {
                    const T value = denseMatrix[i][j];
                    if (value != emptyValue) {   // <-- filtre configurable, plus fixé à 0
                        _values.push_back(value);
                        _colIndices.push_back(j);
                        ++current_nnz;
                    }
                }
                _rowPtr.push_back(current_nnz);
            }
        }

        // ── Compression depuis liste d'adjacence ───────────────────────────────

        void compressFromAdjacency(const std::vector<std::vector<PyDAPS::Index>>& adjacency,
                                T fill_value = T{1}) {
            _clear();
            _rowPtr.push_back(0u);
            PyDAPS::Index current_nnz = 0u;
            _numRows = static_cast<PyDAPS::Index>(adjacency.size());

            for (PyDAPS::Index i = 0; i < _numRows; ++i) {
                for (std::size_t node_id : adjacency[i]) {
                    const PyDAPS::Index col = static_cast<PyDAPS::Index>(node_id);

                    _values.push_back(fill_value);
                    _colIndices.push_back(col);
                    ++current_nnz;

                    if (col + 1u > _numCols)
                        _numCols = col + 1u;
                }
                _rowPtr.push_back(current_nnz);
            }
        }

        // ── Accesseurs ─────────────────────────────────────────────────────────

        PyDAPS::Index numRows()      const { return _numRows; }
        PyDAPS::Index numCols()      const { return _numCols; }
        PyDAPS::Index nnz()          const { return static_cast<PyDAPS::Index>(_values.size()); }

        const std::vector<T>&            values()     const { return _values; }
        const std::vector<PyDAPS::Index>& colIndices() const { return _colIndices; }
        const std::vector<PyDAPS::Index>& rowPtr()     const { return _rowPtr; }

        // Itération sur la ligne i
        PyDAPS::Index rowBegin(PyDAPS::Index i) const { return _rowPtr[i]; }
        PyDAPS::Index rowEnd  (PyDAPS::Index i) const { return _rowPtr[i + 1]; }
        PyDAPS::Index rowNnz  (PyDAPS::Index i) const { return _rowPtr[i + 1] - _rowPtr[i]; }

        // ── Affichage ──────────────────────────────────────────────────────────

        void print() const {
            std::cout << "SparseMatrixCSR [" << _numRows << " x " << _numCols << ", nnz=" << nnz() << "]\n";
            std::cout << "  values     : ";
            for (const T& v : _values)      std::cout << v << " ";
            std::cout << "\n  rowPtr     : ";
            for (PyDAPS::Index v : _rowPtr)  std::cout << v << " ";
            std::cout << "\n  colIndices : ";
            for (PyDAPS::Index v : _colIndices) std::cout << v << " ";
            std::cout << "\n";
        }

    private:

        std::vector<T>            _values;
        std::vector<PyDAPS::Index> _colIndices;
        std::vector<PyDAPS::Index> _rowPtr;
        PyDAPS::Index              _numRows;
        PyDAPS::Index              _numCols;

        void _clear() {
            _values.clear();
            _colIndices.clear();
            _rowPtr.clear();
            _numRows = 0;
            _numCols = 0;
        }
};