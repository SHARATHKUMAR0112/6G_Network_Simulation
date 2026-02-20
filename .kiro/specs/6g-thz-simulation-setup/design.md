# Design Document: 6G THz Network Simulation - C++ Modular Architecture

## Overview

This design document describes the refactoring of the existing monolithic 6G THz simulation system into a modular, industrial-grade C++ architecture. The current system consists of a single large C++ file (Thz_Demo.cc) that handles all aspects of simulation setup and execution, with Python scripts for post-processing. This design transforms it into a well-structured system with clear separation of concerns, maintainability, and extensibility.

### Design Goals

1. **Modularity**: Separate concerns into independent, testable modules
2. **Maintainability**: Clean code structure with clear interfaces and documentation
3. **Performance**: Keep C++ as the core execution engine for maximum performance
4. **Extensibility**: Easy to add new protocols, metrics, or visualization types
5. **Compatibility**: Maintain full compatibility with existing ns-3 THz module
6. **Testability**: Support comprehensive unit and integration testing

### Key Design Decisions

- **Language**: C++ for core simulation and metrics (performance-critical), optional Python for visualization
- **Build System**: CMake for cross-platform build configuration
- **Testing**: Google Test for unit testing
- **Configuration**: JSON/YAML for human-readable configuration files
- **Logging**: Custom logger with multiple levels and rotation
- **Error Handling**: Exception-based with custom exception hierarchy

## Architecture

### High-Level Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                     CLI Application                          │
│                   (main executable)                          │
└────────────────────┬────────────────────────────────────────┘
                     │
        ┌────────────┼────────────┐
        │            │            │
        ▼            ▼            ▼
┌──────────────┐ ┌──────────────┐ ┌──────────────┐
│Configuration │ │  Execution   │ │   Metrics    │
│   Module     │ │   Module     │ │   Module     │
└──────────────┘ └──────┬───────┘ └──────────────┘
                        │
                        ▼
                ┌──────────────┐
                │ Simulation   │
                │    Core      │
                │  (ns-3 +     │
                │ THz Module)  │
                └──────────────┘
```

### Module Dependencies

- **CLI** depends on: Configuration, Execution, Metrics
- **Execution** depends on: Configuration, Simulation Core
- **Metrics** depends on: Configuration (for parameters)
- **Simulation Core** depends on: Configuration, ns-3, THz Module


## Components and Interfaces

### 1. Configuration Module

**Namespace**: `thz::config`

**Purpose**: Manage simulation parameters, validate configurations, and provide configuration templates.

**Key Classes**:

#### SimulationConfig
```cpp
class SimulationConfig {
public:
    // Factory methods
    static SimulationConfig fromJSON(const std::string& filepath);
    static SimulationConfig fromYAML(const std::string& filepath);
    static SimulationConfig createNanoscale();
    static SimulationConfig createMacroscale();
    static SimulationConfig createHighDensity();
    
    // Validation
    void validate() const; // throws ConfigurationError
    
    // Accessors
    int getNodeCount() const;
    int getPacketSize() const;
    double getInterArrivalTime() const;
    MACProtocol getProtocol() const;
    ModulationScheme getModulation() const;
    int getRandomSeed() const;
    
    // Serialization
    std::string toJSON() const;
    std::string toYAML() const;
    std::string computeHash() const;
    
private:
    int nodeCount;
    int packetSize;
    double interArrivalTime;
    MACProtocol protocol;
    ModulationScheme modulation;
    AntennaType antennaType;
    int randomSeed;
    double simulationDuration;
    int configuration; // 1, 20-29
    // ... other parameters
};
```

#### ConfigValidator
```cpp
class ConfigValidator {
public:
    static void validateNodeCount(int count);
    static void validatePacketSize(int size);
    static void validateInterArrivalTime(double time);
    static void validateProtocol(MACProtocol protocol);
    static void validateModulation(ModulationScheme modulation);
};
```

#### Enumerations
```cpp
enum class MACProtocol {
    CSMA,      // 0-way handshake
    ADAPT_1,   // 1-way handshake
    CSMA_CA,   // 2-way handshake
    ADAPT_3    // 3-way handshake
};

enum class ModulationScheme {
    BPSK,
    QPSK,
    PSK_8,
    QAM_16,
    QAM_64
};

enum class AntennaType {
    DIRECTIONAL,
    OMNIDIRECTIONAL
};
```


### 2. Simulation Core Module

**Namespace**: `thz::sim`

**Purpose**: Refactor the monolithic Thz_Demo.cc into modular, testable components.

**Key Classes**:

#### SimulationRunner
```cpp
class SimulationRunner {
public:
    explicit SimulationRunner(const SimulationConfig& config);
    
    void setup();
    void run();
    void cleanup();
    
    std::string getTraceFilePath() const;
    
private:
    SimulationConfig config_;
    std::unique_ptr<NetworkBuilder> networkBuilder_;
    std::unique_ptr<NodeConfigurator> nodeConfigurator_;
    std::unique_ptr<MobilityManager> mobilityManager_;
    std::unique_ptr<ProtocolConfigurator> protocolConfigurator_;
    std::unique_ptr<ApplicationManager> applicationManager_;
};
```

#### NetworkBuilder
```cpp
class NetworkBuilder {
public:
    explicit NetworkBuilder(const SimulationConfig& config);
    
    void createNodes();
    void setupChannel();
    void installInternetStack();
    void assignAddresses();
    void populateARPCache();
    
    ns3::NodeContainer getServerNodes() const;
    ns3::NodeContainer getClientNodes() const;
    ns3::NetDeviceContainer getDevices() const;
    
private:
    SimulationConfig config_;
    ns3::NodeContainer serverNodes_;
    ns3::NodeContainer clientNodes_;
    ns3::Ptr<ns3::THzChannel> channel_;
    ns3::NetDeviceContainer devices_;
};
```

#### NodeConfigurator
```cpp
class NodeConfigurator {
public:
    explicit NodeConfigurator(const SimulationConfig& config);
    
    void configurePhyLayer(ns3::NetDeviceContainer& devices);
    void configureMacLayer(ns3::NetDeviceContainer& devices);
    void configureAntennas(ns3::NetDeviceContainer& devices);
    
private:
    SimulationConfig config_;
    
    double calculateNoiseFloor() const;
    double calculateCarrierSenseThreshold() const;
    double calculateSINRThreshold() const;
};
```

#### MobilityManager
```cpp
class MobilityManager {
public:
    explicit MobilityManager(const SimulationConfig& config);
    
    void setupServerMobility(ns3::NodeContainer& nodes);
    void setupClientMobility(
    explicit ApplicationManager(const SimulationConfig& config);
    
    void installServerApplications(ns3::NodeContainer& servers,
                                   const ns3::Ipv4InterfaceContainer& interfaces);
    void installClientApplications(ns3::NodeContainer& clients,
                                   const ns3::Ipv4InterfaceContainer& interfaces);
    
private:
    SimulationConfig config_;
};
```

 ApplicationManager {
public:ns3::NodeContainer& nodes);
    
private:
    SimulationConfig config_;
    double radius_;
};
```

#### ProtocolConfigurator
```cpp
class ProtocolConfigurator {
public:
    explicit ProtocolConfigurator(const SimulationConfig& config);
    
    void configureADAPT(ns3::NetDeviceContainer& serverDevices,
                        ns3::NetDeviceContainer& clientDevices);
    void configureCSMA(ns3::NetDeviceContainer& devices);
    
private:
    SimulationConfig config_;
};
```

#### ApplicationManager
```cpp
class

### 2. Simulation Core Module

**Namespace**: `thz::sim`

**Purpose**: Refactor the monolithic Thz_Demo.cc into modular, testable components.

**Key Classes**:

#### SimulationRunner
Main orchestrator that coordinates all simulation components.

#### NetworkBuilder
Handles node creation, channel setup, and network stack installation.

#### NodeConfigurator
Configures PHY, MAC, and antenna layers based on configuration.

#### MobilityManager
Sets up node positions and mobility models.

#### ProtocolConfigurator
Configures MAC protocols (ADAPT, CSMA, CSMA/CA).

#### ApplicationManager
Installs and configures UDP client/server applications.


### 3. Execution Module

**Namespace**: `thz::exec`

**Purpose**: Orchestrate simulation execution, manage caching, and handle batch processing.

**Key Classes**:

#### SimulationExecutor
Executes single simulations with progress monitoring and error handling.

#### BatchExecutor
Manages multiple simulation runs with parallel execution support.

#### ResultCache
Caches simulation results indexed by configuration hash to avoid re-runs.

#### ProgressMonitor
Tracks and reports simulation progress with callbacks.


### 4. Metrics Module

**Namespace**: `thz::metrics`

**Purpose**: Parse trace files and calculate network performance metrics.

**Key Classes**:

#### TraceEntry
Data structure representing a single trace file line.

#### TraceParser
Reads and parses trace files into structured data.

#### MetricsCalculator
Computes all performance metrics from trace data.

#### MetricsExporter
Exports metrics to JSON and CSV formats.


### 5. Utility Modules

**Namespace**: `thz::util`

**Purpose**: Provide cross-cutting concerns like logging and error handling.

**Key Classes**:

#### Logger
Thread-safe logging with multiple levels and file rotation.

#### Exception Hierarchy
Custom exceptions for different error types (ConfigurationError, SimulationError, IOError, ParseError).


## Data Models

### SimulationConfig
Encapsulates all simulation parameters with validation.

### TraceEntry
```cpp
struct TraceEntry {
    int clientId;
    int packetSize;      // bytes
    double packetDelay;  // microseconds
    bool success;
    bool discard;
};
```

### MetricsResult
```cpp
struct MetricsResult {
    double throughput;           // Mbps
    double spectralEfficiency;   // bits/s/Hz
    LatencyStats latency;
    JitterStats jitter;
    double pdr;                  // percentage
    double qos;                  // composite score
    std::map<int, NodeMetrics> perNodeMetrics;
};

struct LatencyStats {
    double mean;      // ms
    double stdDev;    // ms
    double min;       // ms
    double max;       // ms
    double p50;       // ms
    double p95;       // ms
    double p99;       // ms
};

struct JitterStats {
    double mean;      // ms
    double stdDev;    // ms
};

struct NodeMetrics {
    int nodeId;
    double throughput;
    LatencyStats latency;
    JitterStats jitter;
    double pdr;
};
```

### ExecutionStatus
```cpp
enum class ExecutionStatus {
    PENDING,
    RUNNING,
    COMPLETED,
    FAILED,
    CACHED
};

struct ExecutionResult {
    ExecutionStatus status;
    std::string traceFilePath;
    std::string errorMessage;
    double executionTime;  // seconds
    std::string configHash;
};
```


## Correctness Properties

*A property is a characteristic or behavior that should hold true across all valid executions of a system—essentially, a formal statement about what the system should do. Properties serve as the bridge between human-readable specifications and machine-verifiable correctness guarantees.*

### Property Reflection

After analyzing all acceptance criteria, I identified the following testable properties. Some properties were combined to eliminate redundancy:

- Configuration validation properties (2.4, 2.5, 16.1-16.6) can be combined into comprehensive validation properties
- File format properties (2.2, 2.3, 17.1-17.7, 18.1-18.6) cover parsing and generation
- Metrics calculation properties (19-23) are distinct and non-redundant
- Reproducibility (4.8, 26.1-26.5) is a single critical property
- Caching (7.1-7.6) ensures consistency

### Core Properties


Property 1: Configuration File Round Trip
*For any* valid SimulationConfig object, serializing to JSON then deserializing should produce an equivalent configuration
**Validates: Requirements 2.2**

Property 2: Configuration File Round Trip (YAML)
*For any* valid SimulationConfig object, serializing to YAML then deserializing should produce an equivalent configuration
**Validates: Requirements 2.3**

Property 3: Parameter Range Validation
*For any* parameter value within valid range, validation should succeed. *For any* parameter value outside valid range, validation should fail with descriptive error
**Validates: Requirements 2.4, 16.1, 16.2, 16.3, 16.6**

Property 4: Enum Parameter Validation
*For any* valid enum value (protocol, modulation, antenna type), validation should succeed. *For any* invalid enum value, validation should fail with descriptive error
**Validates: Requirements 2.5, 16.4, 16.5**

Property 5: Configuration Hash Determinism
*For any* SimulationConfig object, computing the hash multiple times should always return the same value. *For any* two identical configurations, their hashes should be equal
**Validates: Requirements 2.8**

Property 6: Simulation Reproducibility
*For any* SimulationConfig with a specific random seed, running the simulation multiple times should produce identical trace files (same packet events, delays, success/failure)
**Validates: Requirements 4.8, 26.1, 26.2, 26.4**

Property 7: Trace File Format Consistency
*For any* simulation run, the generated trace file should have exactly 5 space-delimited fields per line (client_id, packet_size, packet_delay, success, discard)
**Validates: Requirements 17.1, 17.2, 17.3, 17.4, 17.5, 17.6, 17.7**

Property 8: Trace File Parsing Robustness
*For any* valid trace file, parsing should succeed and extract all fields with correct types. *For any* malformed line, parser should skip it and log a warning
**Validates: Requirements 18.1, 18.2, 18.3, 18.4**

Property 9: Throughput Calculation Correctness
*For any* trace data, throughput should equal (sum of successful packet sizes * 8) / simulation_duration, expressed in Mbps
**Validates: Requirements 19.1, 19.2, 19.3, 19.5, 19.6**

Property 10: Per-Node Metric Grouping
*For any* trace data, per-node metrics should only include packets from that specific node (client_id matches)
**Validates: Requirements 19.4, 20.6, 21.5, 22.5**

Property 11: Latency Statistics Calculation
*For any* set of successful packet delays, mean should equal sum/count, standard deviation should be correctly calculated, and min/max should be the actual minimum/maximum values
**Validates: Requirements 20.1, 20.2, 20.3, 20.4, 20.5**

Property 12: Jitter Calculation from Consecutive Delays
*For any* sequence of packet delays [d1, d2, ..., dn], jitter values should be [|d2-d1|, |d3-d2|, ..., |dn-d(n-1)|]
**Validates: Requirements 21.1, 21.2**

Property 13: Jitter Statistics Calculation
*For any* set of jitter values, mean and standard deviation should be correctly calculated
**Validates: Requirements 21.3, 21.4**

Property 14: PDR Calculation
*For any* trace data, PDR should equal (count of packets with success=1) / (total packet count) * 100
**Validates: Requirements 22.1, 22.2, 22.3, 22.4**

Property 15: Spectral Efficiency Calculation
*For any* throughput value and bandwidth, spectral efficiency should equal throughput / bandwidth, expressed in bits/s/Hz
**Validates: Requirements 23.4**

Property 16: Metrics Validation Range Checks
*For any* calculated metrics, throughput should be >= 0, latency should be > 0, PDR should be in range [0, 100], and jitter should be >= 0
**Validates: Requirements 5.9**

Property 17: Cache Lookup Consistency
*For any* configuration hash, querying the cache multiple times should return the same result (either cached data or cache miss)
**Validates: Requirements 7.2, 7.3, 7.4**

Property 18: Batch Execution Preserves Individual Results
*For any* set of configurations executed in batch, each individual result should be identical to running that configuration alone
**Validates: Requirements 6.1, 6.2, 6.3**

Property 19: Metrics Export Format Validity
*For any* MetricsResult exported to JSON, the output should be valid JSON parseable by standard JSON parsers. *For any* MetricsResult exported to CSV, the output should be valid CSV with headers
**Validates: Requirements 28.1, 28.2, 28.5**

Property 20: Configuration Template Validity
*For any* configuration template (nanoscale, macroscale, high-density), the generated configuration should pass validation
**Validates: Requirements 25.1, 25.2, 25.3**


## Error Handling

### Exception Hierarchy

```cpp
namespace thz::util {

class THzException : public std::runtime_error {
public:
    explicit THzException(const std::string& message);
};

class ConfigurationError : public THzException {
public:
    ConfigurationError(const std::string& paramName, 
                      const std::string& message);
};

class SimulationError : public THzException {
public:
    explicit SimulationError(const std::string& message);
};

class IOError : public THzException {
public:
    IOError(const std::string& filepath, const std::string& reason);
};

class ParseError : public THzException {
public:
    ParseError(const std::string& filepath, int lineNumber, 
               const std::string& reason);
};

} // namespace thz::util
```

### Error Handling Strategy

1. **Configuration Errors**: Throw ConfigurationError with parameter name and valid range
2. **Simulation Errors**: Throw SimulationError with detailed diagnostic information
3. **File I/O Errors**: Throw IOError with file path and system error reason
4. **Parse Errors**: Throw ParseError with file path, line number, and reason
5. **Partial Results**: Preserve partial results before throwing exceptions when possible
6. **Logging**: Log all exceptions with full context before propagating


## Testing Strategy

### Dual Testing Approach

The system requires both unit tests and property-based tests for comprehensive coverage:

- **Unit tests**: Verify specific examples, edge cases, and error conditions
- **Property tests**: Verify universal properties across all inputs
- Both are complementary and necessary for comprehensive coverage

### Unit Testing

Unit tests focus on:
- Specific configuration examples (nanoscale, macroscale templates)
- Edge cases (empty trace files, single packet, malformed data)
- Error conditions (missing files, invalid parameters)
- Integration points between modules
- CLI command invocations

**Framework**: Google Test (gtest)

**Coverage Target**: Minimum 70% code coverage

**Example Unit Tests**:
- Test loading a specific JSON configuration file
- Test parsing a trace file with known content
- Test handling of empty trace file
- Test CLI with --help flag
- Test configuration template generation

### Property-Based Testing

Property tests focus on:
- Universal properties that hold for all inputs
- Comprehensive input coverage through randomization
- Round-trip properties (serialize/deserialize)
- Calculation correctness across random data
- Reproducibility with same seeds

**Framework**: Google Test with custom property test harness or RapidCheck

**Configuration**: Minimum 100 iterations per property test (due to randomization)

**Property Test Tags**: Each property test must reference its design document property
- Format: `// Feature: 6g-thz-simulation-setup, Property N: [property text]`

**Example Property Tests**:
- Property 1: Generate random configs, serialize to JSON, deserialize, verify equality
- Property 6: Generate random config with seed, run twice, verify identical traces
- Property 9: Generate random trace data, calculate throughput, verify formula
- Property 14: Generate random trace data, calculate PDR, verify ratio

### Test Organization

```
tests/
├── unit/
│   ├── config_test.cpp
│   ├── metrics_test.cpp
│   ├── trace_parser_test.cpp
│   └── cli_test.cpp
├── property/
│   ├── config_properties_test.cpp
│   ├── metrics_properties_test.cpp
│   ├── reproducibility_test.cpp
│   └── trace_format_test.cpp
└── integration/
    ├── end_to_end_test.cpp
    └── batch_execution_test.cpp
```

### Testing Guidelines

1. **Unit tests** should be fast (< 1 second each)
2. **Property tests** may take longer due to 100+ iterations
3. **Integration tests** may run actual simulations (use small configurations)
4. All tests should be deterministic (use fixed seeds for randomization)
5. Tests should clean up resources (temp files, etc.)
6. Use test fixtures for common setup/teardown


## Implementation Details

### Directory Structure

```
6g-thz-simulation/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── config/
│   │   ├── simulation_config.h
│   │   ├── simulation_config.cpp
│   │   ├── config_validator.h
│   │   └── config_validator.cpp
│   ├── sim/
│   │   ├── simulation_runner.h
│   │   ├── simulation_runner.cpp
│   │   ├── network_builder.h
│   │   ├── network_builder.cpp
│   │   ├── node_configurator.h
│   │   ├── node_configurator.cpp
│   │   ├── mobility_manager.h
│   │   ├── mobility_manager.cpp
│   │   ├── protocol_configurator.h
│   │   ├── protocol_configurator.cpp
│   │   ├── application_manager.h
│   │   └── application_manager.cpp
│   ├── exec/
│   │   ├── simulation_executor.h
│   │   ├── simulation_executor.cpp
│   │   ├── batch_executor.h
│   │   ├── batch_executor.cpp
│   │   ├── result_cache.h
│   │   └── result_cache.cpp
│   ├── metrics/
│   │   ├── trace_parser.h
│   │   ├── trace_parser.cpp
│   │   ├── metrics_calculator.h
│   │   ├── metrics_calculator.cpp
│   │   ├── metrics_exporter.h
│   │   └── metrics_exporter.cpp
│   ├── util/
│   │   ├── logger.h
│   │   ├── logger.cpp
│   │   ├── exceptions.h
│   │   └── exceptions.cpp
│   └── main.cpp
├── include/
│   └── thz/
│       ├── config.h
│       ├── sim.h
│       ├── exec.h
│       ├── metrics.h
│       └── util.h
├── tests/
│   ├── unit/
│   ├── property/
│   └── integration/
├── python/
│   ├── bindings.cpp (pybind11)
│   └── visualization.py
├── configs/
│   ├── nanoscale.json
│   ├── macroscale.json
│   └── high_density.json
├── docs/
│   ├── Doxyfile
│   ├── architecture.md
│   └── tutorial.md
└── ThZ_module/
    └── thz/ (existing THz module)
```

### Build Configuration (CMakeLists.txt)

```cmake
cmake_minimum_required(VERSION 3.15)
project(THzSimulation VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find ns-3
find_package(ns3 REQUIRED)

# Find dependencies
find_package(nlohmann_json REQUIRED)  # JSON parsing
find_package(yaml-cpp REQUIRED)        # YAML parsing
find_package(GTest REQUIRED)           # Testing

# Optional: Python bindings
option(BUILD_PYTHON_BINDINGS "Build Python bindings" OFF)
if(BUILD_PYTHON_BINDINGS)
    find_package(pybind11 REQUIRED)
endif()

# Source files
add_subdirectory(src)

# Tests
enable_testing()
add_subdirectory(tests)

# Documentation
find_package(Doxygen)
if(DOXYGEN_FOUND)
    add_custom_target(docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_SOURCE_DIR}/docs/Doxyfile
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Generating API documentation with Doxygen"
    )
endif()
```

### README Requirements

The README.md file must include:

1. **Prerequisites**:
   - Windows 10/11 with WSL2 enabled
   - Ubuntu 20.04 or later installed in WSL2
   - ns-3 installed in WSL Ubuntu environment
   - C++17 compatible compiler (g++ 9+ or clang++ 10+)
   - CMake 3.15+
   - Required libraries: nlohmann-json, yaml-cpp, Google Test

2. **Build Instructions** (WSL Ubuntu Terminal):
   ```bash
   # Open WSL Ubuntu terminal
   cd /mnt/c/path/to/6g-thz-simulation
   mkdir build && cd build
   cmake ..
   make -j$(nproc)
   ```

3. **Running Tests** (WSL Ubuntu Terminal):
   ```bash
   cd build
   ctest
   # Or run specific test
   ./tests/unit/config_test
   ```

4. **Running Simulations** (WSL Ubuntu Terminal):
   ```bash
   # Single simulation
   ./thz_sim --config ../configs/nanoscale.json
   
   # Batch execution
   ./thz_sim --batch ../configs/
   
   # Analyze existing trace
   ./thz_sim --analyze ../results/trace_abc123.txt
   ```

5. **Important Notes**:
   - All builds and executions MUST be done in WSL Ubuntu terminal
   - Do NOT use Windows PowerShell or CMD for building or running
   - Configuration files can be edited in Windows but accessed via `/mnt/c/` paths
   - Output files will be written to the specified output directory

### Key Implementation Notes

1. **Configuration Parsing**: Use nlohmann/json for JSON and yaml-cpp for YAML
2. **Logging**: Use spdlog or custom logger with rotating file handler
3. **Threading**: Use std::thread for parallel batch execution with thread pool
4. **Smart Pointers**: Use std::unique_ptr for ownership, std::shared_ptr when needed
5. **Const Correctness**: Mark all read-only methods as const
6. **RAII**: Use RAII for resource management (files, ns-3 objects)
7. **Namespace Organization**: All code in thz namespace with sub-namespaces

### Build and Execution Environment

**Platform**: Windows with WSL2 Ubuntu

**IMPORTANT**: All CMake builds and simulation executions MUST be performed in the WSL Ubuntu terminal, not in Windows PowerShell or CMD.

**Rationale**: 
- ns-3 is designed for Linux environments
- The THz module dependencies are Linux-specific
- CMake configuration and build tools work more reliably in native Linux environment
- Avoids path and library linking issues common in Windows builds

**Build Instructions**:
1. Open WSL Ubuntu terminal (not Windows terminal)
2. Navigate to project directory: `cd /mnt/c/path/to/project`
3. Create build directory: `mkdir build && cd build`
4. Configure with CMake: `cmake ..`
5. Build: `make -j$(nproc)`
6. Run tests: `ctest` or `make test`

**Execution Instructions**:
1. All simulation executables must be run from WSL Ubuntu terminal
2. Configuration files can be edited in Windows but must be accessed via `/mnt/c/` paths
3. Output files (traces, metrics, logs) will be written to Linux filesystem or `/mnt/c/` paths

**File Path Considerations**:
- Windows paths: `C:\Users\...` → WSL paths: `/mnt/c/Users/...`
- Use Linux-style paths in configuration files when running from WSL
- The system should handle both path formats gracefully in configuration parsing

### Integration with Existing Code

The refactoring preserves all existing functionality from Thz_Demo.cc:

1. **Network Setup**: Extracted to NetworkBuilder
2. **Mobility**: Extracted to MobilityManager
3. **PHY/MAC Configuration**: Extracted to NodeConfigurator
4. **Protocol Logic**: Extracted to ProtocolConfigurator
5. **Applications**: Extracted to ApplicationManager
6. **Trace Generation**: Remains in simulation core, called by SimulationRunner

All existing THz module code in ThZ_module/thz/ remains unchanged and is used through ns-3 APIs.


## Visualization Module (Optional Python Component)

While the core system is C++, visualization can be implemented in Python for flexibility and ease of use.

### Python Visualization Module

**Purpose**: Generate publication-quality plots from metrics data

**Dependencies**: matplotlib, numpy, pandas

**Key Functions**:

```python
def plot_latency_vs_nodes(metrics_file: str, output_file: str):
    """Generate line plot of latency vs number of nodes"""
    
def plot_throughput_vs_packet_size(metrics_file: str, output_file: str):
    """Generate line plot of throughput vs packet size"""
    
def plot_pdr_comparison(metrics_files: List[str], labels: List[str], output_file: str):
    """Generate bar chart comparing PDR across protocols"""
    
def plot_jitter_vs_latency(metrics_file: str, output_file: str):
    """Generate scatter plot of jitter vs latency correlation"""
```

### Publication-Quality Formatting

All plots should include:
- Font: Times New Roman or Arial, minimum 12pt for labels, 14pt for titles
- Resolution: 300 DPI minimum
- Grid lines for readability
- Axis labels with units
- Legend when multiple series present
- Tight layout to avoid label cutoff
- Export formats: PNG, PDF, SVG

### Integration with C++ Core

Two approaches:

1. **Python Bindings**: Use pybind11 to expose C++ classes to Python
2. **File-Based**: C++ exports metrics to JSON/CSV, Python reads and visualizes

File-based approach is simpler and maintains clear separation between C++ core and Python visualization.


## Migration Strategy

**IMPORTANT**: All development, building, and testing must be performed in WSL Ubuntu terminal.

### Phase 1: Core Infrastructure
1. Set up CMake build system (in WSL Ubuntu terminal)
2. Create directory structure
3. Implement Configuration Module
4. Implement Logger and Exception classes
5. Write unit tests for Configuration Module

### Phase 2: Simulation Core Refactoring
1. Extract NetworkBuilder from Thz_Demo.cc
2. Extract NodeConfigurator from Thz_Demo.cc
3. Extract MobilityManager from Thz_Demo.cc
4. Extract ProtocolConfigurator from Thz_Demo.cc
5. Extract ApplicationManager from Thz_Demo.cc
6. Implement SimulationRunner to orchestrate components
7. Verify refactored code produces identical results to original

### Phase 3: Execution and Metrics
1. Implement SimulationExecutor
2. Implement TraceParser
3. Implement MetricsCalculator
4. Implement MetricsExporter
5. Write unit and property tests for metrics

### Phase 4: Advanced Features
1. Implement BatchExecutor
2. Implement ResultCache
3. Implement CLI
4. Write integration tests

### Phase 5: Optional Components
1. Implement Python bindings (if desired)
2. Implement Python visualization module
3. Generate documentation

### Validation at Each Phase

After each phase, validate that:
1. All tests pass
2. Code compiles without warnings
3. Existing functionality is preserved
4. New functionality works as specified

