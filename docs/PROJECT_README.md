# 6G THz Network Simulation - C++ Modular Architecture

A modular, industrial-grade C++ simulation system for 6G THz network research, built on ns-3 with custom THz modules. This project refactors the monolithic simulation into clean, maintainable components while preserving all simulation capabilities including ADAPT protocols, various modulation schemes, and comprehensive metrics analysis.

## NetAnim Visualization - Primary Output

**NetAnim visualization is the primary showcase output for this simulation system.** All simulations generate NetAnim XML files by default, providing immediate visual representation of:

- **Network Topology**: Node positions and connectivity
- **Protocol Visualization**: Color-coded nodes by MAC protocol (CSMA=blue, ADAPT-1=green, CSMA/CA=orange, ADAPT-3=purple)
- **Packet Transmission**: Real-time packet flow with success/failure indicators (green=success, red=failure)
- **Node Mobility**: Dynamic movement patterns and directional antenna behavior
- **Timeline Controls**: Replay, pause, and analyze network behavior at any point

### Quick Start with Visualization

Run a demonstration simulation and immediately see NetAnim output:

```bash
# Run demo simulation (automatically generates and displays NetAnim visualization)
./thz-sim --demo

# Output will show:
# 📊 VISUALIZATION OUTPUT:
#    NetAnim File: demo_animation.xml
#    View with: netanim demo_animation.xml
```

### Installing NetAnim

NetAnim is required to view visualization output:

```bash
# Ubuntu/WSL2
sudo apt-get install netanim

# Verify installation
which netanim
```

The system will automatically detect if NetAnim is installed and provide guidance if not available.

## Features

- **NetAnim Visualization**: Real-time network animation as primary output (enabled by default)
- **Modular Architecture**: Separate concerns into independent, testable modules (Configuration, Execution, Metrics, Visualization)
- **High Performance**: C++ core for maximum simulation performance
- **Flexible Configuration**: JSON/YAML configuration files with validation
- **Comprehensive Metrics**: Throughput, latency, jitter, PDR, QoS, spectral efficiency
- **Batch Execution**: Run multiple simulations with parallel execution support
- **Result Caching**: Avoid re-running expensive simulations
- **Property-Based Testing**: Comprehensive correctness validation

## Requirements

### Required Dependencies

- **C++ Compiler**: GCC 7+ or Clang 6+ with C++17 support
- **CMake**: Version 3.15 or higher
- **ns-3**: Network simulator (version 3.30 or higher recommended)
- **THz Module**: Custom ns-3 THz module (should be in `ThZ_module/thz/`)
- **NetAnim**: Network animator for visualization (primary output mechanism)

### Optional Dependencies

- **nlohmann/json**: For JSON configuration file support
- **yaml-cpp**: For YAML configuration file support
- **Google Test**: For unit and property-based testing
- **Doxygen**: For API documentation generation
- **pybind11**: For Python bindings (optional)
- **Python 3.7+**: For additional visualization tools (optional)
  - matplotlib
  - numpy
  - pandas

## Installation

### Ubuntu/WSL2 (Recommended)

**Note**: This project is designed to run in WSL2 (Windows Subsystem for Linux 2) with Ubuntu. If you haven't set up WSL2 yet, follow the [official WSL installation guide](https://docs.microsoft.com/en-us/windows/wsl/install).

1. **Open WSL2 terminal** (from Windows, run `wsl` in PowerShell or Command Prompt)

2. **Install system dependencies**:

```bash
sudo apt update
sudo apt install -y build-essential cmake git
sudo apt install -y nlohmann-json3-dev libyaml-cpp-dev
sudo apt install -y libgtest-dev doxygen
sudo apt install -y netanim  # NetAnim visualization tool (primary output)
```

2. **Install ns-3** (if not already installed):

```bash
# Download ns-3
cd ~
wget https://www.nsnam.org/releases/ns-allinone-3.38.tar.bz2
tar xjf ns-allinone-3.38.tar.bz2
cd ns-allinone-3.38/ns-3.38

# Configure and build
./ns3 configure --enable-examples --enable-tests
./ns3 build
```

3. **Set up THz module**:

Ensure the THz module is present in `ThZ_module/thz/` directory relative to this project.

4. **Build the project**:

```bash
# Navigate to project directory (in WSL)
cd /mnt/host/f/Agent_Projects/6G_Network_Sim  # Adjust path as needed

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
make -j$(nproc)

# Run tests (if Google Test is installed)
ctest --output-on-failure
```

### Verification

To verify the build system is correctly configured:

1. **Check CMake configuration output**: Look for confirmation that ns-3, THz module, and dependencies are found
2. **Verify compilation**: The project should compile without errors (note: actual source files will be added in subsequent tasks)
3. **Run placeholder test**: If Google Test is installed, run `ctest` to verify test framework integration

Expected CMake output should show:
```
-- Found ns-3 include directory: [path]
-- Found ns-3 core library: [path]
-- Found THz module in ThZ_module/thz
-- Found nlohmann/json: [path]
-- Found yaml-cpp: [path]
-- Found Google Test
```

### Custom ns-3 Location

If ns-3 is installed in a non-standard location, set the `NS3_DIR` variable:

```bash
cmake -DNS3_DIR=/path/to/ns3/installation ..
```

## Build Options

- **Debug build**: `cmake -DCMAKE_BUILD_TYPE=Debug ..`
- **Release build**: `cmake -DCMAKE_BUILD_TYPE=Release ..` (default)
- **Generate documentation**: `make docs` (requires Doxygen)

## Project Structure

```
6g-thz-simulation/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── src/                    # Source code
│   ├── config/            # Configuration module
│   ├── sim/               # Simulation core
│   ├── exec/              # Execution module
│   ├── metrics/           # Metrics module
│   ├── util/              # Utilities (logging, exceptions)
│   └── main.cpp           # CLI application
├── include/               # Public headers
│   └── thz/
├── tests/                 # Test suite
│   ├── unit/             # Unit tests
│   ├── property/         # Property-based tests
│   └── integration/      # Integration tests
├── configs/              # Configuration files
├── docs/                 # Documentation
└── ThZ_module/           # THz ns-3 module
    └── thz/
```

## Quick Start

### Quick Start with Visualization

The fastest way to see the system in action with NetAnim visualization:

```bash
# Run demonstration simulation (generates NetAnim output automatically)
./thz-sim --demo

# The system will:
# 1. Run a small, fast simulation (5 nodes, 10 seconds)
# 2. Generate NetAnim XML file
# 3. Display the file path prominently
# 4. Attempt to launch NetAnim viewer automatically (if installed)
```

### Running a Simple Simulation

All simulations generate NetAnim visualization by default:

```bash
# Run with default parameters (NetAnim enabled)
./thz-sim run

# Run with custom parameters (NetAnim enabled)
./thz-sim run --nodes 10 --packet-size 1024 --protocol ADAPT-1

# Run from configuration file (NetAnim enabled)
./thz-sim run --config configs/nanoscale.json

# Disable animation if not needed
./thz-sim run --no-animation
```

**Output will show NetAnim file path first:**
```
========================================
Simulation Complete
========================================

📊 VISUALIZATION OUTPUT:
   NetAnim File: animations/simulation_12345.xml
   
   View with: netanim animations/simulation_12345.xml

📁 Data Files:
   Trace File: results/trace_12345.txt
   Execution Time: 15.3 seconds
========================================
```

### Batch Execution

```bash
# Run multiple configurations
./thz-sim batch --config-dir configs/

# Run with parallel execution
./thz-sim batch --config-dir configs/ --parallel --threads 4
```

### Analyzing Results

```bash
# Analyze trace file
./thz-sim analyze --trace results/trace_12345.txt --output metrics.json

# Export to CSV
./thz-sim analyze --trace results/trace_12345.txt --output metrics.csv --format csv
```

## Configuration

Configuration files can be in JSON or YAML format. NetAnim visualization is enabled by default in all configurations.

Example JSON configuration:

```json
{
  "nodeCount": 10,
  "packetSize": 1024,
  "interArrivalTime": 0.01,
  "protocol": "ADAPT-1",
  "modulation": "QPSK",
  "antennaType": "DIRECTIONAL",
  "simulationDuration": 10.0,
  "randomSeed": 42,
  "animationEnabled": true,
  "animationOutputPath": "animations/my_simulation.xml"
}
```

### Configuration Templates

Pre-defined templates are available (all with NetAnim enabled by default):
- **Nanoscale**: Short range, high density scenarios
- **Macroscale**: Long range, moderate density scenarios
- **High-density**: Many nodes, moderate range scenarios

Access templates programmatically or via CLI:
```bash
# Use nanoscale template
./thz-sim run --template nanoscale

# Customize template parameters
./thz-sim run --template macroscale --nodes 20
```

## Testing

The project includes comprehensive testing:

```bash
# Run all tests
ctest --output-on-failure

# Run specific test suite
./tests/unit/config_test
./tests/property/metrics_properties_test

# Run with verbose output
ctest -V
```

### Test Coverage

- **Unit Tests**: Specific examples and edge cases
- **Property Tests**: Universal correctness properties (100+ iterations each)
- **Integration Tests**: End-to-end workflows

Target: Minimum 70% code coverage

## Documentation

Generate API documentation:

```bash
make docs
```

Documentation will be generated in `docs/html/`. Open `docs/html/index.html` in a browser.

## Troubleshooting

### ns-3 Not Found

If CMake cannot find ns-3:
1. Ensure ns-3 is installed and built
2. Set `NS3_DIR` environment variable or CMake variable
3. Check that ns-3 headers are in a standard location

### THz Module Not Found

Ensure the THz module is in `ThZ_module/thz/` relative to the project root.

### Missing Dependencies

Install missing dependencies:
```bash
# Ubuntu/Debian
sudo apt install nlohmann-json3-dev libyaml-cpp-dev libgtest-dev

# Or build from source if not available in package manager
```

### Build Errors

1. Ensure C++17 compiler support
2. Check CMake version (3.15+)
3. Verify all dependencies are installed
4. Try a clean build: `rm -rf build && mkdir build && cd build && cmake ..`

## Contributing

This project follows SOLID principles and clean code practices:
- PascalCase for classes
- camelCase for methods
- snake_case for variables
- Maximum function length: 50 lines
- Maximum class size: 500 lines
- Use smart pointers (no raw pointers)
- Const correctness throughout

## License

[Specify license here]

## Contact

[Specify contact information here]

## Acknowledgments

Built on ns-3 network simulator with custom THz modules for 6G network research.
