#pragma once
#include <vector>

// Fonction wrapper : C++ pur en signature, implémentation CUDA cachée
void runCudaTask(const std::vector<float>& input, std::vector<float>& output);
