# Implementation Plan: 6G THz Network Simulation - C++ Modular Architecture

## Overview

This implementation plan refactors the existing monolithic 6G THz simulation system (Thz_Demo.cc) into a modular, industrial-grade C++ architecture. The plan follows a phased approach, building infrastructure first, then refactoring the simulation core, and finally adding advanced features. Each task builds incrementally with validation through automated tests.

## Tasks

- [x] 1. Project setup and build system
  - Create directory structure (src/, include/, tests/, configs/, docs/)
  - Create CMakeLists.txt with ns-3 detection and linking
  - Set up Google Test integration
  - Create basic README with build instructions
  - Verify project compiles and links against ns-3
  - _Requirements: 11.1, 11.2, 11.3, 11.4, 11.5, 11.6, 11.7, 15.3_

- [ ] 2. Core data structures and enumerations
  - [x] 2.1 Implement enumerations and basic types
    - Create MACProtocol enum (CSMA, ADAPT_1, CSMA_CA, ADAPT_3)
    - Create ModulationScheme enum (BPSK, QPSK, PSK_8, QAM_16, QAM_64)
    - Create AntennaType enum (DIRECTIONAL, OMNIDIRECTIONAL)
    - Create ExecutionStatus enum (PENDING, RUNNING, COMPLETED, FAILED, CACHED)
    - _Requirements: 2.1_
  
  - [-] 2.2 Implement data model structures
    - Create TraceEntry struct with all fields
    - Create LatencyStats struct
    - Create JitterStats struct
    - Create NodeMetrics struct
    - Create MetricsResult struct
    - Create ExecutionResult struct
    - _Requirements: 5.1, 5.2_

- [ ] 3. Exception hierarchy and logging
  - [~] 3.1 Implement exception classes
    - Create THzException base class
    - Create ConfigurationError class
    - Create SimulationError class
    - Create IOError class
    - Create ParseError class
    - _Requirements: 10.1, 10.2, 10.3, 10.4, 10.5_
  
  - [~] 3.2 Implement Logger class
    - Implement multi-level logging (DEBUG, INFO, WARNING, ERROR)
    - Implement file output with timestamps and component names
    - Implement log rotation when size exceeds 10 MB
    - Implement console output for verbose mode
    - Make logger thread-safe
    - _Requirements: 9.1, 9.2, 9.3, 9.4, 9.5_

- [ ] 4. Configuration Module
  - [~] 4.1 Implement SimulationConfig class
    - Implement all parameter fields with getters
    - Implement JSON parsing using nlohmann/json
    - Implement YAML parsing using yaml-cpp
    - Implement JSON serialization
    - Implement YAML serialization
    - Implement computeHash() for deterministic hashing
    - _Requirements: 2.1, 2.2, 2.3, 2.8_
  
  - [ ]* 4.2 Write property test for configuration round-trip (JSON)
    - **Property 1: Configuration File Round Trip (JSON)**
    - **Validates: Requirements 2.2**
  
  - [ ]* 4.3 Write property test for configuration round-trip (YAML)
    - **Property 2: Configuration File Round Trip (YAML)**
    - **Validates: Requirements 2.3**
  
  - [ ]* 4.4 Write property test for configuration hash determinism
    - **Property 5: Configuration Hash Determinism**
    - **Validates: Requirements 2.8**
  
  - [~] 4.5 Implement ConfigValidator class
    - Implement validateNodeCount (1-100)
    - Implement validatePacketSize (64-1500)
    - Implement validateInterArrivalTime (0.001-10.0)
    - Implement validateProtocol (enum validation)
    - Implement validateModulation (enum validation)
    - Implement validate() method that calls all validators
    - _Requirements: 2.4, 2.5, 2.6, 16.1, 16.2, 16.3, 16.4, 16.5, 16.6_
  
  - [ ]* 4.6 Write property test for parameter range validation
    - **Property 3: Parameter Range Validation**
    - **Validates: Requirements 2.4, 16.1, 16.2, 16.3, 16.6**
  
  - [ ]* 4.7 Write property test for enum parameter validation
    - **Property 4: Enum Parameter Validation**
    - **Validates: Requirements 2.5, 16.4, 16.5**
  
  - [~] 4.8 Implement configuration templates
    - Implement createNanoscale() factory method
    - Implement createMacroscale() factory method
    - Implement createHighDensity() factory method
    - _Requirements: 2.7, 25.1, 25.2, 25.3, 25.4_
  
  - [ ]* 4.9 Write unit tests for configuration templates
    - Test each template produces valid configuration
    - **Validates: Requirements 25.1, 25.2, 25.3**

- [~] 5. Checkpoint - Verify configuration module
  - Ensure all tests pass, ask the user if questions arise.


- [ ] 6. Simulation Core - NetworkBuilder
  - [~] 6.1 Extract network setup logic from Thz_Demo.cc
    - Create NetworkBuilder class
    - Implement createNodes() method
    - Implement setupChannel() method with noise floor calculation
    - Implement installInternetStack() method
    - Implement assignAddresses() method
    - Implement populateARPCache() method
    - _Requirements: 3.1, 3.8_
  
  - [~] 6.2 Verify NetworkBuilder produces same network as original
    - Compare node count, addresses, and connectivity
    - _Requirements: 3.9_

- [ ] 7. Simulation Core - NodeConfigurator
  - [~] 7.1 Extract PHY/MAC configuration from Thz_Demo.cc
    - Create NodeConfigurator class
    - Implement calculateNoiseFloor() method
    - Implement calculateCarrierSenseThreshold() method
    - Implement calculateSINRThreshold() method
    - Implement configurePhyLayer() method
    - Implement configureMacLayer() method
    - Implement configureAntennas() method
    - _Requirements: 3.2, 3.8_
  
  - [~] 7.2 Verify NodeConfigurator produces same PHY/MAC settings
    - Compare power levels, thresholds, and data rates
    - _Requirements: 3.9_

- [ ] 8. Simulation Core - MobilityManager
  - [~] 8.1 Extract mobility setup from Thz_Demo.cc
    - Create MobilityManager class
    - Implement setupServerMobility() method (fixed position at origin)
    - Implement setupClientMobility() method (uniform disc distribution)
    - _Requirements: 3.3, 3.8_
  
  - [~] 8.2 Verify MobilityManager produces same node positions
    - Compare position distributions with same random seed
    - _Requirements: 3.9_

- [ ] 9. Simulation Core - ProtocolConfigurator
  - [~] 9.1 Extract protocol configuration from Thz_Demo.cc
    - Create ProtocolConfigurator class
    - Implement configureADAPT() method for ADAPT-1 and ADAPT-3
    - Implement configureCSMA() method for CSMA and CSMA/CA
    - Handle all protocol-specific parameters (BO slots, RTS retry, turning speed)
    - _Requirements: 3.4, 3.8_
  
  - [~] 9.2 Verify ProtocolConfigurator produces same protocol behavior
    - Compare MAC parameters and handshake configuration
    - _Requirements: 3.9_

- [ ] 10. Simulation Core - ApplicationManager
  - [~] 10.1 Extract application setup from Thz_Demo.cc
    - Create ApplicationManager class
    - Implement installServerApplications() method (UDP server)
    - Implement installClientApplications() method (UDP client with traffic generator)
    - Configure packet size and inter-arrival time from config
    - _Requirements: 3.5, 3.8_
  
  - [~] 10.2 Verify ApplicationManager produces same traffic patterns
    - Compare packet generation with same random seed
    - _Requirements: 3.9_

- [ ] 11. Simulation Core - SimulationRunner
  - [~] 11.1 Implement SimulationRunner orchestration
    - Create SimulationRunner class
    - Implement setup() method that initializes all components in order
    - Implement run() method that executes ns-3 simulation
    - Implement cleanup() method
    - Implement trace file generation with naming convention
    - _Requirements: 3.6, 3.7, 17.1, 17.7_
  
  - [~] 11.2 Implement NetAnim integration
    - Generate NetAnim XML file when animation enabled
    - Include node positions, identifiers, packet events, links
    - _Requirements: 24.1, 24.2, 24.3, 24.4, 24.5_
  
  - [~] 11.3 Verify SimulationRunner produces identical results to original Thz_Demo.cc
    - Run same configuration with both implementations
    - Compare trace files line-by-line
    - _Requirements: 3.9_
  
  - [ ]* 11.4 Write property test for simulation reproducibility
    - **Property 6: Simulation Reproducibility**
    - **Validates: Requirements 4.8, 26.1, 26.2, 26.4**
  
  - [ ]* 11.5 Write property test for trace file format consistency
    - **Property 7: Trace File Format Consistency**
    - **Validates: Requirements 17.1-17.7**

- [~] 12. Checkpoint - Verify simulation core refactoring
  - Ensure all tests pass, ask the user if questions arise.


- [ ] 13. Metrics Module - TraceParser
  - [~] 13.1 Implement TraceParser class
    - Implement parseTraceFile() method
    - Read all lines and validate format (5 space-delimited fields)
    - Extract fields with correct types (int, int, double, bool, bool)
    - Handle malformed lines with warnings and skip
    - Throw ParseError for empty or missing files
    - Return vector of TraceEntry structs
    - _Requirements: 18.1, 18.2, 18.3, 18.4, 18.5, 18.6_
  
  - [ ]* 13.2 Write property test for trace file parsing robustness
    - **Property 8: Trace File Parsing Robustness**
    - **Validates: Requirements 18.1, 18.2, 18.3, 18.4**
  
  - [ ]* 13.3 Write unit tests for trace parsing edge cases
    - Test empty trace file handling
    - Test single packet trace
    - Test malformed lines
    - Test missing file
    - _Requirements: 18.5, 18.6_

- [ ] 14. Metrics Module - MetricsCalculator
  - [~] 14.1 Implement throughput calculation
    - Implement calculateThroughput() method
    - Sum successful packet sizes (success=1)
    - Divide by simulation duration and convert to Mbps
    - Implement per-node throughput calculation
    - _Requirements: 19.1, 19.2, 19.3, 19.4, 19.5, 19.6_
  
  - [ ]* 14.2 Write property test for throughput calculation
    - **Property 9: Throughput Calculation Correctness**
    - **Validates: Requirements 19.1, 19.2, 19.3, 19.5, 19.6**
  
  - [ ]* 14.3 Write property test for per-node metric grouping
    - **Property 10: Per-Node Metric Grouping**
    - **Validates: Requirements 19.4, 20.6, 21.5, 22.5**
  
  - [~] 14.4 Implement latency analysis
    - Implement calculateLatencyStats() method
    - Extract packet_delay values for successful packets
    - Calculate mean, standard deviation, min, max
    - Calculate percentiles (50th, 95th, 99th)
    - Implement per-node latency calculation
    - Express results in milliseconds
    - _Requirements: 20.1, 20.2, 20.3, 20.4, 20.5, 20.6, 20.7_
  
  - [ ]* 14.5 Write property test for latency statistics calculation
    - **Property 11: Latency Statistics Calculation**
    - **Validates: Requirements 20.1, 20.2, 20.3, 20.4, 20.5**
  
  - [~] 14.6 Implement jitter calculation
    - Implement calculateJitter() method
    - Compute differences between consecutive packet delays
    - Take absolute values
    - Calculate mean and standard deviation
    - Implement per-node jitter calculation
    - Express results in milliseconds
    - _Requirements: 21.1, 21.2, 21.3, 21.4, 21.5, 21.6_
  
  - [ ]* 14.7 Write property test for jitter calculation from consecutive delays
    - **Property 12: Jitter Calculation from Consecutive Delays**
    - **Validates: Requirements 21.1, 21.2**
  
  - [ ]* 14.8 Write property test for jitter statistics calculation
    - **Property 13: Jitter Statistics Calculation**
    - **Validates: Requirements 21.3, 21.4**
  
  - [~] 14.9 Implement PDR calculation
    - Implement calculatePDR() method
    - Count packets with success=1
    - Count total packets
    - Calculate ratio and express as percentage
    - Implement per-node PDR calculation
    - Handle zero packets case
    - _Requirements: 22.1, 22.2, 22.3, 22.4, 22.5, 22.6_
  
  - [ ]* 14.10 Write property test for PDR calculation
    - **Property 14: PDR Calculation**
    - **Validates: Requirements 22.1, 22.2, 22.3, 22.4**
  
  - [~] 14.11 Implement QoS and spectral efficiency
    - Implement calculateQoS() method with weighted combination
    - Implement calculateSpectralEfficiency() method
    - _Requirements: 23.1, 23.2, 23.3, 23.4, 23.5_
  
  - [ ]* 14.12 Write property test for spectral efficiency calculation
    - **Property 15: Spectral Efficiency Calculation**
    - **Validates: Requirements 23.4**
  
  - [~] 14.13 Implement metrics validation
    - Implement validateMetrics() method
    - Check throughput >= 0
    - Check latency > 0
    - Check PDR in range [0, 100]
    - Check jitter >= 0
    - _Requirements: 5.9_
  
  - [ ]* 14.14 Write property test for metrics validation range checks
    - **Property 16: Metrics Validation Range Checks**
    - **Validates: Requirements 5.9**

- [ ] 15. Metrics Module - MetricsExporter
  - [~] 15.1 Implement metrics export functionality
    - Implement exportToJSON() method
    - Implement exportToCSV() method
    - Include metadata (configuration, timestamp, version)
    - Support per-node and aggregate data export
    - _Requirements: 5.10, 28.1, 28.2, 28.3, 28.4_
  
  - [ ]* 15.2 Write property test for metrics export format validity
    - **Property 19: Metrics Export Format Validity**
    - **Validates: Requirements 28.1, 28.2, 28.5**

- [~] 16. Checkpoint - Verify metrics module
  - Ensure all tests pass, ask the user if questions arise.


- [ ] 17. Execution Module - SimulationExecutor
  - [~] 17.1 Implement SimulationExecutor class
    - Accept SimulationConfig as input
    - Create and configure SimulationRunner
    - Execute simulation with error handling
    - Capture execution time
    - Return ExecutionResult with status and trace file path
    - _Requirements: 4.1, 4.2, 4.3, 4.4, 4.5_
  
  - [~] 17.2 Implement progress monitoring
    - Implement ProgressMonitor class with callbacks
    - Report simulation time and progress percentage
    - Update at regular intervals
    - _Requirements: 4.6, 27.1, 27.2_
  
  - [~] 17.3 Implement reproducibility support
    - Accept random seed parameter
    - Pass seed to ns-3 RNG initialization
    - Generate and log seed if not provided
    - Include seed in result metadata
    - Log software versions
    - _Requirements: 4.8, 26.1, 26.2, 26.3, 26.4, 26.5_

- [ ] 18. Execution Module - ResultCache
  - [~] 18.1 Implement ResultCache class
    - Implement cache storage indexed by configuration hash
    - Implement checkCache() method
    - Implement storeResult() method
    - Implement verifyCache() method
    - Implement invalidateCache() method
    - _Requirements: 7.1, 7.2, 7.3, 7.4, 7.5, 7.6_
  
  - [ ]* 18.2 Write property test for cache lookup consistency
    - **Property 17: Cache Lookup Consistency**
    - **Validates: Requirements 7.2, 7.3, 7.4**

- [ ] 19. Execution Module - BatchExecutor
  - [~] 19.1 Implement BatchExecutor class
    - Accept vector of SimulationConfig objects
    - Implement sequential execution mode
    - Implement parallel execution mode with thread pool
    - Limit concurrent simulations to CPU cores
    - Track execution status for each configuration
    - Handle individual simulation failures gracefully
    - Generate summary report
    - _Requirements: 6.1, 6.2, 6.3, 6.4, 6.5, 6.6, 6.7, 6.8_
  
  - [~] 19.2 Implement progress monitoring for batch execution
    - Display queue position and estimated completion time
    - Report completion for each simulation
    - _Requirements: 27.3, 27.4_
  
  - [ ]* 19.3 Write property test for batch execution preserving individual results
    - **Property 18: Batch Execution Preserves Individual Results**
    - **Validates: Requirements 6.1, 6.2, 6.3**

- [~] 20. Checkpoint - Verify execution module
  - Ensure all tests pass, ask the user if questions arise.

- [ ] 21. Command-Line Interface
  - [~] 21.1 Implement CLI argument parsing
    - Use a CLI library (e.g., CLI11 or cxxopts)
    - Implement --help flag
    - Implement --config flag for configuration file
    - Implement inline parameter flags (--nodes, --packet-size, --protocol, etc.)
    - Implement --batch flag for batch execution
    - Implement --analyze flag for metrics analysis
    - _Requirements: 8.1, 8.2, 8.3, 8.4, 8.5, 8.6_
  
  - [~] 21.2 Implement CLI commands
    - Implement run command for single simulation
    - Implement batch command for multiple simulations
    - Implement analyze command for metrics calculation
    - Implement cache command (list, clear)
    - _Requirements: 8.2, 8.3, 8.4, 8.5_
  
  - [~] 21.3 Implement proper exit codes
    - Return 0 on success
    - Return non-zero on failure with error message
    - _Requirements: 8.7, 8.8_
  
  - [ ]* 21.4 Write unit tests for CLI commands
    - Test --help flag
    - Test configuration file loading
    - Test inline parameters
    - Test error handling

- [ ] 22. Integration testing
  - [ ]* 22.1 Write end-to-end integration test
    - Test complete workflow: configure → execute → analyze
    - Verify all output files are generated correctly
    - Compare results with original Thz_Demo.cc
    - _Requirements: All requirements_
  
  - [ ]* 22.2 Write batch execution integration test
    - Test batch execution with multiple configurations
    - Verify parallel execution coordination
    - _Requirements: 6.1-6.8_
  
  - [ ]* 22.3 Write cache integration test
    - Test cache hit and miss scenarios
    - Verify cache invalidation
    - _Requirements: 7.1-7.6_

- [ ] 23. Documentation
  - [~] 23.1 Create Doxygen documentation
    - Add Doxygen comments to all public APIs
    - Create Doxyfile configuration
    - Generate HTML documentation
    - _Requirements: 15.1, 15.2_
  
  - [~] 23.2 Create user guide
    - Document build instructions
    - Document CLI usage with examples
    - Document configuration file format
    - _Requirements: 15.4_
  
  - [~] 23.3 Create architecture documentation
    - Document module interactions
    - Document design decisions
    - Include diagrams
    - _Requirements: 15.5_
  
  - [~] 23.4 Create tutorial
    - Write step-by-step tutorial for running first simulation
    - Include example configurations
    - Document how to interpret results
    - _Requirements: 15.6_

- [ ] 24. Optional: Python bindings and visualization
  - [ ] 24.1 Implement Python bindings with pybind11
    - Expose SimulationConfig class
    - Expose SimulationExecutor class
    - Expose MetricsCalculator class
    - _Requirements: 13.1, 13.2, 13.3, 13.4_
  
  - [ ] 24.2 Implement Python visualization module
    - Implement plot_latency_vs_nodes()
    - Implement plot_throughput_vs_packet_size()
    - Implement plot_pdr_comparison()
    - Implement plot_jitter_vs_latency()
    - Apply publication-quality formatting
    - Support PNG, PDF, SVG export
    - _Requirements: 13.5, 14.1, 14.2, 14.3, 14.4, 14.5, 14.6_

- [~] 25. Final checkpoint - Complete system validation
  - Run full test suite (unit tests, property tests, integration tests)
  - Verify all 30 requirements are implemented
  - Verify all 20 correctness properties are tested
  - Ensure minimum 70% code coverage
  - Compare performance with original Thz_Demo.cc
  - Ask the user if questions arise.

## Notes

- Tasks marked with `*` are optional test-related sub-tasks and can be skipped for faster MVP
- Each task references specific requirements for traceability
- Checkpoints ensure incremental validation
- Property tests validate universal correctness properties (minimum 100 iterations each)
- Unit tests validate specific examples and edge cases
- Integration tests validate end-to-end workflows
- The refactoring preserves all existing functionality from Thz_Demo.cc
- All existing THz module code in ThZ_module/thz/ remains unchanged
