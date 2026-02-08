import os

# Must be set before importing jax
os.environ["JAX_PLATFORM_NAME"] = "cpu"
os.environ["OMP_NUM_THREADS"] = "36"              # <--- Controls thread pool size
os.environ["XLA_FLAGS"] = "--xla_force_host_platform_device_count=1"

import jax
import jax.numpy as jnp
import time

# JIT-compiled vector addition
@jax.jit
def add(x, y):
    return x + y

# Problem size (100 million floats = ~400 MB)
N = 100_000_000
a = jnp.ones(N)
b = jnp.ones(N)

# Warmup JIT compilation
add(a, b).block_until_ready()

# Time the actual compute
start = time.time()
c = add(a, b).block_until_ready()
end = time.time()

print("Device:", jax.devices()[0])
print("Using:", os.environ["OMP_NUM_THREADS"],"threads")
print(f"JAX (multi-threaded) time: {(end - start)*1e3:.3f} ms")

