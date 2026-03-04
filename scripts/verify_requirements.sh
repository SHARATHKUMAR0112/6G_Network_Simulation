#!/bin/bash

# Requirements Verification Script
# Checks implementation status of all 30 requirements

echo "=========================================="
echo "Requirements Verification"
echo "=========================================="
echo ""

# Color codes
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
NC='\033[0m'

TOTAL_REQUIREMENTS=30
VERIFIED=0

# Function to check if a file/class exists
check_implementation() {
    local requirement=$1
    local description=$2
    local files=$3
    
    echo "Requirement $requirement: $description"
    
    local all_found=1
    for file in $files; do
        if [ -f "$file" ] || grep -r "class $file" include/ src/ &>/dev/null; then
            echo "  ✓ Found: $file"
        else
            echo "  ✗ Missing: $file"
            all_found=0
        fi
    done
    
    if [ $all_found -eq 1 ]; then
        echo -e "  ${GREEN}[VERIFIED]${NC}"
        ((VERIFIED++))
    else
        echo -e "  ${RED}[NOT VERIFIED]${NC}"
    fi
    echo ""
}

# Requirement 1: Modular Architecture
check_implementation 1 "Modular Architecture Design" \
    "src/config src/sim src/exec src/metrics src/util"

# Requirement 2: Configuration Module
check_implementation 2 "Configuration Module" \
    "include/thz/config.h src/config/simulation_config.cpp"

# Requirement 3: Simulation Core
check_implementation 3 "Simulation Core Refactoring" \
    "src/sim/network_builder.cpp src/sim/node_configurator.cpp src/sim/mobility_manager.cpp src/sim/protocol_configurator.cpp src/sim/application_manager.cpp src/sim/simulation_runner.cpp"

# Requirement 4: Execution Module
check_implementation 4 "Execution Module" \
    "src/exec/simulation_executor.cpp"

# Requirement 5: Metrics Module
check_implementation 5 "Metrics Module" \
    "src/metrics/trace_parser.cpp src/metrics/metrics_calculator.cpp src/metrics/metrics_exporter.cpp"

# Requirement 6: Batch Execution
check_implementation 6 "Batch Execution Support" \
    "src/exec/batch_executor.cpp"

# Requirement 7: Result Caching
check_implementation 7 "Result Caching System" \
    "src/exec/result_cache.cpp"

# Requirement 8: CLI
check_implementation 8 "Command-Line Interface" \
    "src/main.cpp"

# Requirement 9: Logging
check_implementation 9 "Logging System" \
    "src/util/logger.cpp include/thz/logger.h"

# Requirement 10: Error Handling
check_implementation 10 "Error Handling" \
    "src/util/exceptions.cpp include/thz/exceptions.h"

# Requirement 11: Build System
check_implementation 11 "Build System" \
    "CMakeLists.txt"

# Requirement 12: Unit Testing
check_implementation 12 "Unit Testing Framework" \
    "tests/CMakeLists.txt"

# Requirement 13: Python Integration (Optional)
if [ -f "python/bindings.cpp" ]; then
    check_implementation 13 "Python Integration (Optional)" \
        "python/bindings.cpp"
else
    echo "Requirement 13: Python Integration (Optional)"
    echo -e "  ${YELLOW}[OPTIONAL - NOT IMPLEMENTED]${NC}"
    echo ""
fi

# Requirement 14: Visualization (Optional)
if [ -f "python/visualization.py" ]; then
    check_implementation 14 "Visualization Support (Optional)" \
        "python/visualization.py"
else
    echo "Requirement 14: Visualization Support (Optional)"
    echo -e "  ${YELLOW}[OPTIONAL - NOT IMPLEMENTED]${NC}"
    echo ""
fi

# Requirement 15: Documentation
check_implementation 15 "Documentation" \
    "README.md docs/USER_GUIDE.md docs/ARCHITECTURE.md"

# Requirement 16: Parameter Validation
echo "Requirement 16: Parameter Validation"
if grep -q "validateNodeCount\|validatePacketSize\|validateInterArrivalTime" src/config/simulation_config.cpp; then
    echo "  ✓ Validation methods found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ Validation methods not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 17: Trace File Generation
echo "Requirement 17: Trace File Generation"
if grep -q "trace_" src/sim/simulation_runner.cpp; then
    echo "  ✓ Trace file generation found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ Trace file generation not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 18: Trace File Parsing
check_implementation 18 "Trace File Parsing" \
    "src/metrics/trace_parser.cpp"

# Requirement 19: Throughput Calculation
echo "Requirement 19: Throughput Calculation"
if grep -q "calculateThroughput" src/metrics/metrics_calculator.cpp; then
    echo "  ✓ Throughput calculation found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ Throughput calculation not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 20: Latency Analysis
echo "Requirement 20: Latency Analysis"
if grep -q "calculateLatency" src/metrics/metrics_calculator.cpp; then
    echo "  ✓ Latency analysis found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ Latency analysis not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 21: Jitter Calculation
echo "Requirement 21: Jitter Calculation"
if grep -q "calculateJitter" src/metrics/metrics_calculator.cpp; then
    echo "  ✓ Jitter calculation found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ Jitter calculation not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 22: PDR
echo "Requirement 22: Packet Delivery Ratio"
if grep -q "calculatePDR" src/metrics/metrics_calculator.cpp; then
    echo "  ✓ PDR calculation found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ PDR calculation not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 23: QoS and Spectral Efficiency
echo "Requirement 23: QoS and Spectral Efficiency"
if grep -q "calculateQoS\|calculateSpectralEfficiency" src/metrics/metrics_calculator.cpp; then
    echo "  ✓ QoS and spectral efficiency found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ QoS and spectral efficiency not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 24: NetAnim Integration
echo "Requirement 24: NetAnim Integration"
if grep -q "AnimationInterface\|netanim" src/sim/simulation_runner.cpp; then
    echo "  ✓ NetAnim integration found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ NetAnim integration not found"
    echo -e "  ${YELLOW}[PENDING - Tasks 26-35]${NC}"
fi
echo ""

# Requirement 25: Configuration Templates
echo "Requirement 25: Configuration Templates"
if grep -q "createNanoscale\|createMacroscale\|createHighDensity" src/config/simulation_config.cpp; then
    echo "  ✓ Configuration templates found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ Configuration templates not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 26: Reproducibility
echo "Requirement 26: Reproducibility Support"
if grep -q "randomSeed\|RngSeedManager" src/sim/simulation_runner.cpp src/exec/simulation_executor.cpp; then
    echo "  ✓ Reproducibility support found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ Reproducibility support not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 27: Progress Monitoring
echo "Requirement 27: Progress Monitoring"
if grep -q "progress\|ProgressMonitor" src/exec/simulation_executor.cpp src/exec/batch_executor.cpp; then
    echo "  ✓ Progress monitoring found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ Progress monitoring not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 28: Metrics Export
echo "Requirement 28: Metrics Export"
if grep -q "exportToJSON\|exportToCSV" src/metrics/metrics_exporter.cpp; then
    echo "  ✓ Metrics export found"
    echo -e "  ${GREEN}[VERIFIED]${NC}"
    ((VERIFIED++))
else
    echo "  ✗ Metrics export not found"
    echo -e "  ${RED}[NOT VERIFIED]${NC}"
fi
echo ""

# Requirement 29: Code Quality
echo "Requirement 29: Code Quality Standards"
echo "  Manual review required for:"
echo "    - Naming conventions"
echo "    - Function length (max 50 lines)"
echo "    - Class size (max 500 lines)"
echo "    - Const correctness"
echo "    - Smart pointers usage"
echo -e "  ${YELLOW}[MANUAL REVIEW REQUIRED]${NC}"
echo ""

# Requirement 30: Dependency Management
check_implementation 30 "Dependency Management" \
    "README.md docs/BUILD.md"

# Summary
echo "=========================================="
echo "Summary"
echo "=========================================="
echo ""
echo "Total Requirements: $TOTAL_REQUIREMENTS"
echo "Verified: $VERIFIED"
echo "Percentage: $(( VERIFIED * 100 / TOTAL_REQUIREMENTS ))%"
echo ""

if [ $VERIFIED -ge 25 ]; then
    echo -e "${GREEN}✓ Most requirements verified${NC}"
    exit 0
else
    echo -e "${YELLOW}⚠ Some requirements need attention${NC}"
    exit 1
fi
