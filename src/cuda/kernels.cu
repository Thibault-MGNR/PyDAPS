#include "cuda/kernels.hpp"
#include <iostream>

// Le Kernel GPU (Device code)
__global__ void myKernel(float* d_in, float* d_out, int n) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx < n) {
        d_out[idx] = d_in[idx] * 2.0f; // Exemple simple
    }
}

// L'implémentation du Wrapper (Host code compilé par nvcc)
void runCudaTask(const std::vector<float>& input, std::vector<float>& output) {
    size_t bytes = input.size() * sizeof(float);
    float *d_in, *d_out;

    // Allocation mémoire GPU
    cudaMalloc(&d_in, bytes);
    cudaMalloc(&d_out, bytes);

    // Transfert Host -> Device
    cudaMemcpy(d_in, input.data(), bytes, cudaMemcpyHostToDevice);

    // Lancement du kernel
    int blockSize = 256;
    int gridSize = (input.size() + blockSize - 1) / blockSize;
    myKernel<<<gridSize, blockSize>>>(d_in, d_out, input.size());

    // Transfert Device -> Host
    cudaMemcpy(output.data(), d_out, bytes, cudaMemcpyDeviceToHost);

    // Nettoyage
    cudaFree(d_in);
    cudaFree(d_out);
}