CXX = g++
CXXFLAGS = -O3 -march=native -std=c++17 -fopt-info-vec

all: base omp run_cpp run_jax

base: base.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

omp: omp.cpp
	$(CXX) $(CXXFLAGS) -fopenmp -o $@ $<

run_cpp:
	@echo " "
	@echo "C++ (single-threaded, auto-vectorized):"
	taskset -c 0 ./base
	@echo " "
	@echo "C++ (multi-threaded, OpenMP):"
	./omp
	@echo " "

run_jax:
	@echo " "
	@echo "JAX (single-threaded):"
	taskset -c 0 python3 jax_single.py
	@echo " "
	@echo "JAX (multi-threaded):"
	python3 jax_multi.py
	@echo " "

clean:
	rm -f base omp
