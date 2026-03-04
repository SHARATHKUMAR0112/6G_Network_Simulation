# Implementation Plan: 6G THz Network Simulation - C++ Modular Architecture

## Overview

This implementation plan refactors the existing monolithic 6G THz simulation system (Thz_Demo.cc) into a modular, industrial-grade C++ architecture. The plan follows a phased approach, building infrastructure first, then refactoring the simulation core, and finally adding advanced features. Each task builds incrementally with validation through automated tests.

**IMPORTANT**: All CMake builds, test executions, and simulation runs must be performed in WSL Ubuntu terminal, not in Windows PowerShell or CMD. This ensures compatibility with ns-3 and the THz module dependencies.

## Tasks

- [x] 1. Project setup and build system
  - Create directory structure (src/, include/, tests/, configs/, docs/)
  - Create CMakeLists.txt with ns-3 detection and linking
  - Set up Google Test integration
  - Create basic README with build instructions (emphasizing WSL Ubuntu terminal usage)
  - Verify project compiles and links against ns-3 (in WSL Ubuntu terminal)
  - _Requirements: 11.1, 11.2, 11.3, 11.4, 11.5, 11.6, 11.7, 15.3_
  - **Note: All CMake builds and executions must be performed in WSL Ubuntu terminal**
      
- [x] 2. Core data structures and enumerations
  - [x] 2.1 Implement enumerations and basic types
    - Create MACProtocol enum (CSMA, ADAPT_1, CSMA_CA, ADAPT_3)
    - Create ModulationScheme enum (BPSK, QPSK, PSK_8, QAM_16, QAM_64)
    - Create AntennaType enum (DIRECTIONAL, OMNIDIRECTIONAL)
    - Create ExecutionStatus enum (PENDING, RUNNING, COMPLETED, FAILED, CACHED)
    - _Requirements: 2.1_
  
  - [x] 2.2 Implement data model structures
    - Create TraceEntry struct with all fields
    - Create LatencyStats struct
    - Create JitterStats struct
    - Create NodeMetrics struct
    - Create MetricsResult struct
    - Create ExecutionResult struct
    - _Requirements: 5.1, 5.2_

- [x] 3. Exception hierarchy and logging
  - [x] 3.1 Implement exception classes
    - Create THzException base class
    - Create ConfigurationError class
    - Create SimulationError class
    - Create IOError class
    - Create ParseError class
    - _Requirements: 10.1, 10.2, 10.3, 10.4, 10.5_
  
  - [x] 3.2 Implement Logger class
    - Implement multi-level logging (DEBUG, INFO, WARNING, ERROR)
    - Implement file output with timestamps and component names
    - Implement log rotation when size exceeds 10 MB
    - Implement console output for verbose mode
    - Make logger thread-safe
    - _Requirements: 9.1, 9.2, 9.3, 9.4, 9.5_

- [x] 4. Configuration Module
  - [x] 4.1 Implement SimulationConfig class
    - Implement all parameter fields with getters (nodeCount, packetSize, interArrivalTime, protocol, modulation, antennaType, randomSeed, simulationDuration, configuration)
    - Implement JSON parsing using nlohmann/json with fromJSON() factory method
    - Implement YAML parsing using yaml-cpp with fromYAML() factory method
    - Implement JSON serialization with toJSON() method
    - Implement YAML serialization with toYAML() method
    - Implement computeHash() for deterministic configuration identity hashing
    - _Requirements: 2.1, 2.2, 2.3, 2.8_
  
  - [ ]* 4.2 Write property test for configuration round-trip (JSON)
    - **Property 1: Configuration File Round Trip (JSON)**
    - Generate random valid SimulationConfig objects, serialize to JSON, deserialize, verify equality
    - Run minimum 100 iterations
    - **Validates: Requirements 2.2**
  
  - [ ]* 4.3 Write property test for configuration round-trip (YAML)
    - **Property 2: Configuration File Round Trip (YAML)**
    - Generate random valid SimulationConfig objects, serialize to YAML, deserialize, verify equality
    - Run minimum 100 iterations
    - **Validates: Requirements 2.3**
  
  - [ ]* 4.4 Write property test for configuration hash determinism
    - **Property 5: Configuration Hash Determinism**
    - Generate random configs, compute hash multiple times, verify consistency; verify identical configs have equal hashes
    - Run minimum 100 iterations
    - **Validates: Requirements 2.8**
  
  - [x] 4.5 Implement ConfigValidator class
    - Implement validateNodeCount (range: 1-100, throw ConfigurationError if outside range)
    - Implement validatePacketSize (range: 64-1500 bytes, throw ConfigurationError if outside range)
    - Implement validateInterArrivalTime (range: 0.001-10.0 seconds, throw ConfigurationError if outside range)
    - Implement validateProtocol (allowed: CSMA, ADAPT_1, CSMA_CA, ADAPT_3)
    - Implement validateModulation (allowed: BPSK, QPSK, PSK_8, QAM_16, QAM_64)
    - Implement validate() method that calls all validators and throws descriptive exceptions
    - _Requirements: 2.4, 2.5, 2.6, 16.1, 16.2, 16.3, 16.4, 16.5, 16.6_
  
  - [ ]* 4.6 Write property test for parameter range validation
    - **Property 3: Parameter Range Validation**
    - Generate random values within and outside valid ranges, verify validation succeeds/fails appropriately
    - Run minimum 100 iterations
    - **Validates: Requirements 2.4, 16.1, 16.2, 16.3, 16.6**
  
  - [ ]* 4.7 Write property test for enum parameter validation
    - **Property 4: Enum Parameter Validation**
    - Generate valid and invalid enum values, verify validation succeeds/fails appropriately
    - Run minimum 100 iterations
    - **Validates: Requirements 2.5, 16.4, 16.5**
  
  - [x] 4.8 Implement configuration templates
    - Implement createNanoscale() factory method (short range, high density parameters)
    - Implement createMacroscale() factory method (long range, moderate density parameters)
    - Implement createHighDensity() factory method (many nodes, moderate range parameters)
    - Document each template's intended use case
    - _Requirements: 2.7, 25.1, 25.2, 25.3, 25.4, 25.5_
  
  - [ ]* 4.9 Write property test for configuration template validity
    - **Property 20: Configuration Template Validity**
    - Generate all template types, verify each passes validation
    - Run minimum 100 iterations with template customizations
    - **Validates: Requirements 25.1, 25.2, 25.3**

- [x] 5. Checkpoint - Verify configuration module
  - Ensure all tests pass, ask the user if questions arise.


- [x] 6. Simulation Core - NetworkBuilder
  - [x] 6.1 Extract network setup logic from Thz_Demo.cc
    - Create NetworkBuilder class
    - Implement createNodes() method
    - Implement setupChannel() method with noise floor calculation
    - Implement installInternetStack() method
    - Implement assignAddresses() method
    - Implement populateARPCache() method
    - _Requirements: 3.1, 3.8_
  
  - [x] 6.2 Verify NetworkBuilder produces same network as original
    - Compare node count, addresses, and connectivity
    - _Requirements: 3.9_

- [x] 7. Simulation Core - NodeConfigurator
  - [x] 7.1 Extract PHY/MAC configuration from Thz_Demo.cc
    - Create NodeConfigurator class
    - Implement calculateNoiseFloor() method
    - Implement calculateCarrierSenseThreshold() method
    - Implement calculateSINRThreshold() method
    - Implement configurePhyLayer() method
    - Implement configureMacLayer() method
    - Implement configureAntennas() method
    - _Requirements: 3.2, 3.8_
  
  - [x] 7.2 Verify NodeConfigurator produces same PHY/MAC settings
    - Compare power levels, thresholds, and data rates
    - _Requirements: 3.9_

- [x] 8. Simulation Core - MobilityManager
  - [x] 8.1 Extract mobility setup from Thz_Demo.cc
    - Create MobilityManager class
    - Implement setupServerMobility() method (fixed position at origin)
    - Implement setupClientMobility() method (uniform disc distribution)
    - _Requirements: 3.3, 3.8_
  
  - [x] 8.2 Verify MobilityManager produces same node positions
    - Compare position distributions with same random seed
    - _Requirements: 3.9_

- [x] 9. Simulation Core - ProtocolConfigurator
  - [x] 9.1 Extract protocol configuration from Thz_Demo.cc
    - Create ProtocolConfigurator class
    - Implement configureADAPT() method for ADAPT-1 and ADAPT-3
    - Implement configureCSMA() method for CSMA and CSMA/CA
    - Handle all protocol-specific parameters (BO slots, RTS retry, turning speed)
    - _Requirements: 3.4, 3.8_
  
  - [x] 9.2 Verify ProtocolConfigurator produces same protocol behavior
    - Compare MAC parameters and handshake configuration
    - _Requirements: 3.9_

- [x] 10. Simulation Core - ApplicationManager
  - [x] 10.1 Extract application setup from Thz_Demo.cc
    - Create ApplicationManager class
    - Implement installServerApplications() method (UDP server)
    - Implement installClientApplications() method (UDP client with traffic generator)
    - Configure packet size and inter-arrival time from config
    - _Requirements: 3.5, 3.8_
  
  - [x] 10.2 Verify ApplicationManager produces same traffic patterns
    - Compare packet generation with same random seed
    - _Requirements: 3.9_

- [x] 11. Simulation Core - SimulationRunner
  - [x] 11.1 Implement SimulationRunner orchestration
    - Create SimulationRunner class with constructor accepting SimulationConfig
    - Implement setup() method that initializes all components in correct dependency order (NetworkBuilder → NodeConfigurator → MobilityManager → ProtocolConfigurator → ApplicationManager)
    - Implement run() method that executes ns-3 simulation with Simulator::Run()
    - Implement cleanup() method with Simulator::Destroy()
    - Implement getTraceFilePath() method
    - Implement trace file generation with naming convention: trace_{config_hash}_{timestamp}.txt
    - Ensure trace file has 5 space-delimited fields per line: client_id, packet_size, packet_delay, success, discard
    - _Requirements: 3.6, 3.7, 17.1, 17.2, 17.3, 17.4, 17.5, 17.6, 17.7_
  
  - [x] 11.2 Implement NetAnim integration
    - Generate NetAnim XML file when animation enabled in configuration
    - Include node positions and identifiers in XML
    - Include packet transmission events with timestamps
    - Include link information between nodes
    - Verify XML file is valid format
    - _Requirements: 24.1, 24.2, 24.3, 24.4, 24.5_
  
  - [x] 11.3 Verify SimulationRunner produces identical results to original Thz_Demo.cc
    - Run same configuration with both implementations using identical random seed
    - Compare trace files line-by-line for exact match
    - Verify all packet events, delays, and success/discard flags match
    - _Requirements: 3.9_
  
  - [ ]* 11.4 Write property test for simulation reproducibility
    - **Property 6: Simulation Reproducibility**
    - Generate random configs with specific seeds, run simulation twice, verify trace files are identical
    - Run minimum 100 iterations
    - **Validates: Requirements 4.8, 26.1, 26.2, 26.4**
  
  - [ ]* 11.5 Write property test for trace file format consistency
    - **Property 7: Trace File Format Consistency**
    - Run simulations with random configs, verify all trace files have exactly 5 space-delimited fields per line
    - Run minimum 100 iterations
    - **Validates: Requirements 17.1-17.7**
 
- [x] 12. Checkpoint - Verify simulation core refactoring
  - Ensure all tests pass, ask the user if questions arise.


- [x] 13. Metrics Module - TraceParser
  - [x] 13.1 Implement TraceParser class
    - Implement parseTraceFile(filepath) method that returns vector<TraceEntry>
    - Read all lines and validate format (exactly 5 space-delimited fields)
    - Extract fields with correct types: client_id (int), packet_size (int), packet_delay (double), success (bool), discard (bool)
    - Handle malformed lines: log warning with line number and skip to next line
    - Throw ParseError with descriptive message for empty files
    - Throw IOError with expected path for missing files
    - _Requirements: 5.1, 18.1, 18.2, 18.3, 18.4, 18.5, 18.6_
  
  - [ ]* 13.2 Write property test for trace file parsing robustness
    - **Property 8: Trace File Parsing Robustness**
    - Generate random valid trace files, verify parsing succeeds and extracts all fields correctly
    - Generate files with random malformed lines, verify parser skips them and logs warnings
    - Run minimum 100 iterations
    - **Validates: Requirements 18.1, 18.2, 18.3, 18.4**
  
  - [ ]* 13.3 Write unit tests for trace parsing edge cases
    - Test empty trace file throws ParseError with descriptive message
    - Test single packet trace parses correctly
    - Test file with all malformed lines
    - Test missing file throws IOError with expected path
    - Test file with mixed valid and invalid lines
    - _Requirements: 18.5, 18.6_

- [-] 14. Metrics Module - MetricsCalculator
  - [x] 14.1 Implement throughput calculation
    - Implement calculateThroughput(traceData, simulationDuration) method
    - Sum packet sizes only for packets with success=1
    - Divide total bytes by simulation duration: (sum_bytes * 8) / duration_seconds
    - Express result in Mbps (megabits per second)
    - Implement calculatePerNodeThroughput() that groups packets by client_id
    - Implement calculateAggregateThroughput() that sums across all nodes
    - _Requirements: 5.3, 19.1, 19.2, 19.3, 19.4, 19.5, 19.6_
   
  - [ ]* 14.2 Write property test for throughput calculation
    - **Property 9: Throughput Calculation Correctness**
    - Generate random trace data, calculate throughput, verify formula: (sum_successful_bytes * 8) / duration_seconds in Mbps
    - Run minimum 100 iterations
    - **Validates: Requirements 19.1, 19.2, 19.3, 19.5, 19.6**
  
  - [ ]* 14.3 Write property test for per-node metric grouping
    - **Property 10: Per-Node Metric Grouping**
    - Generate random trace data with multiple nodes, verify per-node metrics only include packets matching that client_id
    - Run minimum 100 iterations
    - **Validates: Requirements 19.4, 20.6, 21.5, 22.5**
  
  - [x] 14.4 Implement latency analysis
    - Implement calculateLatencyStats(traceData) method returning LatencyStats struct
    - Extract packet_delay values only for packets with success=1
    - Calculate mean: sum(delays) / count(delays)
    - Calculate standard deviation using correct formula
    - Calculate min and max from delay values
    - Calculate percentiles: 50th (median), 95th, 99th using appropriate algorithm
    - Implement calculatePerNodeLatency() that groups by client_id
    - Convert all results from microseconds to milliseconds
    - _Requirements: 5.4, 20.1, 20.2, 20.3, 20.4, 20.5, 20.6, 20.7_
  
  - [ ]* 14.5 Write property test for latency statistics calculation
    - **Property 11: Latency Statistics Calculation**
    - Generate random delay values, verify mean = sum/count, verify stddev calculation, verify min/max are actual extremes
    - Run minimum 100 iterations
    - **Validates: Requirements 20.1, 20.2, 20.3, 20.4, 20.5**
  
  - [x] 14.6 Implement jitter calculation
    - Implement calculateJitter(traceData) method returning JitterStats struct
    - Compute differences between consecutive packet delays: [|d2-d1|, |d3-d2|, ..., |dn-d(n-1)|]
    - Take absolute values of all differences
    - Calculate mean jitter: sum(jitter_values) / count(jitter_values)
    - Calculate standard deviation of jitter values
    - Implement calculatePerNodeJitter() that groups by client_id and orders by timestamp
    - Convert all results from microseconds to milliseconds
    - _Requirements: 5.5, 21.1, 21.2, 21.3, 21.4, 21.5, 21.6_
  
  - [ ]* 14.7 Write property test for jitter calculation from consecutive delays
    - **Property 12: Jitter Calculation from Consecutive Delays**
    - Generate random delay sequences, verify jitter values are absolute differences between consecutive delays
    - Run minimum 100 iterations
    - **Validates: Requirements 21.1, 21.2**
  
  - [ ]* 14.8 Write property test for jitter statistics calculation
    - **Property 13: Jitter Statistics Calculation**
    - Generate random jitter values, verify mean and standard deviation calculations
    - Run minimum 100 iterations
    - **Validates: Requirements 21.3, 21.4**
  
  - [x] 14.9 Implement PDR calculation
    - Implement calculatePDR(traceData) method returning double (percentage)
    - Count packets with success=1
    - Count total packets transmitted
    - Calculate ratio: (successful_count / total_count) * 100
    - Express result as percentage in range [0, 100]
    - Implement calculatePerNodePDR() that groups by client_id
    - Handle zero packets case: return 0.0 percent
    - _Requirements: 5.6, 22.1, 22.2, 22.3, 22.4, 22.5, 22.6_
  
  - [ ]* 14.10 Write property test for PDR calculation
    - **Property 14: PDR Calculation**
    - Generate random trace data, verify PDR = (count_success / count_total) * 100
    - Run minimum 100 iterations
    - **Validates: Requirements 22.1, 22.2, 22.3, 22.4**
  
  - [x] 14.11 Implement QoS and spectral efficiency
    - Implement calculateQoS(metricsResult) method with weighted combination
    - Normalize throughput, latency, and PDR to [0, 1] range
    - Apply configurable weights (default: 0.4 throughput, 0.3 latency, 0.3 PDR)
    - Implement calculateSpectralEfficiency(throughput, bandwidth) method
    - Calculate: throughput_bps / bandwidth_hz
    - Express result in bits/s/Hz
    - _Requirements: 5.7, 5.8, 23.1, 23.2, 23.3, 23.4, 23.5_
  
  - [ ]* 14.12 Write property test for spectral efficiency calculation
    - **Property 15: Spectral Efficiency Calculation**
    - Generate random throughput and bandwidth values, verify spectral_efficiency = throughput / bandwidth in bits/s/Hz
    - Run minimum 100 iterations
    - **Validates: Requirements 23.4**
  
  - [x] 14.13 Implement metrics validation
    - Implement validateMetrics(metricsResult) method
    - Check throughput >= 0 (throw if negative)
    - Check latency > 0 for non-empty data (throw if negative or zero)
    - Check PDR in range [0, 100] (throw if outside range)
    - Check jitter >= 0 (throw if negative)
    - Throw descriptive exceptions for validation failures
    - _Requirements: 5.9_
  
  - [ ]* 14.14 Write property test for metrics validation range checks
    - **Property 16: Metrics Validation Range Checks**
    - Generate random metrics, verify validation enforces: throughput >= 0, latency > 0, PDR in [0,100], jitter >= 0
    - Run minimum 100 iterations
    - **Validates: Requirements 5.9**

- [x] 15. Metrics Module - MetricsExporter
  - [x] 15.1 Implement metrics export functionality
    - Implement exportToJSON(metricsResult, filepath) method
    - Implement exportToCSV(metricsResult, filepath) method
    - Include metadata in exports: configuration hash, timestamp, software version
    - Support per-node data export (include NodeMetrics map)
    - Support aggregate data export (top-level metrics)
    - Validate exported JSON is parseable by standard JSON parsers
    - Validate exported CSV has proper headers and comma-delimited format
    - _Requirements: 5.10, 28.1, 28.2, 28.3, 28.4, 28.5_
  
  - [ ]* 15.2 Write property test for metrics export format validity
    - **Property 19: Metrics Export Format Validity**
    - Generate random MetricsResult objects, export to JSON, verify valid JSON parseable by standard parser
    - Generate random MetricsResult objects, export to CSV, verify valid CSV with headers
    - Run minimum 100 iterations
    - **Validates: Requirements 28.1, 28.2, 28.5**

- [x] 16. Checkpoint - Verify metrics module
  - Ensure all tests pass, ask the user if questions arise.


- [x] 17. Execution Module - SimulationExecutor
  - [x] 17.1 Implement SimulationExecutor class
    - Accept SimulationConfig as input parameter
    - Create and configure SimulationRunner with config
    - Execute simulation with comprehensive error handling (try-catch for all exception types)
    - Capture execution time using high-resolution timer
    - Return ExecutionResult with status (COMPLETED/FAILED), trace file path, error message, execution time, config hash
    - Handle SimulationError, IOError, and other exceptions gracefully
    - _Requirements: 4.1, 4.2, 4.3, 4.4, 4.5, 10.3, 10.4_
  
  - [x] 17.2 Implement progress monitoring
    - Implement ProgressMonitor class with callback support
    - Report current simulation time and progress percentage
    - Update progress at regular intervals (e.g., every 10% completion)
    - Support custom progress callbacks for integration with UI or logging
    - _Requirements: 4.6, 27.1, 27.2, 27.5_
  
  - [x] 17.3 Implement reproducibility support
    - Accept random seed parameter in SimulationConfig
    - Pass seed to ns-3 RNG initialization: RngSeedManager::SetSeed(seed)
    - Generate random seed if not provided: use std::random_device
    - Log generated or provided seed to logger
    - Include seed in ExecutionResult metadata
    - Log all software versions: ns-3 version, THz module version, system version
    - _Requirements: 4.8, 26.1, 26.2, 26.3, 26.4, 26.5_
  
  - [x] 17.4 Implement trace file naming convention
    - Generate trace file names: trace_{config_hash}_{timestamp}.txt
    - Store trace files in configurable output directory
    - Return full path in ExecutionResult
    - _Requirements: 4.7_

- [x] 18. Execution Module - ResultCache
  - [x] 18.1 Implement ResultCache class
    - Implement cache storage using std::map indexed by configuration hash (string key)
    - Implement checkCache(configHash) method returning optional<ExecutionResult>
    - Implement storeResult(configHash, result) method
    - Implement verifyCache(configHash) method to check validity (file exists, not corrupted)
    - Implement invalidateCache(configHash) method to remove entry
    - Implement clearCache() method to remove all entries
    - Store cache index in JSON file for persistence across runs
    - _Requirements: 7.1, 7.2, 7.3, 7.4, 7.5, 7.6_
  
  - [ ]* 18.2 Write property test for cache lookup consistency
    - **Property 17: Cache Lookup Consistency**
    - Generate random config hashes, store results, query cache multiple times, verify consistent results (same data or cache miss)
    - Run minimum 100 iterations
    - **Validates: Requirements 7.2, 7.3, 7.4**

- [x] 19. Execution Module - BatchExecutor
  - [x] 19.1 Implement BatchExecutor class
    - Accept vector<SimulationConfig> as input
    - Implement sequential execution mode: run simulations one at a time
    - Implement parallel execution mode: use thread pool with configurable thread count
    - Limit concurrent simulations to available CPU cores: std::thread::hardware_concurrency()
    - Track execution status for each configuration: map<configHash, ExecutionStatus>
    - Handle individual simulation failures gracefully: catch exceptions, log error, mark as FAILED, continue with remaining
    - Generate summary report: total runs, successful, failed, total time
    - _Requirements: 6.1, 6.2, 6.3, 6.4, 6.5, 6.6, 6.7, 6.8_
  
  - [x] 19.2 Implement progress monitoring for batch execution
    - Display queue position for each simulation: "Running 3/10"
    - Display estimated completion time based on average execution time
    - Report completion for each simulation with status and execution time
    - Display final summary with aggregate statistics
    - _Requirements: 27.3, 27.4_
  
  - [ ]* 19.3 Write property test for batch execution preserving individual results
    - **Property 18: Batch Execution Preserves Individual Results**
    - Generate random set of configs, execute in batch (sequential and parallel), verify each result identical to running alone
    - Run minimum 100 iterations
    - **Validates: Requirements 6.1, 6.2, 6.3**

- [x] 20. Checkpoint - Verify execution module
  - Ensure all tests pass, ask the user if questions arise.

- [x] 21. Command-Line Interface
  - [x] 21.1 Implement CLI argument parsing
    - Use CLI library (CLI11 or cxxopts) for argument parsing
    - Implement --help flag: display usage information and all available options
    - Implement --config <path> flag: load configuration from JSON/YAML file
    - Implement inline parameter flags: --nodes <N>, --packet-size <bytes>, --protocol <name>, --modulation <name>, --seed <N>, etc.
    - Implement --batch <dir> flag: load all config files from directory and execute in batch
    - Implement --analyze <trace_file> flag: parse trace file and calculate metrics without running simulation
    - Implement --parallel <N> flag: set number of parallel threads for batch execution
    - Implement --output <dir> flag: set output directory for trace files and metrics
    - Implement --verbose flag: enable verbose logging to console
    - _Requirements: 8.1, 8.2, 8.3, 8.4, 8.5, 8.6_
  
  - [x] 21.2 Implement CLI commands
    - Implement run command: execute single simulation with provided config or inline parameters
    - Implement batch command: execute multiple simulations from config directory
    - Implement analyze command: calculate and export metrics from existing trace file
    - Implement cache command with subcommands: list (show cached results), clear (remove all cache), invalidate <hash> (remove specific entry)
    - Integrate with SimulationExecutor, BatchExecutor, and MetricsCalculator
    - _Requirements: 8.2, 8.3, 8.4, 8.5_
  
  - [x] 21.3 Implement proper exit codes and error handling
    - Return exit code 0 on successful execution
    - Return exit code 1 for configuration errors (invalid parameters, missing files)
    - Return exit code 2 for simulation errors (ns-3 failures, runtime errors)
    - Return exit code 3 for I/O errors (cannot write output files)
    - Display clear error messages to stderr with error type and details
    - Log all errors to log file with full context
    - _Requirements: 8.7, 8.8, 10.3, 10.4, 10.5_
  
  - [ ]* 21.4 Write unit tests for CLI commands
    - Test --help flag displays usage information
    - Test configuration file loading with valid and invalid files
    - Test inline parameters override config file values
    - Test batch execution with directory of configs
    - Test analyze command with existing trace file
    - Test error handling for missing files, invalid parameters
    - Test exit codes for different error conditions
    - _Requirements: 8.1-8.8_

- [-] 22. Integration testing
  - [x] 22.1 Write end-to-end integration test
    - Test complete workflow: load config → execute simulation → parse trace → calculate metrics → export results
    - Verify all output files are generated correctly (trace file, metrics JSON, metrics CSV)
    - Compare results with original Thz_Demo.cc using identical configuration and seed
    - Verify trace files match line-by-line
    - Verify metrics match within acceptable tolerance (< 0.1% difference)
    - Test with multiple configurations: nanoscale, macroscale, high-density templates
    - _Requirements: All requirements (comprehensive validation)_
  
  - [x] 22.2 Write batch execution integration test
    - Test batch execution with 5-10 different configurations
    - Verify parallel execution produces same results as sequential
    - Verify all simulations complete successfully or fail gracefully
    - Verify summary report contains correct statistics
    - Test thread pool limits concurrent execution to CPU cores
    - _Requirements: 6.1-6.8, 27.3, 27.4_
  
  - [x] 22.3 Write cache integration test
    - Test cache hit scenario: run simulation, cache result, run again, verify cached result used
    - Test cache miss scenario: query non-existent config hash
    - Test cache invalidation: store result, invalidate, verify cache miss on next query
    - Test cache persistence: store results, restart application, verify cache still accessible
    - Test cache verification: corrupt cached file, verify cache detects and invalidates
    - _Requirements: 7.1-7.6_

- [x] 23. Documentation
  - [x] 23.1 Create Doxygen documentation
    - Add Doxygen comments to all public APIs (classes, methods, functions)
    - Document all parameters with @param tags
    - Document return values with @return tags
    - Document exceptions with @throws tags
    - Create Doxyfile configuration with project name, version, input directories
    - Generate HTML documentation: run doxygen command
    - Verify generated documentation is complete and readable
    - _Requirements: 15.1, 15.2_
  
  - [x] 23.2 Create user guide
    - Document build instructions for WSL Ubuntu environment (step-by-step)
    - Document all dependencies with installation commands
    - Document CLI usage with comprehensive examples for each command
    - Document configuration file format (JSON and YAML) with all parameters explained
    - Document configuration templates and when to use each
    - Document output file formats (trace files, metrics JSON/CSV)
    - Include troubleshooting section for common issues
    - _Requirements: 15.3, 15.4_
  
  - [x] 23.3 Create architecture documentation
    - Document module interactions with diagrams (use Mermaid or similar)
    - Document design decisions and rationale for each module
    - Document data flow: configuration → simulation → trace → metrics
    - Document class hierarchies and inheritance relationships
    - Document extension points for adding new protocols, metrics, or visualizations
    - Include sequence diagrams for key workflows
    - _Requirements: 15.5_
  
  - [x] 23.4 Create tutorial
    - Write step-by-step tutorial for running first simulation
    - Include example configurations with explanations
    - Document how to interpret results (metrics meaning and typical values)
    - Document how to run batch experiments for parameter sweeps
    - Document how to use cache for faster iterations
    - Document how to generate visualizations (if Python module implemented)
    - Include expected output examples
    - _Requirements: 15.6_

- [x] 24. Optional: Python bindings and visualization
  - [x] 24.1 Implement Python bindings with pybind11
    - Set up pybind11 in CMakeLists.txt with BUILD_PYTHON_BINDINGS option
    - Expose SimulationConfig class with all methods (fromJSON, fromYAML, validate, factory methods)
    - Expose SimulationExecutor class with execute method
    - Expose MetricsCalculator class with all calculation methods
    - Expose MetricsResult and related structs
    - Create Python module: import thz_sim
    - Write Python examples demonstrating usage
    - _Requirements: 13.1, 13.2, 13.3, 13.4, 13.6_
  
  - [x] 24.2 Implement Python visualization module
    - Create visualization.py module using matplotlib
    - Implement plot_latency_vs_nodes(metrics_file, output_file): line plot with error bars
    - Implement plot_throughput_vs_packet_size(metrics_file, output_file): line plot
    - Implement plot_pdr_comparison(metrics_files, labels, output_file): bar chart comparing protocols
    - Implement plot_jitter_vs_latency(metrics_file, output_file): scatter plot with correlation line
    - Apply publication-quality formatting: Times New Roman 12pt+, 300 DPI, grid lines, axis labels with units, legends
    - Support export to PNG, PDF, SVG formats
    - Write example scripts demonstrating each plot type
    - _Requirements: 13.5, 14.1, 14.2, 14.3, 14.4, 14.5, 14.6_

- [ ] 25. Final checkpoint - Complete system validation
  - Run full test suite in WSL Ubuntu terminal: unit tests, property tests, integration tests
  - Verify all 30 requirements are implemented and tested
  - Verify all 20 correctness properties have corresponding property-based tests
  - Run code coverage analysis and ensure minimum 70% coverage
  - Compare performance with original Thz_Demo.cc: run identical configurations, verify execution time is comparable (within 10%)
  - Verify refactored code produces identical results to original (trace files match exactly)
  - Run static analysis tools (cppcheck, clang-tidy) and address warnings
  - Verify all documentation is complete and accurate
  - Test on clean WSL Ubuntu installation to verify dependency instructions
  - Ask the user if questions arise or if any issues are found.

## Notes

- Tasks marked with `*` are optional test-related sub-tasks and can be skipped for faster MVP
- Each task references specific requirements for traceability
- Checkpoints ensure incremental validation
- Property tests validate universal correctness properties (minimum 100 iterations each)
- Unit tests validate specific examples and edge cases
- Integration tests validate end-to-end workflows
- The refactoring preserves all existing functionality from Thz_Demo.cc
- All existing THz module code in ThZ_module/thz/ remains unchanged
- **CRITICAL**: All CMake builds, compilations, test runs, and simulation executions must be performed in WSL Ubuntu terminal for proper ns-3 compatibility


- [x] 26. Implement AnimationManager class for NetAnim management
  - [x] 26.1 Create AnimationManager class with initialization
    - Create src/sim/animation_manager.h and animation_manager.cpp
    - Implement constructor accepting SimulationConfig
    - Implement initialize(outputPath) method to create AnimationInterface
    - Implement isEnabled() method returning animation status
    - Implement getOutputFilePath() method returning animation file path
    - Implement finalize() method to close animation output
    - _Requirements: 24.1, 24.8, 31.1_
  
  - [x] 26.2 Implement node configuration methods
    - Implement configureNodes(servers, clients) method
    - Implement setNodeDescription(nodeId, description) method
    - Implement setNodeColor(nodeId, r, g, b) method
    - Implement applyProtocolColors() private method to color-code nodes by protocol
    - Implement applyNodeLabels() private method to add descriptive labels
    - Color scheme: CSMA=blue, ADAPT-1=green, CSMA/CA=orange, ADAPT-3=purple
    - Node labels include: protocol, modulation, packet size
    - _Requirements: 24.2, 24.6, 31.1_
  
  - [x] 26.3 Implement packet metadata and update configuration
    - Implement enablePacketMetadata() method
    - Implement setUpdateInterval(interval) method
    - Configure packet metadata to show success/failure status
    - Color-code packets: green for success, red for failure
    - _Requirements: 24.3, 24.5_
  
  - [x] 26.4 Implement NetAnim validation utilities
    - Implement static isNetAnimInstalled() method checking for netanim command
    - Implement static getInstallInstructions() method returning installation command
    - Implement static launchViewer(animationFile) method to open NetAnim viewer
    - Launch viewer in background using system() call
    - Return true if launch successful, false otherwise
    - _Requirements: 31.8, 31.9_
  
  - [ ]* 26.5 Write unit tests for AnimationManager
    - Test initialization with valid configuration
    - Test node configuration and color assignment
    - Test output file path generation
    - Test NetAnim installation detection
    - Test viewer launch (mock system calls)
    - _Requirements: 24.1-24.8, 31.1_

- [x] 27. Enhance SimulationConfig for NetAnim support
  - [x] 27.1 Add NetAnim configuration fields
    - Add bool animationEnabled field (default: true)
    - Add std::string animationOutputPath field
    - Add double animationUpdateInterval field (default: 0.01 seconds)
    - Update constructor to initialize animation fields with defaults
    - _Requirements: 2.9, 24.10, 25.6, 31.1_
  
  - [x] 27.2 Update factory methods to enable animation
    - Update createNanoscale() to set animationEnabled=true, outputPath="animations/nanoscale.xml", updateInterval=0.01
    - Update createMacroscale() to set animationEnabled=true, outputPath="animations/macroscale.xml", updateInterval=0.05
    - Update createHighDensity() to set animationEnabled=true, outputPath="animations/high_density.xml", updateInterval=0.02
    - _Requirements: 25.1, 25.2, 25.3, 25.6, 25.7_
  
  - [x] 27.3 Update JSON/YAML serialization
    - Add animation_enabled field to JSON serialization in toJSON()
    - Add animation_output_path field to JSON serialization
    - Add animation_update_interval field to JSON serialization
    - Add corresponding fields to YAML serialization in toYAML()
    - Update fromJSON() to parse animation fields with defaults
    - Update fromYAML() to parse animation fields with defaults
    - _Requirements: 2.2, 2.3, 2.9_
  
  - [x] 27.4 Add accessor methods
    - Implement isAnimationEnabled() const method
    - Implement getAnimationOutputPath() const method
    - Implement getAnimationUpdateInterval() const method
    - _Requirements: 2.9, 24.10_
  
  - [ ]* 27.5 Write property test for animation defaults
    - **Property 25: Animation Enabled by Default**
    - Generate configurations via factory methods, verify animationEnabled=true
    - Run minimum 100 iterations
    - **Validates: Requirements 2.9, 25.6, 31.1**

- [x] 28. Integrate AnimationManager into SimulationRunner
  - [x] 28.1 Add AnimationManager to SimulationRunner
    - Add std::unique_ptr<AnimationManager> animationManager_ member
    - Add std::string animationFilePath_ member
    - Add bool hasAnimationOutput_ member
    - Initialize AnimationManager in constructor if animation enabled
    - _Requirements: 24.1, 31.1_
  
  - [x] 28.2 Configure animation during setup
    - In setup() method, check if animation is enabled
    - If enabled, call animationManager_->initialize(outputPath)
    - Call animationManager_->configureNodes(servers, clients) after node creation
    - Call animationManager_->enablePacketMetadata()
    - Call animationManager_->setUpdateInterval(config.getAnimationUpdateInterval())
    - Store animation file path in animationFilePath_
    - _Requirements: 24.1, 24.2, 24.3, 24.6_
  
  - [x] 28.3 Finalize animation and update result
    - In cleanup() method, call animationManager_->finalize() if enabled
    - Implement getAnimationFilePath() const method returning animationFilePath_
    - Implement hasAnimationOutput() const method returning hasAnimationOutput_
    - _Requirements: 24.8_
  
  - [x] 28.4 Add NetAnim validation methods
    - Implement static isNetAnimInstalled() method delegating to AnimationManager
    - Implement static getNetAnimInstallInstructions() method delegating to AnimationManager
    - _Requirements: 31.8, 31.9_
  
  - [ ]* 28.5 Write integration test for NetAnim generation
    - Test simulation with animation enabled generates valid XML file
    - Test simulation with animation disabled does not generate XML file
    - Test animation file contains node positions and identifiers
    - Test animation file contains packet transmission events
    - Verify XML is well-formed using XML parser
    - _Requirements: 24.1, 24.2, 24.3, 24.7_

- [ ] 29. Update ExecutionResult for NetAnim output
  - [ ] 29.1 Add animation fields to ExecutionResult
    - Add std::string animationFilePath field
    - Add bool hasAnimation field
    - Update constructor to accept animation parameters
    - _Requirements: 24.8, 31.5_
  
  - [ ] 29.2 Update SimulationExecutor to populate animation fields
    - After simulation completes, retrieve animation file path from SimulationRunner
    - Set result.animationFilePath = runner.getAnimationFilePath()
    - Set result.hasAnimation = runner.hasAnimationOutput()
    - _Requirements: 24.8, 31.5_

- [ ] 30. Enhance CLI output to prioritize NetAnim
  - [ ] 30.1 Implement displaySimulationResults function
    - Create displaySimulationResults(ExecutionResult) function in main.cpp
    - Display "Simulation Complete" header
    - Display NetAnim output FIRST with prominent formatting
    - Show "📊 VISUALIZATION OUTPUT:" section
    - Display animation file path with "NetAnim File: <path>"
    - Display "View with: netanim <path>" command
    - _Requirements: 8.9, 8.10, 27.5, 31.2_
  
  - [ ] 30.2 Implement automatic NetAnim viewer launching
    - Check if NetAnim is installed using AnimationManager::isNetAnimInstalled()
    - If installed, display "Attempting to launch NetAnim viewer..."
    - Call AnimationManager::launchViewer(animationFilePath)
    - If successful, display "✓ NetAnim viewer launched"
    - If not installed, display "⚠ NetAnim viewer not found"
    - Display installation instructions using AnimationManager::getInstallInstructions()
    - _Requirements: 31.2, 31.8, 31.9_
  
  - [ ] 30.3 Display other outputs after NetAnim
    - Display "📁 Data Files:" section after NetAnim output
    - Show trace file path
    - Show execution time
    - Show metrics file paths if generated
    - _Requirements: 8.9, 27.5_
  
  - [ ] 30.4 Implement --demo command
    - Add --demo flag to CLI argument parser
    - Implement executeDemoCommand() function
    - Create small, fast demo configuration: 5 nodes, 512 byte packets, 10 second duration
    - Set protocol=ADAPT_1, modulation=QPSK
    - Set animationEnabled=true, outputPath="demo_animation.xml"
    - Execute simulation and display results
    - Automatically attempt to launch NetAnim viewer
    - _Requirements: 31.3_
  
  - [ ] 30.5 Implement --no-animation flag
    - Add --no-animation flag to CLI argument parser
    - When flag is present, set config.animationEnabled = false
    - Override configuration file animation settings if flag is present
    - _Requirements: 8.11, 31.10_
  
  - [ ]* 30.6 Write unit tests for CLI output
    - Test displaySimulationResults with animation enabled
    - Test displaySimulationResults with animation disabled
    - Test --demo command execution
    - Test --no-animation flag overrides configuration
    - Test NetAnim installation detection and messaging
    - _Requirements: 8.9, 8.10, 8.11, 31.2, 31.3_

- [ ] 31. Enhance BatchExecutor for NetAnim summary
  - [ ] 31.1 Add summary animation generation
    - Implement generateSummaryAnimation(results) method in BatchExecutor
    - Create summary NetAnim file combining key results from all simulations
    - Name summary file: "batch_summary_{timestamp}.xml"
    - Include representative nodes from each configuration
    - _Requirements: 31.5_
  
  - [ ] 31.2 Display summary animation prominently
    - After batch execution completes, check if summary was generated
    - Display "📊 BATCH SUMMARY ANIMATION:" section
    - Show summary animation file path
    - Display "View with: netanim <path>" command
    - Attempt to launch viewer if NetAnim is installed
    - _Requirements: 31.5_
  
  - [ ] 31.3 Update batch execution output
    - Display individual animation file paths for each simulation in batch
    - Group animation files in output summary
    - Provide command to view all animations sequentially
    - _Requirements: 31.5_
  
  - [ ]* 31.4 Write integration test for batch NetAnim generation
    - Test batch execution with 3-5 configurations
    - Verify individual animation files are generated
    - Verify summary animation file is generated
    - Verify all animation files are valid XML
    - _Requirements: 31.5_

- [ ] 32. Update documentation for NetAnim showcase
  - [ ] 32.1 Update README with NetAnim prominence
    - Add "NetAnim Visualization" section at the top of README
    - Include example NetAnim screenshot or animated GIF
    - Explain NetAnim as primary output mechanism
    - Add "Quick Start with Visualization" section showing --demo command
    - Document NetAnim installation: sudo apt-get install netanim
    - _Requirements: 15.3, 31.7_
  
  - [ ] 32.2 Create NetAnim visualization guide
    - Create docs/netanim_guide.md document
    - Explain node color coding by protocol
    - Explain packet color coding by success/failure
    - Document node descriptions and labels
    - Explain timeline controls and replay features
    - Include interpretation guidelines for common patterns
    - Add troubleshooting section for NetAnim issues
    - _Requirements: 15.7, 31.7_
  
  - [ ] 32.3 Update user guide with NetAnim examples
    - Add NetAnim examples to all simulation scenarios in user guide
    - Show expected NetAnim output for each configuration template
    - Document --demo command usage
    - Document --no-animation flag usage
    - Include example commands with NetAnim output
    - _Requirements: 15.4, 15.7_
  
  - [ ] 32.4 Add pre-generated NetAnim examples
    - Generate example NetAnim files for nanoscale, macroscale, high-density templates
    - Store in examples/animations/ directory
    - Add README in examples/ explaining how to view examples
    - Include screenshots of key visualization features
    - _Requirements: 31.4_
  
  - [ ] 32.5 Update architecture documentation
    - Add AnimationManager to architecture diagrams
    - Document NetAnim integration flow
    - Explain animation file generation lifecycle
    - Document CLI output priority for NetAnim
    - _Requirements: 15.5_

- [ ] 33. Implement NetAnim validation and logging
  - [ ] 33.1 Add NetAnim validation
    - Implement validateAnimationFile(filepath) method in AnimationManager
    - Check if file exists and is readable
    - Verify file is well-formed XML using XML parser
    - Verify file contains required NetAnim elements (topology, nodes, packets)
    - Return validation result with descriptive error messages
    - _Requirements: 24.7_
  
  - [ ] 33.2 Update logging for NetAnim operations
    - Log NetAnim file generation at INFO level (not DEBUG)
    - Log animation file path when generation completes
    - Log NetAnim installation status at startup
    - Log viewer launch attempts and results
    - Log validation results for animation files
    - _Requirements: 31.6_
  
  - [ ] 33.3 Add NetAnim error handling
    - Catch exceptions during animation initialization
    - Log errors but allow simulation to continue if animation fails
    - Set hasAnimation=false if animation generation fails
    - Display warning to user if animation fails but simulation succeeds
    - _Requirements: 10.3, 10.4_
  
  - [ ]* 33.4 Write property test for NetAnim XML validity
    - **Property 22: NetAnim XML Validity**
    - Generate random configurations, run simulations, verify XML is well-formed
    - Run minimum 100 iterations
    - **Validates: Requirements 24.7**

- [ ] 34. Final integration and validation
  - [ ] 34.1 Test complete NetAnim workflow
    - Run simulation with default configuration (animation enabled)
    - Verify NetAnim file is generated
    - Verify NetAnim file path is displayed first in output
    - Verify viewer launch is attempted if NetAnim installed
    - Verify --no-animation flag disables animation
    - Verify --demo command works end-to-end
    - _Requirements: 31.1, 31.2, 31.3_
  
  - [ ] 34.2 Test batch execution with NetAnim
    - Run batch execution with multiple configurations
    - Verify individual animation files are generated
    - Verify summary animation is generated
    - Verify all animation file paths are displayed
    - _Requirements: 31.5_
  
  - [ ] 34.3 Validate NetAnim as primary showcase
    - Verify NetAnim output is always displayed first
    - Verify installation instructions are clear when NetAnim missing
    - Verify automatic viewer launching works when available
    - Verify documentation prominently features NetAnim
    - Verify all configuration templates enable animation by default
    - _Requirements: 31.1-31.10_
  
  - [ ] 34.4 Performance validation
    - Verify animation generation does not significantly impact simulation performance
    - Compare execution time with and without animation (should be < 5% difference)
    - Verify animation files are reasonable size (< 10 MB for typical simulations)
    - _Requirements: 24.1_

- [ ] 35. Checkpoint - NetAnim integration complete
  - Ensure all NetAnim-related tests pass
  - Verify NetAnim is displayed as primary output in all scenarios
  - Verify documentation is complete with NetAnim examples
  - Verify --demo command provides immediate visualization
  - Ask the user if questions arise or if any issues are found.

