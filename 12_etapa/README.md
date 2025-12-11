# Parallel Histogram Implementation

This project implements parallel histogram computation using different parallelization techniques across both stages: Etapa1 and Etapa2

## Histogram Algorithm Overview

The histogram algorithm aggregates data from CSV files by:
1. Reading data points (type, value) from CSV
2. Grouping by type
3. Summing values for each type
4. Building a histogram showing totals per category

## Project Structure

### Etapa1: Basic Parallelization
- **main.cpp**: Entry point with data reading and business logic
- **openmp.cpp**: OpenMP
- **mpi.cpp**: MPI

### Etapa2: Hybrid Parallelization
- **main.cpp**: Entry point with data reading and business logic
- **pthreads.cpp**: Pthreads
- **openmp-mpi.cpp**: Hybrid OpenMP + MPI
- **mpi-pthreds.cpp**: Hybrid MPI + Pthreads

## Build Instructions

### Etapa1
```bash
cd Etapa1
make all
make openmp
make mpi
```

### Etapa2
```bash
cd Etapa2
make all
make pthreads
make openmp_mpi
make mpi_pthreads
```

## Running the Programs

### Etapa1

**OpenMP version:**
```bash
./openmp <input_file> <num_threads>
./openmp inputs/test.csv 4
```

**MPI version:**
```bash
mpirun -np <num_processes> ./mpi <input_file>
mpirun -np 4 ./mpi inputs/test.csv
```

### Etapa2

**Pthreads version:**
```bash
./pthreads <input_file> <num_threads>
./pthreads inputs/test.csv 4
```

**OpenMP + MPI hybrid version:**
```bash
mpirun -np <num_processes> ./openmp_mpi <input_file> <num_threads>
mpirun -np 2 ./openmp_mpi inputs/test.csv 2
```

**MPI + Pthreads hybrid version:**
```bash
mpirun -np <num_processes> ./mpi_pthreads <input_file> <num_threads>
mpirun -np 2 ./mpi_pthreads inputs/test.csv 2
```

## Testing

### Quick Testing with Scripts

Each stage includes a `run.sh` script that builds and runs all implementations with all .csv files in the `inputs/` directory

```bash
./Etapa1/run.sh
./Etapa2/run.sh
```

## Input Format

CSV files should have the following format:
```csv
type,value
A,10
B,20
C,30
A,15
```

## Implementation Details

### Separation of Concerns
- **main.cpp**: Handles I/O, timing, and orchestration
- **Parallel implementation files**: Expose clean API with single public function
  - Each returns `map<string, int>` histogram
  - Takes data and threading parameters
  - Encapsulates all parallelization logic

### OpenMP Implementation
- Uses thread-local histograms to avoid race conditions
- Merges results in critical section
- Simple `#pragma omp parallel` with work distribution

### MPI Implementation
- Data distribution across processes
- Local histogram computation per process
- Gather and merge at master process (rank 0)

### Pthreads Implementation
- Manual thread creation and management
- Static work distribution
- Join and merge pattern

### Hybrid Implementations
- **OpenMP+MPI**: MPI for inter-node, OpenMP for intra-node parallelism
- **MPI+Pthreads**: MPI for inter-node, Pthreads for intra-node parallelism
