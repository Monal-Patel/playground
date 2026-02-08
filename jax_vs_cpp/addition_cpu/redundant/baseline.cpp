#include <iostream>
#include <vector>
#include <chrono>

int main() {
    const size_t N = 10000000;
    std::vector<float> a(N, 1.0f);
    std::vector<float> b(N, 1.0f);
    std::vector<float> c(N);

    auto start = std::chrono::high_resolution_clock::now();

    for (size_t i = 0; i < N; ++i)
        c[i] = a[i] + b[i];

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;

    std::cout << "C++ elapsed time: " << elapsed.count() << " ms\n";
    return 0;
}
