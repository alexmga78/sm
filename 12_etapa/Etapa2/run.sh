#!/bin/bash
set -e  # Exit on error

echo "Compiling..."
make clean > /dev/null 2>&1
make all
echo "Build completed"
echo ""

INPUT_FILES=(inputs/*.csv)

if [ ${#INPUT_FILES[@]} -eq 0 ]; then
    echo "Error: No CSV files found in inputs/ directory"
    exit 1
fi

echo "Found ${#INPUT_FILES[@]} files"
echo ""

# Pthreads
echo "1. Pthreads"
for input_file in "${INPUT_FILES[@]}"; do
    filename=$(basename "$input_file")
    echo "Running: $filename"

    ./pthreads "$input_file" 4
    echo ""
done

# OpenMP + MPI
echo "2. OpenMP + MPI"
for input_file in "${INPUT_FILES[@]}"; do
    filename=$(basename "$input_file")
    echo "Running: $filename"

    mpirun -np 4 ./openmp_mpi "$input_file" 4 2>&1
    echo ""
done

# MPI + Pthreads
echo "3. MPI + Pthreads"
for input_file in "${INPUT_FILES[@]}"; do
    filename=$(basename "$input_file")
    echo "Running: $filename"

    mpirun -np 4 ./mpi_pthreads "$input_file" 4 2>&1
    echo ""
done

echo "Run ${#INPUT_FILES[@]} files"
