#include <iostream>
#include <cuda_runtime.h>

__global__ void vector_add(const float* a, const float* b, float* c, size_t n) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) c[i] = a[i] + b[i];
}

void check(cudaError_t err, const char* msg) {
    if (err != cudaSuccess) {
        std::cerr << msg << ": " << cudaGetErrorString(err) << "\n";
        exit(1);
    }
}

int main() {
    size_t N = 50e6;
    size_t size = N * sizeof(float);

    // Allocate host memory
    float *h_a = new float[N];
    float *h_b = new float[N];
    float *h_c = new float[N];

    for (size_t i = 0; i < N; ++i) {
        h_a[i] = 1.0f;
        h_b[i] = 1.0f;
    }

    // Allocate device memory
    float *d_a, *d_b, *d_c;
    check(cudaMalloc(&d_a, size), "cudaMalloc d_a");
    check(cudaMalloc(&d_b, size), "cudaMalloc d_b");
    check(cudaMalloc(&d_c, size), "cudaMalloc d_c");

    // Copy input to device
    check(cudaMemcpy(d_a, h_a, size, cudaMemcpyHostToDevice), "cudaMemcpy a");
    check(cudaMemcpy(d_b, h_b, size, cudaMemcpyHostToDevice), "cudaMemcpy b");

    int threadsPerBlock = 256;
    int blocks = (N + threadsPerBlock - 1) / threadsPerBlock;

    // Warmup run
    vector_add<<<blocks, threadsPerBlock>>>(d_a, d_b, d_c, N);
    cudaDeviceSynchronize();

    // Time the kernel only
    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);
    cudaEventRecord(start);

    vector_add<<<blocks, threadsPerBlock>>>(d_a, d_b, d_c, N);

    cudaEventRecord(stop);
    cudaEventSynchronize(stop);

    float ms = 0.0f;
    cudaEventElapsedTime(&ms, start, stop);

    std::cout << "C++ (CUDA) kernel time: " << ms << " ms\n";

    // Optional: copy back and verify result
    check(cudaMemcpy(h_c, d_c, size, cudaMemcpyDeviceToHost), "cudaMemcpy c");

    std::cout << "Result sample: c[0] = " << h_c[0] << "\n";

    // Cleanup
    cudaFree(d_a); cudaFree(d_b); cudaFree(d_c);
    delete[] h_a; delete[] h_b; delete[] h_c;

    return 0;
}
