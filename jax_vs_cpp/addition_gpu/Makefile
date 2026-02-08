NVCC = nvcc
NVCCFLAGS = -O3
PYTHON = python3

all: base run

base: base.cu
	$(NVCC) $(NVCCFLAGS) -o base $<

run_cpp:  
	@echo " " 
	@echo "Running C++ (CUDA)..."
	./base
	@echo " " 

run_jax:
	@echo "Running JAX (GPU)..."
	python3 jax_gpu.py
	@echo " " 

run: run_cpp run_jax

clean:
	rm -f base 

