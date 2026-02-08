import os
os.environ["JAX_PLATFORM_NAME"] = "cpu"
os.environ["XLA_FLAGS"] = "--xla_cpu_multi_thread_eigen=false"

import jax
import jax.numpy as jnp
import time

@jax.jit
def add(x, y):
    return x + y

N = 100*10**6
a = jnp.ones(N)
b = jnp.ones(N)

add(a, b).block_until_ready()  # warmup

start = time.time()
c = add(a, b).block_until_ready()
end = time.time()

print(f"JAX (single-threaded) time: {(end - start)*1e3:.3f} ms")

