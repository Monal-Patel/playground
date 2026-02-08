import os
# Must be set before importing jax
os.environ["JAX_PLATFORM_NAME"] = "gpu"

import jax
import jax.numpy as jnp
import time

@jax.jit
def add(x, y):
    return x + y

# Allocate on GPU
N = 50_000_000
a = jnp.ones(N)
b = jnp.ones(N)

print("Device:", jax.devices()[0])  # Should say CudaDevice

add(a, b).block_until_ready()  # Warmup

start = time.time()
c = add(a, b).block_until_ready()
end = time.time()

print(f"JAX (GPU) time: {(end - start)*1e3:.3f} ms")

