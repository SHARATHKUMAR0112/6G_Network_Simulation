#!/bin/bash
# Build script for 6G THz Simulation

set -e

BUILD_TYPE="${1:-Release}"
CLEAN_BUILD="${2:-false}"

echo "=== Building 6G THz Simulation ==="
echo "Build type: $BUILD_TYPE"
echo ""

# Clean build if requested
if [ "$CLEAN_BUILD" = "clean" ]; then
    echo "Cleaning previous build..."
    rm -rf build
fi

# Create build directory
mkdir -p build
cd build

# Configure
echo "Configuring with CMake..."
cmake -DCMAKE_BUILD_TYPE=$BUILD_TYPE ..

# Build
echo ""
echo "Building..."
make -j$(nproc)

echo ""
echo "=== Build completed successfully! ==="
echo ""

# Run tests if available
if [ -f "tests/placeholder_test" ]; then
    echo "Running tests..."
    ctest --output-on-failure
    echo ""
fi

echo "Build artifacts are in the 'build' directory"
