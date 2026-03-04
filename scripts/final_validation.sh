#!/bin/bash

# Final Validation Script for 6G THz Network Simulation
# This script performs comprehensive system validation as specified in Task 25
# MUST be run in WSL Ubuntu terminal

set -e  # Exit on error

echo "=========================================="
echo "6G THz Simulation - Final Validation"
echo "=========================================="
echo ""

# Color codes for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Validation results
VALIDATION_PASSED=0
VALIDATION_FAILED=0

# Function to print status
print_status() {
    if [ $1 -eq 0 ]; then
        echo -e "${GREEN}✓ PASSED${NC}: $2"
        ((VALIDATION_PASSED++))
    else
        echo -e "${RED}✗ FAILED${NC}: $2"
        ((VALIDATION_FAILED++))
    fi
}

# Function to print section header
print_section() {
    echo ""
    echo "=========================================="
    echo "$1"
    echo "=========================================="
    echo ""
}

# Check if running in WSL
print_section "1. Environment Validation"
if grep -qi microsoft /proc/version; then
    print_status 0 "Running in WSL Ubuntu environment"
else
    echo -e "${YELLOW}⚠ WARNING${NC}: Not running in WSL - this may cause compatibility issues"
fi

# Check for required dependencies
echo ""
echo "Checking dependencies..."
DEPS_OK=1

# Check for CMake
if command -v cmake &> /dev/null; then
    CMAKE_VERSION=$(cmake --version | head -n1)
    print_status 0 "CMake found: $CMAKE_VERSION"
else
    print_status 1 "CMake not found"
    DEPS_OK=0
fi

# Check for g++
if command -v g++ &> /dev/null; then
    GCC_VERSION=$(g++ --version | head -n1)
    print_status 0 "g++ found: $GCC_VERSION"
else
    print_status 1 "g++ not found"
    DEPS_OK=0
fi

# Check for Google Test
if ldconfig -p | grep -q libgtest; then
    print_status 0 "Google Test library found"
else
    print_status 1 "Google Test library not found"
    DEPS_OK=0
fi

# Check for nlohmann/json
if [ -f "/usr/include/nlohmann/json.hpp" ] || [ -f "/usr/local/include/nlohmann/json.hpp" ]; then
    print_status 0 "nlohmann/json found"
else
    print_status 1 "nlohmann/json not found"
    DEPS_OK=0
fi

# Check for yaml-cpp
if ldconfig -p | grep -q libyaml-cpp; then
    print_status 0 "yaml-cpp library found"
else
    print_status 1 "yaml-cpp library not found"
    DEPS_OK=0
fi

if [ $DEPS_OK -eq 0 ]; then
    echo ""
    echo -e "${RED}ERROR${NC}: Missing required dependencies. Please install them first."
    echo "Run: sudo apt-get install cmake g++ libgtest-dev nlohmann-json3-dev libyaml-cpp-dev"
    exit 1
fi

# Build the project
print_section "2. Build System Validation"
echo "Cleaning previous build..."
rm -rf build
mkdir -p build
cd build

echo ""
echo "Running CMake configuration..."
if cmake .. -DCMAKE_BUILD_TYPE=Release; then
    print_status 0 "CMake configuration successful"
else
    print_status 1 "CMake configuration failed"
    exit 1
fi

echo ""
echo "Building project..."
if cmake --build . -- -j$(nproc); then
    print_status 0 "Project build successful"
else
    print_status 1 "Project build failed"
    exit 1
fi

# Run all tests
print_section "3. Test Suite Execution"
echo "Running all unit tests, integration tests..."
echo ""

if ctest --output-on-failure; then
    print_status 0 "All tests passed"
else
    print_status 1 "Some tests failed"
fi

# Code coverage analysis (if gcov is available)
print_section "4. Code Coverage Analysis"
if command -v gcov &> /dev/null; then
    echo "Code coverage analysis requires rebuild with coverage flags..."
    echo "Skipping for now - manual coverage analysis recommended"
    echo -e "${YELLOW}⚠ INFO${NC}: To run coverage, rebuild with: cmake .. -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS='--coverage'"
else
    echo -e "${YELLOW}⚠ INFO${NC}: gcov not found - skipping coverage analysis"
fi

# Static analysis
print_section "5. Static Analysis"
cd ..

# cppcheck
if command -v cppcheck &> /dev/null; then
    echo "Running cppcheck..."
    if cppcheck --enable=all --suppress=missingIncludeSystem --quiet \
        --error-exitcode=1 \
        -I include \
        src/ 2>&1 | tee build/cppcheck_report.txt; then
        print_status 0 "cppcheck analysis passed"
    else
        print_status 1 "cppcheck found issues (see build/cppcheck_report.txt)"
    fi
else
    echo -e "${YELLOW}⚠ INFO${NC}: cppcheck not found - skipping static analysis"
    echo "Install with: sudo apt-get install cppcheck"
fi

# clang-tidy (if available)
if command -v clang-tidy &> /dev/null; then
    echo ""
    echo "Running clang-tidy on sample files..."
    # Run on a few key files as example
    TIDY_FAILED=0
    for file in src/types.cpp src/util/logger.cpp src/config/simulation_config.cpp; do
        if [ -f "$file" ]; then
            if clang-tidy "$file" -- -I include -std=c++17 2>&1 | grep -q "error:"; then
                TIDY_FAILED=1
            fi
        fi
    done
    
    if [ $TIDY_FAILED -eq 0 ]; then
        print_status 0 "clang-tidy analysis passed"
    else
        print_status 1 "clang-tidy found issues"
    fi
else
    echo -e "${YELLOW}⚠ INFO${NC}: clang-tidy not found - skipping"
    echo "Install with: sudo apt-get install clang-tidy"
fi

# Documentation validation
print_section "6. Documentation Validation"
DOCS_OK=1

# Check for key documentation files
for doc in README.md docs/USER_GUIDE.md docs/ARCHITECTURE.md docs/BUILD.md; do
    if [ -f "$doc" ]; then
        print_status 0 "Found $doc"
    else
        print_status 1 "Missing $doc"
        DOCS_OK=0
    fi
done

# Check if Doxygen documentation can be generated
if command -v doxygen &> /dev/null; then
    if [ -f "docs/Doxyfile.in" ]; then
        echo ""
        echo "Generating Doxygen documentation..."
        cd build
        if cmake --build . --target docs 2>&1 | grep -q "error"; then
            print_status 1 "Doxygen documentation generation failed"
        else
            print_status 0 "Doxygen documentation generated successfully"
        fi
        cd ..
    fi
else
    echo -e "${YELLOW}⚠ INFO${NC}: Doxygen not found - skipping documentation generation"
fi

# Requirements validation
print_section "7. Requirements Validation"
echo "Checking implementation of 30 requirements..."
echo ""
echo "This requires manual verification against requirements.md"
echo "Key requirements to verify:"
echo "  - Requirement 1: Modular Architecture Design"
echo "  - Requirement 2: Configuration Module"
echo "  - Requirement 3: Simulation Core Refactoring"
echo "  - Requirement 4: Execution Module"
echo "  - Requirement 5: Metrics Module"
echo "  - Requirements 6-30: See requirements.md for full list"
echo ""
echo -e "${YELLOW}⚠ ACTION REQUIRED${NC}: Manual verification needed"

# Property-based tests validation
print_section "8. Property-Based Tests Validation"
echo "Checking for property-based tests..."
echo ""
PROPERTY_TESTS=$(find tests/property -name "*.cpp" 2>/dev/null | wc -l)
echo "Found $PROPERTY_TESTS property-based test files"
echo ""
echo "Expected 20 correctness properties (see design.md)"
echo "Note: Property tests are marked as optional (*) in tasks.md"
echo ""
if [ $PROPERTY_TESTS -gt 0 ]; then
    print_status 0 "Property tests directory exists with $PROPERTY_TESTS tests"
else
    echo -e "${YELLOW}⚠ INFO${NC}: No property-based tests found (optional)"
fi

# Performance comparison
print_section "9. Performance Validation"
echo "Performance comparison with original Thz_Demo.cc..."
echo ""
echo -e "${YELLOW}⚠ ACTION REQUIRED${NC}: Manual performance comparison needed"
echo ""
echo "To compare performance:"
echo "  1. Run original Thz_Demo.cc with specific configuration and seed"
echo "  2. Run refactored system with identical configuration and seed"
echo "  3. Compare execution times (should be within 10%)"
echo "  4. Compare trace files line-by-line (should match exactly)"
echo ""
echo "Example commands:"
echo "  # Original (in ns-3 directory):"
echo "  ./waf --run 'thz-demo --config=1 --seed=12345'"
echo ""
echo "  # Refactored (in this directory):"
echo "  ./build/thz_sim --config configs/nanoscale.json --seed 12345"

# Final summary
print_section "10. Validation Summary"
echo ""
echo "Validation Results:"
echo "  Passed: $VALIDATION_PASSED"
echo "  Failed: $VALIDATION_FAILED"
echo ""

if [ $VALIDATION_FAILED -eq 0 ]; then
    echo -e "${GREEN}=========================================="
    echo "✓ ALL AUTOMATED VALIDATIONS PASSED"
    echo "==========================================${NC}"
    echo ""
    echo "Manual validation steps remaining:"
    echo "  1. Verify all 30 requirements are implemented"
    echo "  2. Compare performance with original Thz_Demo.cc"
    echo "  3. Verify trace files match exactly"
    echo "  4. Review code coverage report (if generated)"
    echo "  5. Test on clean WSL Ubuntu installation"
    echo ""
    exit 0
else
    echo -e "${RED}=========================================="
    echo "✗ VALIDATION FAILED"
    echo "==========================================${NC}"
    echo ""
    echo "Please address the failed checks above."
    echo ""
    exit 1
fi
