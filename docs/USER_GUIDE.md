# 6G THz Network Simulation - User Guide

## Table of Contents

1. [Introduction](#introduction)
2. [System Requirements](#system-requirements)
3. [Installation](#installation)
4. [Building the Project](#building-the-project)
5. [Configuration](#configuration)
6. [Running Simulations](#running-simulations)
7. [Analyzing Results](#analyzing-results)
8. [Output Files](#output-files)
9. [Troubleshooting](#troubleshooting)
10. [Advanced Usage](#advanced-usage)

## Introduction

The 6G THz Network Simulation System is a modular, industrial-grade C++ simulation platform for researching 6G THz network performance. Built on ns-3 with custom THz modules, it provides comprehensive metrics analysis including throughput, latency, jitter, PDR, QoS, and spectral efficiency.

### Key Features

- **NetAnim Visualization**: Real-time network animation as primary output (enabled by default)
- **Modular Architecture**: Clean separation of concerns (Configuration, Simulation, Execution, Metrics)
- **Flexible Configuration**: JSON/YAML configuration files with validation
- **Multiple Protocols**: CSMA, ADAPT-1, CSMA/CA, ADAPT-3
- **Multiple Modulation Schemes**: BPSK, QPSK, 8-PSK, 16-QAM, 64-QAM
- **Batch Execution**: Run parameter sweeps with parallel execution
- **Result Caching**: Avoid re-running expensive simulations
- **Comprehensive Metrics**: Throughput, latency, jitter, PDR, QoS, spectral efficiency

## System Requirements

### Required Software

- **Operating System**: Windows 10/11 with WSL2 (Ubuntu 20.04 or later)
- **C++ Compiler**: GCC 7+ or Clang 6+ with C++17 support
- **CMake**: Version 3.15 or higher
- **ns-3**: Network simulator version 3.30 or higher
- **THz Module**: Custom ns-3 contrib module for THz band simulation

### Optional Software

- **NetAnim**: Network animator for visualization (primary output mechanism - highly recommended)
- **nlohmann/json**: For JSON configuration support
- **yaml-cpp**: For YAML configuration support
- **Google Test**: For running unit and property-based tests
- **Doxygen**: For generating API documentation
- **Python 3.7+**: For additional visualization tools (optional)

### Hardware Requirements

- **CPU**: Multi-core processor recommended for parallel batch execution
- **RAM**: Minimum 4 GB, 8 GB recommended for large simulations
- **Disk Space**: Minimum 2 GB for installation and build artifacts

## Installation

### Step 1: Set Up WSL2

**IMPORTANT**: All builds and executions must be performed in WSL Ubuntu terminal, not Windows PowerShell or CMD.

1. **Install WSL2** (if not already installed):

```powershell
# In Windows PowerShell (as Administrator)
wsl --install
wsl --set-default-version 2
```

2. **Restart your computer** if prompted.

3. **Open WSL Ubuntu terminal**:
   - From Windows, run `wsl` in PowerShell
   - Or use Windows Terminal and select Ubuntu

### Step 2: Install Dependencies

In WSL Ubuntu terminal:

```bash
# Update package lists
sudo apt update

# Install build essentials
sudo apt install -y build-essential cmake git

# Install JSON and YAML libraries
sudo apt install -y nlohmann-json3-dev libyaml-cpp-dev

# Install testing framework
sudo apt install -y libgtest-dev

# Install documentation tools
sudo apt install -y doxygen graphviz

# Install NetAnim (primary visualization tool - highly recommended)
sudo apt install -y netanim
```

### Step 3: Install ns-3

If ns-3 is not already installed:

```bash
# Download ns-3 (example with version 3.38)
cd ~
wget https://www.nsnam.org/releases/ns-allinone-3.38.tar.bz2
tar xjf ns-allinone-3.38.tar.bz2
cd ns-allinone-3.38/ns-3.38

# Configure ns-3
./ns3 configure --enable-examples --enable-tests

# Build ns-3 (this may take 10-30 minutes)
./ns3 build

# Optionally install system-wide
sudo ./ns3 install
```

### Step 4: Verify THz Module

Ensure the THz module is present in the project:

```bash
# Navigate to project directory (adjust path as needed)
cd /mnt/c/path/to/6G_Network_Sim

# Check for THz module
ls -la ThZ_module/thz/
```

You should see the THz module source files.

## Building the Project

### Quick Build

```bash
# In WSL Ubuntu terminal, navigate to project directory
cd /mnt/c/path/to/6G_Network_Sim

# Create build directory
mkdir -p build
cd build

# Configure with CMake
cmake ..

# Build (use all available cores)
make -j$(nproc)

# Run tests (optional)
ctest --output-on-failure
```

### Build Types

#### Debug Build (with debug symbols)

```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make -j$(nproc)
```

#### Release Build (optimized, default)

```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
```

### Custom ns-3 Location

If ns-3 is installed in a non-standard location:

```bash
cmake -DNS3_DIR=/path/to/ns3/installation ..
make -j$(nproc)
```

### Verify Build

After successful build, you should have:

```
build/
├── thz_sim              # Main executable (if CLI is built)
├── libthz_config.a      # Configuration module library
├── libthz_metrics.a     # Metrics module library
├── libthz_types.a       # Types module library
├── libthz_util.a        # Utilities module library
└── tests/               # Test executables
```

## Configuration

### Configuration File Formats

The system supports both JSON and YAML configuration formats.

### JSON Configuration Example

```json
{
  "nodeCount": 20,
  "packetSize": 1024,
  "interArrivalTime": 0.1,
  "protocol": "ADAPT_1",
  "modulation": "QPSK",
  "antennaType": "DIRECTIONAL",
  "simulationDuration": 10.0,
  "randomSeed": 42,
  "configuration": 1,
  "enableAnimation": false
}
```

### YAML Configuration Example

```yaml
nodeCount: 20
packetSize: 1024
interArrivalTime: 0.1
protocol: ADAPT_1
modulation: QPSK
antennaType: DIRECTIONAL
simulationDuration: 10.0
randomSeed: 42
configuration: 1
enableAnimation: false
```

### Configuration Parameters

#### Required Parameters

| Parameter | Type | Range/Values | Description |
|-----------|------|--------------|-------------|
| `nodeCount` | integer | 1-100 | Number of client nodes |
| `packetSize` | integer | 64-1500 | Packet size in bytes |
| `interArrivalTime` | float | 0.001-10.0 | Mean inter-arrival time in seconds |
| `protocol` | string | CSMA, ADAPT_1, CSMA_CA, ADAPT_3 | MAC protocol |
| `modulation` | string | BPSK, QPSK, PSK_8, QAM_16, QAM_64 | Modulation scheme |
| `antennaType` | string | DIRECTIONAL, OMNIDIRECTIONAL | Antenna type |
| `simulationDuration` | float | > 0 | Simulation duration in seconds |
| `configuration` | integer | 1, 20-29 | Network configuration ID |

#### Optional Parameters

| Parameter | Type | Default | Description |
|-----------|------|---------|-------------|
| `randomSeed` | integer | auto-generated | Random seed for reproducibility |
| `animationEnabled` | boolean | true | Enable NetAnim XML generation (enabled by default) |
| `animationOutputPath` | string | auto-generated | Path for NetAnim XML output file |

### Configuration Templates

Pre-defined templates are available for common scenarios:

#### Nanoscale Template

```bash
# Intended for short-range, high-density scenarios
# - 20 nodes
# - 256 byte packets
# - 0.05s inter-arrival time
# - ADAPT-1 protocol
# - QAM-64 modulation
# - 5s simulation duration
```

Use case: Dense nano-networks with high throughput requirements

#### Macroscale Template

```bash
# Intended for long-range, moderate-density scenarios
# - 10 nodes
# - 1024 byte packets
# - 0.2s inter-arrival time
# - ADAPT-3 protocol
# - QPSK modulation
# - 20s simulation duration
```

Use case: Wide-area networks with reliability focus

#### High-Density Template

```bash
# Intended for many-node, moderate-range scenarios
# - 50 nodes
# - 512 byte packets
# - 0.1s inter-arrival time
# - CSMA/CA protocol
# - QAM-16 modulation
# - 15s simulation duration
```

Use case: Dense deployments with many competing nodes

### Parameter Validation

The system validates all parameters before simulation:

- **Node count**: Must be between 1 and 100
- **Packet size**: Must be between 64 and 1500 bytes
- **Inter-arrival time**: Must be between 0.001 and 10.0 seconds
- **Protocol**: Must be one of: CSMA, ADAPT_1, CSMA_CA, ADAPT_3
- **Modulation**: Must be one of: BPSK, QPSK, PSK_8, QAM_16, QAM_64

If validation fails, the system will report the specific parameter and valid range.

## Running Simulations

### Quick Start with NetAnim Visualization

The fastest way to see the system in action:

```bash
# Run demonstration simulation with automatic NetAnim visualization
./thz_sim --demo

# Expected output:
========================================
Simulation Complete
========================================

📊 VISUALIZATION OUTPUT:
   NetAnim File: demo_animation.xml
   
   View with: netanim demo_animation.xml
   Attempting to launch NetAnim viewer...
   ✓ NetAnim viewer launched

📁 Data Files:
   Trace File: results/trace_demo.txt
   Execution Time: 8.2 seconds
========================================
```

The `--demo` command:
- Runs a small, fast simulation (5 nodes, 10 seconds)
- Generates NetAnim visualization automatically
- Attempts to launch NetAnim viewer if installed
- Provides immediate visual feedback

### Command-Line Interface

The main executable is `thz_sim` (located in the `build/` directory).

### Basic Usage with NetAnim

All simulations generate NetAnim output by default:

```bash
# Run with configuration file (NetAnim enabled by default)
./thz_sim run --config ../configs/nanoscale.json

# Expected NetAnim output:
📊 VISUALIZATION OUTPUT:
   NetAnim File: animations/nanoscale_abc123.xml
   View with: netanim animations/nanoscale_abc123.xml

# Run with inline parameters (NetAnim enabled)
./thz_sim run --nodes 20 --packet-size 1024 --protocol ADAPT_1

# Disable NetAnim if not needed
./thz_sim run --config ../configs/nanoscale.json --no-animation

# Run with verbose output
./thz_sim run --config ../configs/nanoscale.json --verbose
```

### CLI Commands

#### 1. Run Single Simulation

```bash
./thz_sim run [OPTIONS]
```

**Options:**
- `--config <path>` - Load configuration from JSON/YAML file
- `--nodes <N>` - Number of nodes (1-100)
- `--packet-size <N>` - Packet size in bytes (64-1500)
- `--inter-arrival <T>` - Inter-arrival time in seconds (0.001-10.0)
- `--protocol <name>` - MAC protocol (CSMA, ADAPT_1, CSMA_CA, ADAPT_3)
- `--modulation <name>` - Modulation (BPSK, QPSK, PSK_8, QAM_16, QAM_64)
- `--antenna <type>` - Antenna type (DIRECTIONAL, OMNIDIRECTIONAL)
- `--seed <N>` - Random seed for reproducibility
- `--duration <T>` - Simulation duration in seconds
- `--output <dir>` - Output directory for trace files (default: ./results)
- `--verbose` - Enable verbose logging to console
- `--no-animation` - Disable NetAnim XML generation (enabled by default)
- `--animation-output <path>` - Custom path for NetAnim XML file
- `--demo` - Run quick demonstration with automatic visualization

**Example with NetAnim:**

```bash
# Run with NetAnim enabled (default)
./thz_sim run --nodes 10 --packet-size 512 --protocol ADAPT_1 \
  --modulation QPSK --duration 5 --seed 12345

# Output shows NetAnim file first:
📊 VISUALIZATION OUTPUT:
   NetAnim File: animations/simulation_abc123.xml
   View with: netanim animations/simulation_abc123.xml

# Custom NetAnim output path
./thz_sim run --config config.json --animation-output my_viz.xml

# Disable NetAnim for faster execution
./thz_sim run --config config.json --no-animation
```

**Expected NetAnim Output for Different Scenarios:**

**Nanoscale (ADAPT-1, 10 nodes):**
- Green nodes (ADAPT-1 protocol)
- Tight clustering around server
- Rapid packet exchanges (mostly green packets)
- High success rate visible

**Macroscale (ADAPT-3, 50 nodes):**
- Purple nodes (ADAPT-3 protocol)
- Wide distribution across topology
- Longer packet transmission times
- More varied success/failure patterns

**High-Density (CSMA/CA, many nodes):**
- Orange nodes (CSMA/CA protocol)
- Dense node placement
- More red packets (collisions)
- Bursty traffic patterns

#### 2. Batch Execution

```bash
./thz_sim batch --batch <directory> [OPTIONS]
```

**Options:**
- `--batch <dir>` - Directory containing JSON/YAML configuration files
- `--parallel <N>` - Number of parallel threads (0 = auto, use all cores)
- `--output <dir>` - Output directory for trace files
- `--verbose` - Enable verbose logging

**Example:**

```bash
# Sequential execution
./thz_sim batch --batch ../configs/

# Parallel execution with 4 threads
./thz_sim batch --batch ../configs/ --parallel 4

# Parallel execution using all available cores
./thz_sim batch --batch ../configs/ --parallel 0
```

#### 3. Analyze Trace File

```bash
./thz_sim analyze --analyze <trace_file> [OPTIONS]
```

**Options:**
- `--analyze <file>` - Trace file to analyze
- `--output <dir>` - Output directory for metrics files (default: ./results)
- `--format <fmt>` - Output format: json, csv, both (default: both)

**Example:**

```bash
./thz_sim analyze --analyze results/trace_abc123.txt --format both
```

#### 4. Cache Management

```bash
# List cached results
./thz_sim cache list

# Clear all cache
./thz_sim cache clear

# Invalidate specific entry
./thz_sim cache invalidate <config_hash>
```

### Exit Codes

- `0` - Success
- `1` - Configuration error (invalid parameters, missing files)
- `2` - Simulation error (ns-3 failures, runtime errors)
- `3` - I/O error (cannot write output files)

## NetAnim Visualization

### Overview

NetAnim visualization is the **primary output mechanism** for this simulation system. All simulations generate NetAnim XML files by default, providing immediate visual understanding of network behavior.

### Viewing NetAnim Output

```bash
# After running a simulation, open the NetAnim file
netanim animations/simulation_abc123.xml

# Or let the system launch it automatically with --demo
./thz_sim --demo
```

### Understanding NetAnim Visualizations

#### Node Color Coding by Protocol

| Protocol | Color | Visual Indicator |
|----------|-------|------------------|
| CSMA | Blue | 0-way handshake |
| ADAPT-1 | Green | 1-way handshake |
| CSMA/CA | Orange | 2-way handshake |
| ADAPT-3 | Purple | 3-way handshake |

#### Packet Color Coding

| Status | Color | Meaning |
|--------|-------|---------|
| Success | Green | Packet delivered successfully |
| Failure | Red | Packet failed (collision/interference) |

### Configuration Template NetAnim Examples

#### Nanoscale Template Visualization

```bash
# Run nanoscale template
./thz_sim run --config configs/nanoscale.json

# Expected NetAnim output:
# - Green nodes (ADAPT-1 protocol)
# - Tight clustering (short range)
# - High packet density
# - Mostly green packets (high success rate)
# - Rapid packet exchanges
```

**What to observe:**
- Nodes positioned close together (nanoscale range)
- Frequent packet transmissions
- High success rate (dense green packet flow)
- Minimal red packets (low collision rate)

**Typical metrics correlation:**
- PDR: 95-99%
- Throughput: High (100+ Mbps)
- Latency: Low (< 5 ms)

#### Macroscale Template Visualization

```bash
# Run macroscale template
./thz_sim run --config configs/macroscale.yaml

# Expected NetAnim output:
# - Purple nodes (ADAPT-3 protocol)
# - Wide distribution (long range)
# - Longer packet transmission times
# - Mixed green/red packets
# - Visible propagation delays
```

**What to observe:**
- Nodes spread across larger area
- Longer packet flight times (visible propagation)
- More varied success/failure patterns
- Directional antenna steering

**Typical metrics correlation:**
- PDR: 85-95%
- Throughput: Moderate (50-100 Mbps)
- Latency: Moderate (5-15 ms)

#### High-Density Template Visualization

```bash
# Run high-density template
./thz_sim run --config configs/high_density.json

# Expected NetAnim output:
# - Orange nodes (CSMA/CA protocol)
# - Many nodes in moderate area
# - High contention visible
# - More red packets (collisions)
# - Bursty traffic patterns
```

**What to observe:**
- Dense node placement
- Frequent simultaneous transmissions
- More red packets (collision indication)
- Irregular packet timing (contention)

**Typical metrics correlation:**
- PDR: 75-90%
- Throughput: Variable (30-80 Mbps)
- Latency: Higher (10-25 ms)
- Jitter: Higher (2-5 ms)

### NetAnim Timeline Controls

- **Play/Pause**: Control animation playback
- **Speed slider**: Adjust playback speed for detailed analysis
- **Timeline scrubber**: Jump to specific simulation time
- **Zoom**: Zoom in/out to see topology details
- **Node selection**: Click nodes to see detailed information

### Interpreting Common Patterns

#### Successful Network Operation
- Steady stream of green packets
- Minimal red (failed) packets
- Smooth, consistent packet flow
- Correlates with high PDR (> 95%)

#### Network Congestion
- Increasing red (failed) packets
- Packet bursts followed by gaps
- Multiple simultaneous transmissions
- Correlates with decreased PDR (< 80%)

#### Protocol-Specific Behavior

**CSMA (Blue)**: Simple carrier sensing, may show collision clusters  
**ADAPT-1 (Green)**: 1-way handshake, fewer collisions than CSMA  
**CSMA/CA (Orange)**: 2-way handshake, minimal collisions but higher overhead  
**ADAPT-3 (Purple)**: 3-way handshake, very few collisions, highest overhead

### Troubleshooting NetAnim

**NetAnim not installed:**
```bash
sudo apt-get install netanim
```

**NetAnim won't launch in WSL2:**
- Windows 11: Use WSLg (built-in GUI support)
- Windows 10: Install X server (VcXsrv or Xming)

**Animation file not generated:**
- Check if `--no-animation` flag was used
- Verify `animationEnabled: true` in configuration
- Check simulation logs for errors

**For detailed NetAnim guide, see:** [NETANIM_GUIDE.md](NETANIM_GUIDE.md)

## Analyzing Results

### Metrics Calculated

The system calculates the following metrics:

#### Throughput
- **Aggregate throughput**: Total data successfully delivered across all nodes (Mbps)
- **Per-node throughput**: Data successfully delivered per node (Mbps)

#### Latency
- **Mean latency**: Average end-to-end packet delay (ms)
- **Standard deviation**: Variation in packet delays (ms)
- **Min/Max latency**: Minimum and maximum packet delays (ms)
- **Percentiles**: 50th (median), 95th, 99th percentile delays (ms)

#### Jitter
- **Mean jitter**: Average variation between consecutive packet delays (ms)
- **Standard deviation**: Variation in jitter values (ms)

#### Packet Delivery Ratio (PDR)
- **PDR**: Percentage of packets successfully delivered (0-100%)

#### Quality of Service (QoS)
- **QoS score**: Composite score combining throughput, latency, and PDR (0-1)

#### Spectral Efficiency
- **Spectral efficiency**: Data throughput per unit bandwidth (bits/s/Hz)

### Metrics Output Formats

#### JSON Format

```json
{
  "throughput": 125.4,
  "spectralEfficiency": 12.54,
  "latency": {
    "mean": 2.34,
    "stdDev": 0.45,
    "min": 1.2,
    "max": 5.6,
    "p50": 2.1,
    "p95": 3.8,
    "p99": 4.9
  },
  "jitter": {
    "mean": 0.45,
    "stdDev": 0.12
  },
  "pdr": 98.5,
  "qos": 0.87,
  "perNodeMetrics": {
    "1": {
      "nodeId": 1,
      "throughput": 12.5,
      "latency": { ... },
      "jitter": { ... },
      "pdr": 98.0
    },
    ...
  }
}
```

#### CSV Format

```csv
metric,value,unit
throughput,125.4,Mbps
spectral_efficiency,12.54,bits/s/Hz
latency_mean,2.34,ms
latency_stddev,0.45,ms
latency_min,1.2,ms
latency_max,5.6,ms
latency_p50,2.1,ms
latency_p95,3.8,ms
latency_p99,4.9,ms
jitter_mean,0.45,ms
jitter_stddev,0.12,ms
pdr,98.5,%
qos,0.87,score
```

### Interpreting Results

#### Throughput
- **High throughput** (> 100 Mbps): Good network performance, efficient data transfer
- **Low throughput** (< 50 Mbps): Network congestion or poor channel conditions
- **Typical values**: 50-200 Mbps depending on configuration

#### Latency
- **Low latency** (< 5 ms): Excellent responsiveness, suitable for real-time applications
- **Moderate latency** (5-20 ms): Acceptable for most applications
- **High latency** (> 20 ms): May impact real-time applications
- **Typical values**: 2-10 ms for THz networks

#### Jitter
- **Low jitter** (< 1 ms): Stable network, consistent delays
- **High jitter** (> 5 ms): Unstable network, variable delays
- **Typical values**: 0.5-2 ms

#### PDR
- **High PDR** (> 95%): Reliable network, few packet losses
- **Moderate PDR** (85-95%): Some packet losses, may need optimization
- **Low PDR** (< 85%): Significant packet losses, poor network performance
- **Typical values**: 90-99%

#### QoS Score
- **High QoS** (> 0.8): Excellent overall performance
- **Moderate QoS** (0.6-0.8): Acceptable performance
- **Low QoS** (< 0.6): Poor overall performance
- **Typical values**: 0.7-0.9

## Output Files

### NetAnim Files (Primary Output)

**Location**: `./animations/` or `./results/` (depending on configuration)

**Naming Convention**: `animation_{config_hash}_{timestamp}.xml` or custom name

**Format**: XML file compatible with NetAnim visualization tool

**Content**:
- Node positions and identifiers with descriptive labels
- Packet transmission events with timestamps
- Link information between nodes
- Protocol and modulation metadata
- Success/failure indicators for packets

**Usage**: 
```bash
# Open with NetAnim viewer
netanim animations/animation_abc123.xml

# Or use system default
xdg-open animations/animation_abc123.xml
```

**Why NetAnim is primary output:**
- Immediate visual understanding of network behavior
- Intuitive representation of packet flow and collisions
- Protocol-specific color coding for quick identification
- Timeline controls for detailed analysis
- Complements quantitative metrics with qualitative insights

### Trace Files

**Location**: `./results/` (or specified output directory)

**Naming Convention**: `trace_{config_hash}_{timestamp}.txt`

**Format**: Space-delimited text file with 5 fields per line:

```
client_id packet_size packet_delay success discard
1 1024 2345.67 1 0
1 1024 2456.78 1 0
2 512 3456.89 0 1
...
```

**Fields:**
- `client_id`: Source node identifier (integer)
- `packet_size`: Packet size in bytes (integer)
- `packet_delay`: End-to-end delay in microseconds (float)
- `success`: 1 if delivered, 0 if failed (boolean)
- `discard`: 1 if discarded, 0 if not discarded (boolean)

### Metrics Files

**Location**: `./results/` (or specified output directory)

**Naming Convention**: 
- JSON: `trace_{config_hash}_{timestamp}_metrics.json`
- CSV: `trace_{config_hash}_{timestamp}_metrics.csv`

**Content**: Calculated metrics (throughput, latency, jitter, PDR, QoS, spectral efficiency)

### NetAnim Files (Optional)

**Location**: `./results/` (or specified output directory)

**Naming Convention**: `anim_{config_hash}_{timestamp}.xml`

**Format**: XML file compatible with NetAnim visualization tool

**Content**:
- Node positions and identifiers
- Packet transmission events with timestamps
- Link information between nodes

**Usage**: Open with NetAnim tool to visualize network topology and packet flow

## Troubleshooting

### Common Issues

#### 1. "ns-3 not found" Error

**Problem**: CMake cannot find ns-3 installation

**Solutions**:
- Ensure ns-3 is built (not just downloaded)
- Set `NS3_DIR` environment variable:
  ```bash
  export NS3_DIR=/path/to/ns3
  cmake ..
  ```
- Check that ns-3 headers exist:
  ```bash
  ls /usr/local/include/ns3/
  ```

#### 2. "THz module not found" Warning

**Problem**: CMake cannot find THz module

**Solutions**:
- Verify the module exists:
  ```bash
  ls ThZ_module/thz/
  ```
- Ensure you're in the correct directory
- Check that the module structure is correct

#### 3. "Configuration Error: Invalid parameter" Error

**Problem**: Configuration parameter is outside valid range

**Solutions**:
- Check parameter ranges in the error message
- Verify configuration file syntax (JSON/YAML)
- Use configuration templates as starting point

#### 4. "Simulation Error: ns-3 initialization failed" Error

**Problem**: ns-3 simulation setup failed

**Solutions**:
- Check log file for detailed error messages
- Verify THz module is properly installed
- Ensure all dependencies are met
- Try with a simpler configuration (fewer nodes, shorter duration)

#### 5. "I/O Error: Cannot write to output directory" Error

**Problem**: Cannot write output files

**Solutions**:
- Check that output directory exists:
  ```bash
  mkdir -p ./results
  ```
- Verify write permissions:
  ```bash
  chmod 755 ./results
  ```
- Check disk space availability

#### 6. Build Errors

**Problem**: Compilation fails

**Solutions**:
- Ensure C++17 compiler support:
  ```bash
  gcc --version  # Should be 7+ or higher
  ```
- Update compiler if needed:
  ```bash
  sudo apt install gcc-9 g++-9
  ```
- Try a clean build:
  ```bash
  rm -rf build && mkdir build && cd build && cmake ..
  ```

#### 7. WSL Path Issues

**Problem**: Cannot access Windows files from WSL

**Solutions**:
- Windows drives are mounted under `/mnt/`
- Use WSL path: `/mnt/c/Users/YourName/Documents/project`
- Check mount points: `mount | grep mnt`

### Getting Help

If you encounter issues not covered here:

1. Check the log file for detailed error messages
2. Run with `--verbose` flag for more output
3. Verify all dependencies are installed
4. Try with a minimal configuration
5. Check the project documentation in `docs/`

## Advanced Usage

### Parameter Sweeps

Create multiple configuration files with different parameters:

```bash
# Create configs directory
mkdir -p configs/sweep

# Generate configs with different node counts
for nodes in 10 20 30 40 50; do
  cat > configs/sweep/config_n${nodes}.json <<EOF
{
  "nodeCount": ${nodes},
  "packetSize": 1024,
  "interArrivalTime": 0.1,
  "protocol": "ADAPT_1",
  "modulation": "QPSK",
  "antennaType": "DIRECTIONAL",
  "simulationDuration": 10.0,
  "randomSeed": 42,
  "configuration": 1
}
EOF
done

# Run batch execution
./thz_sim batch --batch configs/sweep/ --parallel 0
```

### Reproducible Experiments

Use fixed random seeds for reproducibility:

```bash
# Run simulation with fixed seed
./thz_sim run --config config.json --seed 12345

# Run again with same seed - results will be identical
./thz_sim run --config config.json --seed 12345
```

### Using Cache for Faster Iterations

```bash
# First run - simulation executes
./thz_sim run --config config.json

# Second run - uses cached result (instant)
./thz_sim run --config config.json

# Force re-execution
./thz_sim cache invalidate <config_hash>
./thz_sim run --config config.json
```

### Batch Processing with Shell Scripts

```bash
#!/bin/bash
# run_experiments.sh

# Run experiments for different protocols
for protocol in CSMA ADAPT_1 CSMA_CA ADAPT_3; do
  echo "Running with protocol: $protocol"
  ./thz_sim run --nodes 20 --protocol $protocol \
    --output ./results/${protocol}/ --seed 42
done

# Analyze all results
for dir in ./results/*/; do
  for trace in ${dir}trace_*.txt; do
    ./thz_sim analyze --analyze $trace --format both
  done
done
```

### Integration with Analysis Tools

```bash
# Export to JSON and process with jq
./thz_sim analyze --analyze trace.txt --format json
cat results/trace_metrics.json | jq '.throughput'

# Export to CSV and process with awk
./thz_sim analyze --analyze trace.txt --format csv
awk -F',' '$1=="throughput" {print $2}' results/trace_metrics.csv
```

### Visualization with NetAnim

NetAnim is the primary visualization tool (enabled by default):

```bash
# Run with NetAnim enabled (default)
./thz_sim run --config config.json

# Output shows NetAnim file path:
📊 VISUALIZATION OUTPUT:
   NetAnim File: animations/simulation_abc123.xml
   View with: netanim animations/simulation_abc123.xml

# Open NetAnim viewer
netanim animations/simulation_abc123.xml

# Run demo for quick visualization
./thz_sim --demo

# Disable NetAnim for faster batch processing
./thz_sim run --config config.json --no-animation

# Custom NetAnim output path
./thz_sim run --config config.json --animation-output my_custom_viz.xml
```

**Comparing protocols visually:**

```bash
# Run same scenario with different protocols
./thz_sim run --nodes 20 --protocol CSMA --animation-output compare_csma.xml
./thz_sim run --nodes 20 --protocol ADAPT_1 --animation-output compare_adapt1.xml
./thz_sim run --nodes 20 --protocol CSMA_CA --animation-output compare_csmaca.xml
./thz_sim run --nodes 20 --protocol ADAPT_3 --animation-output compare_adapt3.xml

# Open animations side-by-side to compare:
# - CSMA (blue nodes): Simple, may show collision clusters
# - ADAPT-1 (green nodes): Fewer collisions, directional antennas
# - CSMA/CA (orange nodes): Minimal collisions, higher overhead
# - ADAPT-3 (purple nodes): Very few collisions, highest overhead
```

**For detailed NetAnim usage, see:** [NETANIM_GUIDE.md](NETANIM_GUIDE.md)

## Best Practices

1. **Use configuration files** instead of inline parameters for complex setups
2. **Set random seeds** for reproducible experiments
3. **Use batch execution** with parallel mode for parameter sweeps
4. **Check cache** before long runs to avoid duplicates
5. **Organize outputs** with custom directories for different experiments
6. **Use verbose mode** during development and debugging
7. **Validate configurations** before running expensive simulations
8. **Monitor disk space** when running many simulations
9. **Use templates** as starting points for new configurations
10. **Document experiments** with descriptive configuration file names

## See Also

- [NetAnim Visualization Guide](NETANIM_GUIDE.md) - Comprehensive NetAnim usage and interpretation
- [Build Instructions](BUILD.md) - Detailed build instructions
- [CLI Usage](CLI_USAGE.md) - Command-line interface reference
- [Configuration Module](CONFIG_MODULE.md) - Configuration details
- [Metrics Exporter](METRICS_EXPORTER.md) - Metrics calculation details
- [Architecture Documentation](ARCHITECTURE.md) - System architecture
- [Tutorial](TUTORIAL.md) - Step-by-step tutorial
