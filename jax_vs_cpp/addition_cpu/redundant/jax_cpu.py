import os
import jax
import jax.numpy as jnp
import time

def run_jax(label):
    N = 10_000_000
    a = jnp.ones(N)
    b = jnp.ones(N)

    @jax.jit
    def add(x, y):
        return x + y

    # Warmup
    add(a, b).block_until_ready()

    start = time.time()
    result = add(a, b).block_until_ready()
    end = time.time()

    elapsed = (end - start) * 1e3
    print(f"{label} time: {elapsed:.3f} ms")
    return elapsed

def main():
    print("Running JAX (multi-threaded)...")
    multi = run_jax("JAX (multi-threaded)")

    # Set single-threaded environment
    os.environ["XLA_FLAGS"] = "--xla_cpu_multi_thread_eigen=false"
    os.environ["JAX_PLATFORM_NAME"] = "cpu"
    jax.config.update("jax_platform_name", "cpu")

    print("Running JAX (single-threaded)...")
    single = run_jax("JAX (single-threaded)")

    # Optional: return for logging/plotting
    return multi, single

if __name__ == "__main__":
    main()
