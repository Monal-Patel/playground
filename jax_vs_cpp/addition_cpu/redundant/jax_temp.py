import os
import jax
import jax.numpy as jnp
import time
import psutil

@jax.jit
def add(x, y):
    return x + y

N = 100_000_000
a = jnp.ones(N)
b = jnp.ones(N)

process = psutil.Process(os.getpid())

add(a, b).block_until_ready()  # warmup

start = time.time()
add(a, b).block_until_ready()
end = time.time()

threads = process.num_threads()

print(f"JAX used ~{threads} threads during execution.")
print(f"Elapsed time: {(end - start)*1e3:.3f} ms")

