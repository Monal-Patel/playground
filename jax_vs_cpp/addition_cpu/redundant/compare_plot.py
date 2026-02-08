import matplotlib.pyplot as plt

# Update these after your actual runs
jax_multi = 3.8
jax_single = 19.0
cpp_single = 8.0
cpp_multi = 3.1

labels = [
    'JAX (multi-threaded)',
    'JAX (single-threaded)',
    'C++ (multi-threaded)',
    'C++ (single-threaded)'
]
times = [jax_multi, jax_single, cpp_multi, cpp_single]

plt.barh(labels, times)
plt.xlabel("Time (ms)")
plt.title("Vector Add Runtime (10M floats)")
plt.tight_layout()
plt.grid(True, axis='x')
plt.show()

