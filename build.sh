#!/bin/bash

# Circuit Simulator Build Script

set -e  # Exit on error

echo "======================================"
echo "Circuit Simulator - Build Script"
echo "======================================"
echo ""

# Create build directory if it doesn't exist
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir -p build
fi

cd build

echo "Running CMake configuration..."
cmake ..

echo ""
echo "Building project..."
cmake --build . -j$(nproc)

echo ""
echo "======================================"
echo "Build successful!"
echo "======================================"
echo ""
echo "To run the simulator:"
echo "  cd build && ./circuit-simulator"
echo ""
echo "Or from project root:"
echo "  ./build/circuit-simulator"
echo ""
