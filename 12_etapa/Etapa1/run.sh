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

# Serial
echo "0. Serial"
for input_file in "${INPUT_FILES[@]}"; do
    filename=$(basename "$input_file")
    echo "Running: $filename"

    ./serial "$input_file" 1
    echo ""
done

# OpenMP
echo "1. OpenMP"
for input_file in "${INPUT_FILES[@]}"; do
    filename=$(basename "$input_file")
    echo "Running: $filename"

    ./openmp "$input_file" 4
    echo ""
done

# MPI
echo "2. MPI"
for input_file in "${INPUT_FILES[@]}"; do
    filename=$(basename "$input_file")
    echo "Running: $filename"

    mpirun -np 4 ./mpi "$input_file" 4 2>&1
    echo ""
done

echo "Run ${#INPUT_FILES[@]} files"
