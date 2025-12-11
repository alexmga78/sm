CXX = g++
MPICXX = mpic++
CXXFLAGS = -std=c++11 -O2 -Wall
OMPFLAGS = -fopenmp
PTHREADFLAGS = -pthread

all: pthreads openmp_mpi mpi_pthreads

pthreads: main.cpp pthreads.cpp
	$(CXX) $(CXXFLAGS) $(PTHREADFLAGS) -DUSE_PTHREADS -o pthreads main.cpp pthreads.cpp

openmp_mpi: main.cpp openmp-mpi.cpp
	$(MPICXX) $(CXXFLAGS) $(OMPFLAGS) -DUSE_OPENMP_MPI -o openmp_mpi main.cpp openmp-mpi.cpp

mpi_pthreads: main.cpp mpi-pthreds.cpp
	$(MPICXX) $(CXXFLAGS) $(PTHREADFLAGS) -DUSE_MPI_PTHREADS -o mpi_pthreads main.cpp mpi-pthreds.cpp

clean:
	rm -f pthreads openmp_mpi mpi_pthreads

test_pthreads: pthreads
	./pthreads inputs/test.csv 4

test_openmp_mpi: openmp_mpi
	mpirun -np 2 ./openmp_mpi inputs/test.csv 2

test_mpi_pthreads: mpi_pthreads
	mpirun -np 2 ./mpi_pthreads inputs/test.csv 2

.PHONY: all clean test_pthreads test_openmp_mpi test_mpi_pthreads
