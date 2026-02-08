#include <iostream>
#include <vector>
#include <chrono>
#include <omp.h>

int main() {
    const size_t N = 100e6;
    std::vector<float> a(N, 1.0f), b(N, 1.0f), c(N);

    std::cout << "Using " << omp_get_max_threads() << " threads\n";

    auto start = std::chrono::high_resolution_clock::now();
    #pragma omp parallel for
    for (size_t i = 0; i < N; ++i)
        c[i] = a[i] + b[i];
    auto end = std::chrono::high_resolution_clock::now();

    std::cout << "C++ (OpenMP multi-threaded) time: "
              << std::chrono::duration<double, std::milli>(end - start).count()
              << " ms\n";
}

