#include <cuda_runtime.h>
#include <stdexcept>

namespace PyDAPS::mesh {

template <typename T>
class DeviceScalar {
    private:
        T* d_ptr = nullptr;

    public:
        // Allocation sur le GPU
        explicit DeviceScalar(const T& initial_value = T{}) {
            if (cudaMalloc(&d_ptr, sizeof(T)) != cudaSuccess) {
                throw std::runtime_error("Erreur d'allocation DeviceScalar");
            }
            set(initial_value); // Initialisation optionnelle
        }

        // Libération
        ~DeviceScalar() {
            if (d_ptr) {
                cudaFree(d_ptr);
            }
        }

        // Empêcher la copie accidentelle
        DeviceScalar(const DeviceScalar&) = delete;
        DeviceScalar& operator=(const DeviceScalar&) = delete;

        // Autoriser le déplacement
        DeviceScalar(DeviceScalar&& other) noexcept : d_ptr(other.d_ptr) {
            other.d_ptr = nullptr;
        }

        DeviceScalar& operator=(DeviceScalar&& other) noexcept {
            if (this != &other) {
                if (d_ptr) cudaFree(d_ptr);
                d_ptr = other.d_ptr;
                other.d_ptr = nullptr;
            }
            return *this;
        }

        // Récupérer la valeur sur le Host (CPU)
        T get() const {
            T host_val;
            cudaMemcpy(&host_val, d_ptr, sizeof(T), cudaMemcpyDeviceToHost);
            return host_val;
        }

        // Modifier la valeur depuis le Host (CPU)
        void set(const T& host_val) {
            cudaMemcpy(d_ptr, &host_val, sizeof(T), cudaMemcpyHostToDevice);
        }

        // Obtenir le pointeur brut pour les kernels CUDA
        T* data() { return d_ptr; }
        const T* data() const { return d_ptr; }
};

}