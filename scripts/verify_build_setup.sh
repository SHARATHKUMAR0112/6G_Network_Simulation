#!/bin/bash
# Build setup verification script for 6G THz Simulation

set -e

echo "=== 6G THz Simulation Build Setup Verification ==="
echo ""

# Check for required tools
echo "Checking for required tools..."

check_command() {
    if command -v $1 &> /dev/null; then
        echo "  ✓ $1 found: $(command -v $1)"
        return 0
    else
        echo "  ✗ $1 NOT FOUND"
        return 1
    fi
}

MISSING_TOOLS=0

check_command gcc || MISSING_TOOLS=$((MISSING_TOOLS + 1))
check_command g++ || MISSING_TOOLS=$((MISSING_TOOLS + 1))
check_command cmake || MISSING_TOOLS=$((MISSING_TOOLS + 1))
check_command make || MISSING_TOOLS=$((MISSING_TOOLS + 1))

echo ""

# Check for optional tools
echo "Checking for optional tools..."
check_command doxygen || echo "  (Optional: for documentation)"
echo ""

# Check for required libraries
echo "Checking for required libraries..."

check_header() {
    if [ -f "/usr/include/$1" ] || [ -f "/usr/local/include/$1" ]; then
        echo "  ✓ $1 found"
        return 0
    else
        echo "  ✗ $1 NOT FOUND"
        return 1
    fi
}

MISSING_LIBS=0

check_header "nlohmann/json.hpp" || MISSING_LIBS=$((MISSING_LIBS + 1))
check_header "yaml-cpp/yaml.h" || MISSING_LIBS=$((MISSING_LIBS + 1))
check_header "gtest/gtest.h" || echo "  (Optional: for testing)"

echo ""

# Check for ns-3
echo "Checking for ns-3..."
NS3_FOUND=0

if [ -d "/usr/local/include/ns3" ] || [ -d "/usr/include/ns3" ]; then
    echo "  ✓ ns-3 headers found"
    NS3_FOUND=1
elif [ -d "../ns-3-dev" ] || [ -d "../ns-allinone-3"* ]; then
    echo "  ✓ ns-3 found in parent directory"
    NS3_FOUND=1
else
    echo "  ✗ ns-3 NOT FOUND"
    echo "    Please install ns-3 or set NS3_DIR environment variable"
fi

echo ""

# Check for THz module
echo "Checking for THz module..."
if [ -d "ThZ_module/thz" ]; then
    echo "  ✓ THz module found in ThZ_module/thz"
else
    echo "  ✗ THz module NOT FOUND in ThZ_module/thz"
    echo "    Please ensure the THz module is present"
fi

echo ""

# Summary
echo "=== Summary ==="
if [ $MISSING_TOOLS -eq 0 ] && [ $MISSING_LIBS -eq 0 ] && [ $NS3_FOUND -eq 1 ]; then
    echo "✓ All required dependencies are installed!"
    echo "  You can proceed with building the project:"
    echo "    mkdir build && cd build && cmake .. && make"
    exit 0
else
    echo "✗ Some dependencies are missing:"
    if [ $MISSING_TOOLS -gt 0 ]; then
        echo "  - Install build tools: sudo apt install build-essential cmake"
    fi
    if [ $MISSING_LIBS -gt 0 ]; then
        echo "  - Install libraries: sudo apt install nlohmann-json3-dev libyaml-cpp-dev"
    fi
    if [ $NS3_FOUND -eq 0 ]; then
        echo "  - Install ns-3 network simulator"
    fi
    echo ""
    echo "See README.md for detailed installation instructions."
    exit 1
fi
