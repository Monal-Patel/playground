#include <iostream>
#include <cuda_runtime.h>

__global__ void vector_add(const float* a, const float* b, float* c, size_t n) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) c[i] = a[i] + b[i];
}

int main() {
    size_t N = 100000000;
    size_t size = N * sizeof(float);

    float *a, *b, *c;
    cudaMallocManaged(&a, size);
    cudaMallocManaged(&b, size);
    cudaMallocManaged(&c, size);

    for (size_t i = 0; i < N; ++i) {
        a[i] = 1.0f;
        b[i] = 1.0f;
    }

    int threadsPerBlock = 256;
    int blocks = (N + threadsPerBlock - 1) / threadsPerBlock;

    // Warmup
    vector_add<<<blocks, threadsPerBlock>>>(a, b, c, N);
    cudaDeviceSynchronize();

    // Benchmark
    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);
    cudaEventRecord(start);

    vector_add<<<blocks, threadsPerBlock>>>(a, b, c, N);
    cudaEventRecord(stop);
    cudaEventSynchronize(stop);

    float ms = 0;
    cudaEventElapsedTime(&ms, start, stop);

    std::cout << "C++ (CUDA) time: " << ms << " ms\n";

    cudaFree(a);
    cudaFree(b);
    cudaFree(c);
    return 0;
}

