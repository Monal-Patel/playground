#include <iostream>
#include <vector>
#include <chrono>

int main() {
    const size_t N = 100e6;
    std::vector<float> a(N, 1.0f), b(N, 1.0f), c(N);

    auto start = std::chrono::high_resolution_clock::now();

    for (size_t i = 0; i < N; ++i)
        c[i] = a[i] + b[i];

    auto end = std::chrono::high_resolution_clock::now();

    std::cout << "C++ auto-vectorized time: "
              << std::chrono::duration<double, std::milli>(end - start).count()
              << " ms\n";
}
