CXX = g++
MPICXX = mpic++
CXXFLAGS = -std=c++11 -O2 -Wall
OMPFLAGS = -fopenmp


all: serial openmp mpi

serial: main.cpp
	$(CXX) $(CXXFLAGS) -o serial main.cpp

openmp: main.cpp openmp.cpp
	$(CXX) $(CXXFLAGS) $(OMPFLAGS) -DUSE_OPENMP -o openmp main.cpp openmp.cpp

mpi: main.cpp mpi.cpp
	$(MPICXX) $(CXXFLAGS) -DUSE_MPI -o mpi main.cpp mpi.cpp


clean:
	rm -f serial openmp mpi

test_openmp: openmp
	./openmp inputs/test.csv 4

test_mpi: mpi
	mpirun -np 4 ./mpi inputs/test.csv

.PHONY: all clean test_openmp test_mpi
