import os
import subprocess
import textwrap

def run_jax_with_threads(n):
    env = os.environ.copy()
    env["JAX_PLATFORM_NAME"] = "cpu"
    env["XLA_FLAGS"] = f"--xla_cpu_multi_thread_eigen=true --xla_cpu_multi_thread_eigen_num_threads={n}"

    code = textwrap.dedent(f"""\
        import os
        import jax
        import jax.numpy as jnp
        import time

        print("Backend:", jax.devices()[0])

        @jax.jit
        def add(x, y):
            return x + y

        N = 100_000_000
        a = jnp.ones(N)
        b = jnp.ones(N)

        add(a, b).block_until_ready()  # warmup

        start = time.time()
        c = add(a, b).block_until_ready()
        end = time.time()

        print(f"Elapsed: {{(end - start)*1e3:.3f}} ms")
    """)

    result = subprocess.run(
        ["python3", "-c", code],
        env=env,
        capture_output=True,
        text=True,
    )

    stdout = result.stdout.strip()
    stderr = result.stderr.strip()

    if result.returncode != 0:
        print(f"❌ Error running with {n} threads")
        print("STDERR:", stderr)
        return float('nan')

    print(f"\n--- {n} threads ---")
    print(stdout)

    # Extract time
    try:
        for line in stdout.splitlines():
            if "Elapsed:" in line:
                return float(line.split()[-2])
    except:
        print("❓ Unable to parse time from output.")
        return float('nan')

def main():
    thread_counts = [1, 2, 4, 8, 16, 32, 40]
    print("JAX thread scaling benchmark:")

    for n in thread_counts:
        t = run_jax_with_threads(n)
        print(f"{n:>3} threads → {t:.3f} ms" if t == t else f"{n:>3} threads → NaN")

if __name__ == "__main__":
    main()

