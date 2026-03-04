# Requirements Document: 6G THz Network Simulation - C++ Modular Architecture

## Introduction

This document specifies requirements for refactoring and upgrading the existing 6G THz network simulation system into an industrial-grade, modular C++ architecture. The system is built on ns-3 network simulator with custom THz modules and currently exists as a monolithic C++ simulation file (Thz_Demo.cc) with Python post-processing scripts. This refactoring will modularize the codebase into clean, maintainable C++ components while preserving all simulation capabilities including ADAPT protocols, various modulation schemes, and comprehensive metrics analysis. The target platform is Windows with WSL2 running Ubuntu, supporting reproducible research-grade network simulations.

NetAnim visualization is the primary output mechanism for showcasing simulation results, providing real-time visual representation of network topology, node mobility, and packet transmission dynamics. All simulations generate NetAnim XML output by default to enable immediate visual analysis.

## Glossary

- **Simulation_System**: The complete modular C++ 6G THz network simulation system
- **THz_Module**: The ns-3 contrib module implementing THz band communication models (existing in ThZ_module/thz/)
- **Simulation_Core**: The refactored C++ simulation engine built on ns-3
- **Configuration_Module**: C++ component managing simulation parameters and scenarios
- **Execution_Module**: C++ component orchestrating simulation runs
- **Metrics_Module**: C++ component calculating network performance metrics from trace data
- **Visualization_Module**: C++ or Python component generating publication-quality graphs
- **Trace_File**: Output file containing per-packet simulation data (client_id, packet_size, packet_delay, success, discard)
- **WSL2_Environment**: Windows Subsystem for Linux 2 running Ubuntu
- **NetAnim**: Network animator tool for visualizing ns-3 simulations - the primary output mechanism for showcasing simulation results
- **NetAnim_XML**: XML file format containing network topology, node positions, and packet transmission events for visualization
- **ADAPT_Protocol**: Adaptive directional antenna protocol for THz communication (ADAPT-1, ADAPT-3)
- **PDR**: Packet Delivery Ratio - percentage of successfully delivered packets
- **QoS**: Quality of Service metric
- **Spectral_Efficiency**: Data throughput per unit bandwidth
- **Modulation_Scheme**: Signal modulation type (BPSK, QPSK, 8-PSK, 16-QAM, 64-QAM)
- **MAC_Protocol**: Medium Access Control protocol (CSMA, ADAPT-1, CSMA/CA, ADAPT-3)

## Requirements

### Requirement 1: Modular Architecture Design

**User Story:** As a developer, I want a modular C++ architecture, so that I can maintain, extend, and test components independently.

#### Acceptance Criteria

1. THE Simulation_System SHALL separate concerns into distinct C++ modules (Configuration, Execution, Metrics, Visualization)
2. THE Simulation_System SHALL define clear interfaces between modules using abstract base classes
3. THE Simulation_System SHALL minimize coupling between modules through dependency injection
4. THE Simulation_System SHALL support independent compilation of modules
5. THE Simulation_System SHALL use namespaces to organize code (e.g., thz::config, thz::sim, thz::metrics)
6. THE Simulation_System SHALL follow SOLID principles for class design

### Requirement 2: Configuration Module

**User Story:** As a researcher, I want a C++ configuration system with NetAnim enabled by default, so that I can define and validate simulation parameters programmatically while ensuring visualization output.

#### Acceptance Criteria

1. THE Configuration_Module SHALL provide a SimulationConfig class encapsulating all simulation parameters
2. THE Configuration_Module SHALL support loading configurations from JSON files
3. THE Configuration_Module SHALL support loading configurations from YAML files
4. THE Configuration_Module SHALL validate parameter ranges (node_count: 1-100, packet_size: 64-1500, inter_arrival_time: 0.001-10.0)
5. THE Configuration_Module SHALL validate enum parameters (protocol, modulation, antenna_type)
6. WHEN validation fails, THE Configuration_Module SHALL throw descriptive exceptions with parameter names and valid ranges
7. THE Configuration_Module SHALL provide factory methods for common scenario templates (nanoscale, macroscale, high-density)
8. THE Configuration_Module SHALL compute deterministic hashes for configuration identity
9. THE Configuration_Module SHALL set animation_enabled to true by default in all configurations
10. THE Configuration_Module SHALL include animation output path in configuration with sensible defaults

### Requirement 3: Simulation Core Refactoring

**User Story:** As a developer, I want the monolithic Thz_Demo.cc refactored into modular components, so that I can understand and modify the simulation logic easily.

#### Acceptance Criteria

1. THE Simulation_Core SHALL extract network setup logic into a NetworkBuilder class
2. THE Simulation_Core SHALL extract node configuration into a NodeConfigurator class
3. THE Simulation_Core SHALL extract mobility setup into a MobilityManager class
4. THE Simulation_Core SHALL extract protocol configuration into a ProtocolConfigurator class
5. THE Simulation_Core SHALL extract application setup into an ApplicationManager class
6. THE Simulation_Core SHALL provide a SimulationRunner class orchestrating all components
7. WHEN simulation runs, THE SimulationRunner SHALL initialize components in correct dependency order
8. THE Simulation_Core SHALL maintain compatibility with existing THz module in ThZ_module/thz/
9. THE Simulation_Core SHALL preserve all existing functionality (ADAPT protocols, modulation schemes, antenna configurations)

### Requirement 4: Execution Module

**User Story:** As a researcher, I want a C++ execution module, so that I can run simulations programmatically with full control.

#### Acceptance Criteria

1. THE Execution_Module SHALL provide a SimulationExecutor class for running single simulations
2. THE Execution_Module SHALL accept SimulationConfig objects as input
3. THE Execution_Module SHALL set up ns-3 environment based on configuration
4. THE Execution_Module SHALL execute simulation and capture results
5. THE Execution_Module SHALL handle errors gracefully and provide diagnostic information
6. THE Execution_Module SHALL support progress callbacks for monitoring
7. THE Execution_Module SHALL generate trace files with standardized naming convention (trace_{config_id}_{timestamp}.txt)
8. THE Execution_Module SHALL support reproducibility through random seed management

### Requirement 5: Metrics Module

**User Story:** As a researcher, I want C++ metrics calculation, so that I can analyze results without external scripts.

#### Acceptance Criteria

1. THE Metrics_Module SHALL provide a TraceParser class for reading trace files
2. THE Metrics_Module SHALL provide a MetricsCalculator class for computing performance metrics
3. THE Metrics_Module SHALL calculate throughput (aggregate and per-node) in Mbps
4. THE Metrics_Module SHALL calculate latency statistics (mean, std, min, max, percentiles) in milliseconds
5. THE Metrics_Module SHALL calculate jitter (delay variation) in milliseconds
6. THE Metrics_Module SHALL calculate PDR (Packet Delivery Ratio) as percentage
7. THE Metrics_Module SHALL calculate QoS composite score
8. THE Metrics_Module SHALL calculate spectral efficiency in bits/s/Hz
9. THE Metrics_Module SHALL validate calculated metrics for correctness (non-negative throughput, positive latency, PDR 0-100%)
10. THE Metrics_Module SHALL export metrics to JSON and CSV formats

### Requirement 6: Batch Execution Support

**User Story:** As a researcher, I want batch execution in C++, so that I can run parameter sweeps efficiently.

#### Acceptance Criteria

1. THE Execution_Module SHALL provide a BatchExecutor class for multiple simulations
2. THE BatchExecutor SHALL accept a vector of SimulationConfig objects
3. THE BatchExecutor SHALL support sequential execution mode
4. THE BatchExecutor SHALL support parallel execution mode with configurable thread count
5. WHEN executing in parallel, THE BatchExecutor SHALL limit concurrent simulations to available CPU cores
6. THE BatchExecutor SHALL track execution status for each configuration (pending, running, completed, failed)
7. WHEN a simulation fails, THE BatchExecutor SHALL log error and continue with remaining simulations
8. THE BatchExecutor SHALL generate summary report upon completion

### Requirement 7: Result Caching System

**User Story:** As a researcher, I want result caching in C++, so that I can avoid re-running expensive simulations.

#### Acceptance Criteria

1. THE Execution_Module SHALL implement a ResultCache class
2. WHEN simulation completes, THE ResultCache SHALL store results indexed by configuration hash
3. WHEN simulation is requested, THE ResultCache SHALL check for existing results
4. WHEN cached results exist, THE ResultCache SHALL offer to use cached data
5. THE ResultCache SHALL verify cache validity before returning cached results
6. THE ResultCache SHALL support cache invalidation and forced re-execution

### Requirement 8: Command-Line Interface

**User Story:** As a researcher, I want a C++ CLI with NetAnim as primary output, so that I can run simulations and immediately visualize results.

#### Acceptance Criteria

1. THE Simulation_System SHALL provide a main executable accepting command-line arguments
2. THE CLI SHALL support running single simulations with inline parameters (--nodes, --packet-size, --protocol, etc.)
3. THE CLI SHALL support running simulations from configuration files (--config path/to/config.json)
4. THE CLI SHALL support batch execution from configuration directory (--batch path/to/configs/)
5. THE CLI SHALL support metrics analysis from trace files (--analyze path/to/trace.txt)
6. THE CLI SHALL display help information with --help flag
7. WHEN execution succeeds, THE CLI SHALL return exit code 0
8. WHEN execution fails, THE CLI SHALL return non-zero exit code and error message
9. WHEN simulation completes, THE CLI SHALL display NetAnim file path as the first output line
10. WHEN simulation completes, THE CLI SHALL provide command to open NetAnim viewer (netanim <file>)
11. THE CLI SHALL support --no-animation flag to disable NetAnim generation when not needed

### Requirement 9: Logging System

**User Story:** As a developer, I want comprehensive C++ logging, so that I can debug issues and audit execution.

#### Acceptance Criteria

1. THE Simulation_System SHALL implement a Logger class with multiple log levels (DEBUG, INFO, WARNING, ERROR)
2. THE Logger SHALL write logs to file with timestamps and component names
3. THE Logger SHALL support log rotation when file size exceeds 10 MB
4. THE Logger SHALL support console output for verbose mode
5. THE Logger SHALL be thread-safe for parallel execution
6. THE Simulation_System SHALL log all major operations (simulation start/end, configuration loading, errors)

### Requirement 10: Error Handling

**User Story:** As a developer, I want robust error handling, so that I can diagnose and recover from failures.

#### Acceptance Criteria

1. THE Simulation_System SHALL define custom exception classes for different error types (ConfigurationError, SimulationError, IOError)
2. THE Simulation_System SHALL use exceptions for error propagation
3. WHEN simulation fails, THE Simulation_System SHALL log detailed error information including stack trace
4. WHEN file I/O fails, THE Simulation_System SHALL report specific file path and error reason
5. WHEN validation fails, THE Simulation_System SHALL report which parameters failed and expected ranges
6. THE Simulation_System SHALL preserve partial results when possible

### Requirement 11: Build System

**User Story:** As a developer, I want a modern build system, so that I can compile the project easily.

#### Acceptance Criteria

1. THE Simulation_System SHALL use CMake for build configuration
2. THE CMake configuration SHALL detect ns-3 installation automatically
3. THE CMake configuration SHALL verify THz module presence in contrib directory
4. THE CMake configuration SHALL link against required ns-3 libraries (core, network, internet, applications, mobility, flow-monitor, netanim)
5. THE CMake configuration SHALL support debug and release build types
6. THE CMake configuration SHALL generate compile_commands.json for IDE support
7. WHEN build fails, THE build system SHALL report clear error messages with file and line numbers

### Requirement 12: Unit Testing Framework

**User Story:** As a developer, I want C++ unit tests, so that I can verify component correctness.

#### Acceptance Criteria

1. THE Simulation_System SHALL use Google Test framework for unit testing
2. THE Simulation_System SHALL include unit tests for Configuration_Module (validation, parsing, hashing)
3. THE Simulation_System SHALL include unit tests for Metrics_Module (throughput, latency, PDR calculations)
4. THE Simulation_System SHALL include unit tests for TraceParser (valid files, malformed files, empty files)
5. THE Simulation_System SHALL achieve minimum 70% code coverage
6. THE build system SHALL support running tests with a single command (make test or ctest)
7. WHEN tests fail, THE test framework SHALL report which tests failed and why

### Requirement 13: Python Integration (Optional)

**User Story:** As a researcher, I want optional Python bindings, so that I can use Python for visualization while keeping C++ core.

#### Acceptance Criteria

1. WHERE Python integration is desired, THE Simulation_System SHALL provide Python bindings using pybind11
2. WHERE Python bindings exist, THE Simulation_System SHALL expose Configuration_Module classes
3. WHERE Python bindings exist, THE Simulation_System SHALL expose Execution_Module classes
4. WHERE Python bindings exist, THE Simulation_System SHALL expose Metrics_Module classes
5. WHERE Python bindings exist, THE Visualization_Module MAY be implemented in Python using matplotlib
6. THE Python bindings SHALL maintain the same interface as C++ API

### Requirement 14: Visualization Support

**User Story:** As a researcher, I want visualization capabilities, so that I can generate publication-quality plots.

#### Acceptance Criteria

1. THE Visualization_Module SHALL support generating line plots for metrics vs parameters (latency vs nodes, throughput vs packet size)
2. THE Visualization_Module SHALL support generating scatter plots for correlation analysis (jitter vs latency)
3. THE Visualization_Module SHALL support generating bar charts for protocol comparisons
4. THE Visualization_Module SHALL apply publication-quality formatting (fonts 12pt+, 300 DPI, grid lines)
5. THE Visualization_Module SHALL export plots to PNG, PDF, and SVG formats
6. THE Visualization_Module MAY be implemented in C++ (using gnuplot-iostream) or Python (using matplotlib)

### Requirement 15: Documentation

**User Story:** As a developer, I want comprehensive documentation with NetAnim visualization examples, so that I can understand and use the system effectively.

#### Acceptance Criteria

1. THE Simulation_System SHALL include Doxygen comments for all public APIs
2. THE Simulation_System SHALL generate API documentation from Doxygen comments
3. THE Simulation_System SHALL include README with build instructions and dependencies
4. THE Simulation_System SHALL include user guide with CLI examples featuring NetAnim visualization
5. THE Simulation_System SHALL include architecture documentation explaining module interactions
6. THE Simulation_System SHALL include tutorial for running first simulation and viewing NetAnim output
7. THE Simulation_System SHALL include NetAnim visualization guide explaining node colors, packet animations, and interpretation
8. THE Simulation_System SHALL include example NetAnim screenshots in documentation

### Requirement 16: Parameter Validation

**User Story:** As a researcher, I want comprehensive parameter validation, so that I catch configuration errors before simulation.

#### Acceptance Criteria

1. WHEN validating node count, THE Configuration_Module SHALL reject values less than 1 or greater than 100
2. WHEN validating packet size, THE Configuration_Module SHALL reject values less than 64 or greater than 1500 bytes
3. WHEN validating inter-arrival time, THE Configuration_Module SHALL reject values less than 0.001 or greater than 10.0 seconds
4. WHEN validating protocol, THE Configuration_Module SHALL reject values not in allowed list (CSMA, ADAPT-1, CSMA/CA, ADAPT-3)
5. WHEN validating modulation, THE Configuration_Module SHALL reject values not in allowed list (BPSK, QPSK, 8-PSK, 16-QAM, 64-QAM)
6. WHEN validation fails, THE Configuration_Module SHALL report specific parameter name, provided value, and valid range

### Requirement 17: Trace File Generation

**User Story:** As a researcher, I want structured trace file output, so that I can analyze simulation results.

#### Acceptance Criteria

1. WHEN simulation runs, THE Simulation_Core SHALL generate a trace file with one line per packet transmission
2. WHEN writing trace entries, THE Simulation_Core SHALL include client_id for packet source identification
3. WHEN writing trace entries, THE Simulation_Core SHALL include packet_size in bytes
4. WHEN writing trace entries, THE Simulation_Core SHALL include packet_delay in microseconds
5. WHEN writing trace entries, THE Simulation_Core SHALL include success flag (1 for delivered, 0 for failed)
6. WHEN writing trace entries, THE Simulation_Core SHALL include discard flag (1 for discarded, 0 for not discarded)
7. THE Simulation_Core SHALL ensure trace files are valid space-delimited format with consistent structure

### Requirement 18: Trace File Parsing

**User Story:** As a researcher, I want robust trace file parsing, so that I can handle various file conditions.

#### Acceptance Criteria

1. WHEN parsing a trace file, THE TraceParser SHALL read all lines and validate format
2. WHEN parsing a trace file, THE TraceParser SHALL extract all five fields (client_id, packet_size, packet_delay, success, discard)
3. WHEN parsing encounters invalid lines, THE TraceParser SHALL log warnings and skip malformed entries
4. WHEN parsing completes, THE TraceParser SHALL return structured data with typed fields
5. WHEN a trace file is empty, THE TraceParser SHALL throw exception with descriptive message
6. WHEN a trace file is missing, THE TraceParser SHALL throw exception with expected path

### Requirement 19: Throughput Calculation

**User Story:** As a researcher, I want accurate throughput calculation, so that I can evaluate data transfer performance.

#### Acceptance Criteria

1. WHEN calculating throughput, THE MetricsCalculator SHALL sum all successfully delivered packet sizes
2. WHEN calculating throughput, THE MetricsCalculator SHALL divide total bytes by simulation duration
3. WHEN calculating throughput, THE MetricsCalculator SHALL express result in Mbps (megabits per second)
4. WHEN calculating per-node throughput, THE MetricsCalculator SHALL group packets by client_id
5. WHEN calculating aggregate throughput, THE MetricsCalculator SHALL sum across all nodes
6. THE MetricsCalculator SHALL calculate throughput only for packets with success flag equal to 1

### Requirement 20: Latency Analysis

**User Story:** As a researcher, I want comprehensive latency statistics, so that I can understand delay characteristics.

#### Acceptance Criteria

1. WHEN calculating latency, THE MetricsCalculator SHALL extract packet_delay values for successful packets
2. WHEN calculating latency statistics, THE MetricsCalculator SHALL compute mean latency across all packets
3. WHEN calculating latency statistics, THE MetricsCalculator SHALL compute standard deviation of latency
4. WHEN calculating latency statistics, THE MetricsCalculator SHALL compute minimum and maximum latency
5. WHEN calculating latency statistics, THE MetricsCalculator SHALL compute percentiles (50th, 95th, 99th)
6. WHEN calculating per-node latency, THE MetricsCalculator SHALL group by client_id
7. THE MetricsCalculator SHALL express latency in milliseconds

### Requirement 21: Jitter Calculation

**User Story:** As a researcher, I want jitter calculation, so that I can assess network stability.

#### Acceptance Criteria

1. WHEN calculating jitter, THE MetricsCalculator SHALL compute differences between consecutive packet delays
2. WHEN calculating jitter, THE MetricsCalculator SHALL take absolute values of delay differences
3. WHEN calculating jitter statistics, THE MetricsCalculator SHALL compute mean jitter
4. WHEN calculating jitter statistics, THE MetricsCalculator SHALL compute standard deviation of jitter
5. WHEN calculating per-node jitter, THE MetricsCalculator SHALL group packets by client_id
6. THE MetricsCalculator SHALL express jitter in milliseconds

### Requirement 22: Packet Delivery Ratio

**User Story:** As a researcher, I want PDR calculation, so that I can measure network reliability.

#### Acceptance Criteria

1. WHEN calculating PDR, THE MetricsCalculator SHALL count packets with success flag equal to 1
2. WHEN calculating PDR, THE MetricsCalculator SHALL count total packets transmitted
3. WHEN calculating PDR, THE MetricsCalculator SHALL divide successful packets by total packets
4. WHEN calculating PDR, THE MetricsCalculator SHALL express result as percentage (0 to 100)
5. WHEN calculating per-node PDR, THE MetricsCalculator SHALL group by client_id
6. WHEN no packets are transmitted, THE MetricsCalculator SHALL report PDR as 0 percent

### Requirement 23: QoS and Spectral Efficiency

**User Story:** As a researcher, I want QoS and spectral efficiency metrics, so that I can evaluate overall performance.

#### Acceptance Criteria

1. WHEN calculating QoS, THE MetricsCalculator SHALL combine throughput, latency, and PDR into composite score
2. WHEN calculating QoS, THE MetricsCalculator SHALL normalize each component to 0-1 range
3. WHEN calculating QoS, THE MetricsCalculator SHALL apply weighted combination (configurable weights)
4. WHEN calculating spectral efficiency, THE MetricsCalculator SHALL divide throughput by channel bandwidth
5. THE MetricsCalculator SHALL express spectral efficiency in bits/s/Hz

### Requirement 24: NetAnim Integration (Primary Output)

**User Story:** As a researcher, I want NetAnim visualization as the primary output, so that I can immediately see network behavior and showcase simulation results visually.

#### Acceptance Criteria

1. THE Simulation_Core SHALL generate NetAnim XML file by default for all simulations
2. WHEN generating animation, THE Simulation_Core SHALL include node positions and identifiers with descriptive labels
3. WHEN generating animation, THE Simulation_Core SHALL include packet transmission events with timestamps and metadata
4. WHEN generating animation, THE Simulation_Core SHALL include link information between nodes with directional antenna patterns
5. WHEN generating animation, THE Simulation_Core SHALL color-code packets by success/failure status
6. WHEN generating animation, THE Simulation_Core SHALL include node descriptions showing protocol and modulation scheme
7. THE Simulation_Core SHALL verify animation file is valid XML format
8. THE Simulation_Core SHALL name animation files with descriptive identifiers (animation_{config_id}_{timestamp}.xml)
9. WHEN simulation completes, THE Simulation_Core SHALL display NetAnim file path prominently in output
10. THE Configuration_Module SHALL include animation_enabled parameter defaulting to true

### Requirement 25: Configuration Templates

**User Story:** As a researcher, I want predefined configuration templates with NetAnim enabled, so that I can quickly set up common scenarios and immediately visualize results.

#### Acceptance Criteria

1. THE Configuration_Module SHALL provide a template for nanoscale scenarios (short range, high density)
2. THE Configuration_Module SHALL provide a template for macroscale scenarios (long range, moderate density)
3. THE Configuration_Module SHALL provide a template for high-density scenarios (many nodes, moderate range)
4. THE Configuration_Module SHALL allow customization of template parameters
5. THE Configuration_Module SHALL document each template's intended use case
6. THE Configuration_Module SHALL enable NetAnim animation in all templates by default
7. THE Configuration_Module SHALL configure appropriate animation update intervals for each template based on scenario scale

### Requirement 26: Reproducibility Support

**User Story:** As a researcher, I want reproducible experiments, so that I can verify results and share with collaborators.

#### Acceptance Criteria

1. WHEN executing a simulation, THE Execution_Module SHALL accept a random seed parameter
2. WHEN random seed is provided, THE Execution_Module SHALL pass it to ns-3 RNG initialization
3. WHEN random seed is not provided, THE Execution_Module SHALL generate and log a random seed
4. WHEN saving results, THE Execution_Module SHALL include random seed in metadata
5. THE Execution_Module SHALL log all software versions (ns-3, THz module, system version) in results metadata

### Requirement 27: Progress Monitoring

**User Story:** As a researcher, I want real-time progress monitoring with NetAnim output notification, so that I can track long-running simulations and know when visualization is ready.

#### Acceptance Criteria

1. WHEN a simulation is running, THE Execution_Module SHALL report current simulation time and progress percentage
2. WHEN a simulation is running, THE Execution_Module SHALL update progress at regular intervals
3. WHEN multiple simulations are queued, THE BatchExecutor SHALL display queue position and estimated completion time
4. WHEN a simulation completes, THE Execution_Module SHALL display total execution time and output file locations
5. WHEN a simulation completes, THE Execution_Module SHALL prominently display NetAnim file path with viewing instructions
6. THE Execution_Module SHALL support progress callbacks for custom monitoring

### Requirement 28: Metrics Export

**User Story:** As a researcher, I want to export metrics in standard formats, so that I can use external analysis tools.

#### Acceptance Criteria

1. WHEN exporting metrics, THE Metrics_Module SHALL support CSV format with headers
2. WHEN exporting metrics, THE Metrics_Module SHALL support JSON format with nested structure
3. WHEN exporting metrics, THE Metrics_Module SHALL include metadata (configuration, timestamp, version)
4. WHEN exporting metrics, THE Metrics_Module SHALL support per-node and aggregate data export
5. THE Metrics_Module SHALL validate exported files are well-formed

### Requirement 29: Code Quality Standards

**User Story:** As a developer, I want high code quality, so that the system is maintainable and extensible.

#### Acceptance Criteria

1. THE Simulation_System SHALL follow consistent naming conventions (PascalCase for classes, camelCase for methods, snake_case for variables)
2. THE Simulation_System SHALL limit function length to maximum 50 lines
3. THE Simulation_System SHALL limit class size to maximum 500 lines
4. THE Simulation_System SHALL use const correctness throughout
5. THE Simulation_System SHALL use smart pointers (std::unique_ptr, std::shared_ptr) instead of raw pointers
6. THE Simulation_System SHALL avoid code duplication through proper abstraction

### Requirement 30: Dependency Management

**User Story:** As a developer, I want clear dependency management, so that I can build the system reliably.

#### Acceptance Criteria

1. THE Simulation_System SHALL document all required dependencies (ns-3, C++17 compiler, CMake, Google Test)
2. THE Simulation_System SHALL document optional dependencies (pybind11, Python, matplotlib)
3. THE CMake configuration SHALL check for required dependencies and report missing ones
4. THE CMake configuration SHALL provide clear error messages when dependencies are missing
5. THE Simulation_System SHALL include a dependency installation script for Ubuntu/WSL2

### Requirement 31: NetAnim as Primary Showcase Output

**User Story:** As a researcher, I want NetAnim visualization prioritized as the primary demonstration output, so that I can immediately showcase simulation results to stakeholders and collaborators.

#### Acceptance Criteria

1. THE Simulation_System SHALL enable NetAnim generation by default in all configuration templates
2. WHEN running example simulations, THE Simulation_System SHALL automatically open NetAnim viewer if available
3. THE Simulation_System SHALL provide a quick-start command that runs a demo simulation and displays NetAnim output
4. THE Simulation_System SHALL include pre-generated NetAnim examples in the repository for immediate viewing
5. WHEN batch execution completes, THE BatchExecutor SHALL generate a summary NetAnim file showing all configurations
6. THE Simulation_System SHALL log NetAnim file generation as INFO level (not DEBUG) to ensure visibility
7. THE README SHALL feature NetAnim visualization prominently in the introduction with example screenshots
8. THE Simulation_System SHALL validate NetAnim installation and warn users if viewer is not available
9. WHEN NetAnim viewer is not installed, THE Simulation_System SHALL provide installation instructions
10. THE Configuration_Module SHALL reject configurations that disable animation unless explicitly forced with --no-animation flag
