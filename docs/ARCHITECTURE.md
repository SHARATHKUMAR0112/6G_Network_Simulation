# 6G THz Network Simulation - Architecture Documentation

## Table of Contents

1. [Overview](#overview)
2. [Design Principles](#design-principles)
3. [System Architecture](#system-architecture)
4. [Module Interactions](#module-interactions)
5. [Data Flow](#data-flow)
6. [Class Hierarchies](#class-hierarchies)
7. [Design Decisions](#design-decisions)
8. [Extension Points](#extension-points)
9. [Sequence Diagrams](#sequence-diagrams)

## Overview

The 6G THz Network Simulation System is a modular, industrial-grade C++ simulation platform refactored from a monolithic codebase (Thz_Demo.cc) into clean, maintainable components. The architecture follows SOLID principles and emphasizes separation of concerns, testability, and extensibility.

### Design Goals

1. **Modularity**: Separate concerns into independent, testable modules
2. **Maintainability**: Clean code structure with clear interfaces and documentation
3. **Performance**: Keep C++ as the core execution engine for maximum performance
4. **Extensibility**: Easy to add new protocols, metrics, or visualization types
5. **Compatibility**: Maintain full compatibility with existing ns-3 THz module
6. **Testability**: Support comprehensive unit and integration testing

### Key Components

- **Configuration Module**: Parameter management and validation
- **Simulation Core**: Network setup and simulation execution
- **Execution Module**: Orchestration, caching, and batch processing
- **Metrics Module**: Trace parsing and performance analysis
- **Animation Module**: NetAnim visualization generation (primary output)
- **Utility Module**: Logging, error handling, and common utilities

## Design Principles

### SOLID Principles

#### Single Responsibility Principle (SRP)
Each class has a single, well-defined responsibility:
- `NetworkBuilder`: Network topology setup only
- `NodeConfigurator`: PHY/MAC/antenna configuration only
- `MobilityManager`: Node positioning only
- `ProtocolConfigurator`: Protocol-specific configuration only
- `ApplicationManager`: Application installation only

#### Open/Closed Principle (OCP)
Classes are open for extension but closed for modification:
- New protocols can be added by extending `ProtocolConfigurator`
- New metrics can be added by extending `MetricsCalculator`
- New configuration templates can be added without modifying core logic

#### Liskov Substitution Principle (LSP)
Derived classes can substitute base classes:
- All exception classes derive from `THzException` and can be caught uniformly
- All configuration sources (JSON, YAML, templates) produce `SimulationConfig` objects

#### Interface Segregation Principle (ISP)
Clients depend only on interfaces they use:
- Modules expose only necessary public methods
- Internal implementation details are private
- Clear separation between public API and implementation

#### Dependency Inversion Principle (DIP)
High-level modules don't depend on low-level modules:
- `SimulationRunner` depends on abstractions (config), not concrete implementations
- Dependency injection used throughout (config passed to constructors)
- Modules communicate through well-defined interfaces

### Additional Principles

- **DRY (Don't Repeat Yourself)**: Common functionality extracted into utility classes
- **KISS (Keep It Simple, Stupid)**: Simple, straightforward implementations
- **YAGNI (You Aren't Gonna Need It)**: Only implement required features
- **Const Correctness**: All read-only methods marked as const
- **RAII (Resource Acquisition Is Initialization)**: Automatic resource management

## System Architecture

### High-Level Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                     CLI Application                          │
│                   (main executable)                          │
└────────────────────┬────────────────────────────────────────┘
                     │
        ┌────────────┼────────────┬────────────┐
        │            │            │            │
        ▼            ▼            ▼            ▼
┌──────────────┐ ┌──────────────┐ ┌──────────────┐ ┌──────────────┐
│Configuration │ │  Execution   │ │   Metrics    │ │  Animation   │
│   Module     │ │   Module     │ │   Module     │ │   Module     │
└──────────────┘ └──────┬───────┘ └──────────────┘ └──────┬───────┘
                        │                                   │
                        └───────────┬───────────────────────┘
                                    ▼
                            ┌──────────────┐
                            │ Simulation   │
                            │    Core      │
                            │  (ns-3 +     │
                            │ THz Module)  │
                            └──────────────┘
```

**NetAnim as Primary Output**: The Animation Module generates NetAnim XML files by default for all simulations, providing immediate visual representation of network behavior. This is the primary showcase mechanism for simulation results.

### Module Dependencies

```mermaid
graph TD
    CLI[CLI Application] --> Config[Configuration Module]
    CLI --> Exec[Execution Module]
    CLI --> Metrics[Metrics Module]
    
    Exec --> Config
    Exec --> Sim[Simulation Core]
    
    Sim --> Config
    Sim --> NS3[ns-3 + THz Module]
    
    Metrics --> Config
    
    Config --> Types[Types Module]
    Config --> Util[Utility Module]
    
    Exec --> Util
    Sim --> Util
    Metrics --> Util
```

### Directory Structure

```
6g-thz-simulation/
├── src/                    # Source code
│   ├── config/            # Configuration module
│   │   ├── simulation_config.cpp
│   │   └── config_validator.cpp
│   ├── sim/               # Simulation core
│   │   ├── simulation_runner.cpp
│   │   ├── network_builder.cpp
│   │   ├── node_configurator.cpp
│   │   ├── mobility_manager.cpp
│   │   ├── protocol_configurator.cpp
│   │   ├── application_manager.cpp
│   │   └── animation_manager.cpp  # NetAnim visualization (primary output)
│   ├── exec/              # Execution module
│   │   ├── simulation_executor.cpp
│   │   ├── batch_executor.cpp
│   │   └── result_cache.cpp
│   ├── metrics/           # Metrics module
│   │   ├── trace_parser.cpp
│   │   ├── metrics_calculator.cpp
│   │   └── metrics_exporter.cpp
│   ├── util/              # Utilities
│   │   ├── logger.cpp
│   │   └── exceptions.cpp
│   ├── types.cpp          # Type definitions
│   └── main.cpp           # CLI application
├── include/thz/           # Public headers
│   ├── config.h
│   ├── sim.h
│   ├── exec.h
│   ├── metrics.h
│   ├── types.h
│   ├── logger.h
│   └── exceptions.h
├── tests/                 # Test suite
├── configs/               # Configuration files
├── docs/                  # Documentation
└── ThZ_module/            # THz ns-3 module
```

## Module Interactions

### Configuration Module

**Purpose**: Manage simulation parameters, validate configurations, and provide configuration templates.

**Key Classes**:
- `SimulationConfig`: Encapsulates all simulation parameters
- `ConfigValidator`: Validates parameter ranges and enum values

**Interactions**:
- **Used by**: Execution Module, Simulation Core, Metrics Module
- **Uses**: Types Module, Utility Module
- **Data flow**: Configuration → Validation → Simulation/Metrics

**Responsibilities**:
- Load configurations from JSON/YAML files
- Validate parameter ranges and enum values
- Provide factory methods for common scenario templates
- Compute deterministic hashes for configuration identity
- Serialize configurations to JSON/YAML

### Simulation Core Module

**Purpose**: Execute ns-3 simulations with THz module integration.

**Key Classes**:
- `SimulationRunner`: Orchestrates all simulation components
- `NetworkBuilder`: Creates nodes, channel, and network stack
- `NodeConfigurator`: Configures PHY, MAC, and antenna layers
- `MobilityManager`: Sets up node positions and mobility models
- `ProtocolConfigurator`: Configures protocol-specific parameters
- `ApplicationManager`: Installs UDP applications
- `AnimationManager`: Manages NetAnim visualization output (primary output mechanism)

**Interactions**:
- **Used by**: Execution Module
- **Uses**: Configuration Module, ns-3, THz Module, Animation Module, Utility Module
- **Data flow**: Configuration → Setup → Execution → Trace File + NetAnim XML

**Responsibilities**:
- Set up network topology (nodes, channel, addresses)
- Configure PHY/MAC/antenna layers
- Set up node mobility (server fixed, clients distributed)
- Configure protocol-specific parameters (ADAPT, CSMA)
- Install UDP applications (server, client with traffic generator)
- Execute simulation and generate trace files
- Generate NetAnim XML files (enabled by default, primary output)

### Execution Module

**Purpose**: Orchestrate simulation execution, manage caching, and handle batch processing.

**Key Classes**:
- `SimulationExecutor`: Executes single simulations with error handling
- `BatchExecutor`: Manages multiple simulation runs (sequential/parallel)
- `ResultCache`: Caches simulation results indexed by configuration hash
- `ProgressMonitor`: Tracks and reports simulation progress

**Interactions**:
- **Used by**: CLI Application
- **Uses**: Configuration Module, Simulation Core, Utility Module
- **Data flow**: Configuration → Cache Check → Execution → Result Storage

**Responsibilities**:
- Execute single simulations with comprehensive error handling
- Manage random seed initialization for reproducibility
- Track execution time and status
- Check cache before running simulations
- Store results in cache after execution
- Execute batch simulations (sequential or parallel)
- Monitor and report progress
- Generate execution summaries

### Metrics Module

**Purpose**: Parse trace files and calculate network performance metrics.

**Key Classes**:
- `TraceParser`: Reads and parses trace files
- `MetricsCalculator`: Computes performance metrics
- `MetricsExporter`: Exports metrics to JSON/CSV

**Interactions**:
- **Used by**: CLI Application, Execution Module
- **Uses**: Types Module, Utility Module
- **Data flow**: Trace File → Parsing → Calculation → Export

**Responsibilities**:
- Parse trace files into structured data
- Calculate throughput (aggregate and per-node)
- Calculate latency statistics (mean, stddev, min, max, percentiles)
- Calculate jitter (delay variation)
- Calculate PDR (Packet Delivery Ratio)
- Calculate QoS composite score
- Calculate spectral efficiency
- Validate calculated metrics
- Export metrics to JSON and CSV formats

### Animation Module

**Purpose**: Generate NetAnim visualization output as the primary showcase mechanism for simulation results.

**Key Classes**:
- `AnimationManager`: Manages NetAnim XML generation and configuration

**Interactions**:
- **Used by**: Simulation Core
- **Uses**: Configuration Module, ns-3 AnimationInterface, Utility Module
- **Data flow**: Simulation Events → NetAnim XML → Visualization

**Responsibilities**:
- Initialize NetAnim AnimationInterface with output path
- Configure node descriptions with protocol and modulation information
- Apply color coding to nodes based on MAC protocol (CSMA=blue, ADAPT-1=green, CSMA/CA=orange, ADAPT-3=purple)
- Apply color coding to packets based on success/failure (green=success, red=failure)
- Set node labels and positions for visualization
- Enable packet metadata for detailed analysis
- Configure animation update intervals
- Validate NetAnim installation and provide guidance
- Attempt automatic viewer launching when available
- Generate NetAnim XML files by default (unless disabled with --no-animation)

**NetAnim as Primary Output**:
- All simulations generate NetAnim output by default
- NetAnim file path displayed prominently as first output
- System attempts to launch NetAnim viewer automatically
- Provides immediate visual understanding of network behavior
- Complements quantitative metrics with qualitative insights

### Utility Module

**Purpose**: Provide cross-cutting concerns like logging and error handling.

**Key Classes**:
- `Logger`: Thread-safe logging with file rotation
- Exception hierarchy: `THzException`, `ConfigurationError`, `SimulationError`, `IOError`, `ParseError`

**Interactions**:
- **Used by**: All modules
- **Uses**: None (base utility module)
- **Data flow**: Log messages → File/Console, Errors → Exception propagation

**Responsibilities**:
- Log messages with timestamps and component names
- Rotate log files when size exceeds limit
- Support console output for verbose mode
- Thread-safe logging for parallel execution
- Define custom exception classes for different error types
- Provide descriptive error messages with context

## Data Flow

### Complete Simulation Workflow

```mermaid
graph LR
    A[Configuration File] --> B[SimulationConfig]
    B --> C[Validation]
    C --> D{Cache Check}
    D -->|Hit| E[Cached Result]
    D -->|Miss| F[SimulationRunner]
    F --> G[NetworkBuilder]
    G --> H[NodeConfigurator]
    H --> I[MobilityManager]
    I --> J[ProtocolConfigurator]
    J --> K[ApplicationManager]
    K --> L[AnimationManager]
    L --> M[ns-3 Simulation]
    M --> N[Trace File]
    M --> O[NetAnim XML]
    N --> P[TraceParser]
    P --> Q[MetricsCalculator]
    Q --> R[MetricsExporter]
    R --> S[Metrics JSON/CSV]
    N --> T[Cache Storage]
    O --> U[NetAnim Viewer]
```

**Primary Output Flow**: NetAnim XML is generated alongside trace files and displayed prominently to users as the primary visualization output.

### Configuration Flow

```
JSON/YAML File
    ↓
SimulationConfig::fromJSON/fromYAML
    ↓
SimulationConfig object
    ↓
ConfigValidator::validate
    ↓
Validated configuration
    ↓
Used by Simulation Core / Execution Module
```

### Simulation Execution Flow

```
SimulationConfig
    ↓
SimulationRunner::setup()
    ├→ NetworkBuilder::createNodes()
    ├→ NetworkBuilder::setupChannel()
    ├→ NetworkBuilder::installInternetStack()
    ├→ NetworkBuilder::assignAddresses()
    ├→ NetworkBuilder::populateARPCache()
    ├→ NodeConfigurator::configurePhyLayer()
    ├→ NodeConfigurator::configureMacLayer()
    ├→ NodeConfigurator::configureAntennas()
    ├→ MobilityManager::setupServerMobility()
    ├→ MobilityManager::setupClientMobility()
    ├→ ProtocolConfigurator::configureADAPT/CSMA()
    ├→ ApplicationManager::installServerApplications()
    ├→ ApplicationManager::installClientApplications()
    └→ AnimationManager::initialize() [PRIMARY OUTPUT]
        ├→ Configure node colors by protocol
        ├→ Configure packet colors by success/failure
        ├→ Set node descriptions and labels
        └→ Enable packet metadata
    ↓
SimulationRunner::run()
    ├→ ns3::Simulator::Run()
    ├→ Generate trace file
    └→ Generate NetAnim XML (primary output)
    ↓
SimulationRunner::cleanup()
    └→ ns3::Simulator::Destroy()
    ↓
Display NetAnim file path prominently
Attempt to launch NetAnim viewer
```

**NetAnim Integration**: AnimationManager is initialized during setup and automatically generates visualization output during simulation execution. The NetAnim file path is displayed as the first output to users.

### Metrics Calculation Flow

```
Trace File
    ↓
TraceParser::parseTraceFile()
    ↓
Vector<TraceEntry>
    ↓
MetricsCalculator
    ├→ calculateThroughput()
    ├→ calculateLatencyStats()
    ├→ calculateJitter()
    ├→ calculatePDR()
    ├→ calculateQoS()
    └→ calculateSpectralEfficiency()
    ↓
MetricsResult
    ↓
MetricsExporter
    ├→ exportToJSON()
    └→ exportToCSV()
    ↓
Metrics Files (JSON/CSV)
```

### Batch Execution Flow

```
Vector<SimulationConfig>
    ↓
BatchExecutor::executeSequential/Parallel()
    ↓
For each config:
    ├→ Check cache
    ├→ Execute if not cached
    ├→ Store result
    └→ Report progress
    ↓
Map<ConfigHash, ExecutionResult>
    ↓
BatchExecutionSummary
```

## Class Hierarchies

### Exception Hierarchy

```
std::runtime_error
    ↓
THzException (base exception)
    ├→ ConfigurationError (parameter validation failures)
    ├→ SimulationError (ns-3 execution failures)
    ├→ IOError (file I/O failures)
    └→ ParseError (trace file parsing failures)
```

### Type Hierarchy

```
Enumerations:
├→ MACProtocol (CSMA, ADAPT_1, CSMA_CA, ADAPT_3)
├→ ModulationScheme (BPSK, QPSK, PSK_8, QAM_16, QAM_64)
├→ AntennaType (DIRECTIONAL, OMNIDIRECTIONAL)
└→ ExecutionStatus (PENDING, RUNNING, COMPLETED, FAILED, CACHED)

Data Structures:
├→ TraceEntry (packet transmission record)
├→ LatencyStats (latency statistics)
├→ JitterStats (jitter statistics)
├→ NodeMetrics (per-node performance metrics)
├→ MetricsResult (aggregate performance metrics)
└→ ExecutionResult (simulation execution result)
```

### Module Organization

```
thz namespace
├→ config namespace
│   ├→ SimulationConfig
│   └→ ConfigValidator
├→ sim namespace
│   ├→ SimulationRunner
│   ├→ NetworkBuilder
│   ├→ NodeConfigurator
│   ├→ MobilityManager
│   ├→ ProtocolConfigurator
│   ├→ ApplicationManager
│   └→ AnimationManager (NetAnim visualization - primary output)
├→ exec namespace
│   ├→ SimulationExecutor
│   ├→ BatchExecutor
│   ├→ ResultCache
│   └→ ProgressMonitor
├→ metrics namespace
│   ├→ TraceParser
│   ├→ MetricsCalculator
│   └→ MetricsExporter
└→ util namespace
    ├→ Logger
    └→ Exception classes
```

## Design Decisions

### 1. Modular Refactoring from Monolithic Code

**Decision**: Extract monolithic Thz_Demo.cc into separate classes

**Rationale**:
- Improves maintainability and testability
- Enables independent development and testing of components
- Reduces coupling and increases cohesion
- Facilitates code reuse and extension

**Trade-offs**:
- More files and classes to manage
- Slightly more complex build system
- Requires careful interface design

**Benefits**:
- Each component has single responsibility
- Easy to test individual components
- Easy to extend with new features
- Better code organization and readability

### 2. Configuration-Driven Design

**Decision**: Use configuration objects instead of global variables

**Rationale**:
- Enables multiple configurations in same process
- Facilitates batch execution and parameter sweeps
- Improves testability (inject test configurations)
- Supports configuration validation and serialization

**Trade-offs**:
- Configuration object must be passed to all components
- Slightly more verbose code

**Benefits**:
- No global state
- Thread-safe (each execution has own config)
- Easy to validate and serialize
- Supports configuration templates

### 3. Exception-Based Error Handling

**Decision**: Use exceptions for error propagation

**Rationale**:
- Separates error handling from normal flow
- Enables detailed error messages with context
- Allows errors to propagate up the call stack
- Supports RAII and automatic cleanup

**Trade-offs**:
- Requires careful exception safety
- May have performance overhead (negligible for simulations)

**Benefits**:
- Clean error handling code
- Descriptive error messages
- Automatic resource cleanup
- Easy to catch and handle at appropriate level

### 4. Result Caching System

**Decision**: Cache simulation results indexed by configuration hash

**Rationale**:
- Simulations are expensive (minutes to hours)
- Same configuration produces same results (with same seed)
- Enables fast iteration during development
- Supports incremental parameter sweeps

**Trade-offs**:
- Requires disk space for cached results
- Cache management overhead
- Must handle cache invalidation

**Benefits**:
- Avoid re-running expensive simulations
- Fast iteration during development
- Supports resumable batch execution
- Transparent to user (automatic cache check)

### 5. Batch Execution with Parallelization

**Decision**: Support both sequential and parallel batch execution

**Rationale**:
- Parameter sweeps require many simulations
- Modern CPUs have multiple cores
- Simulations are independent (no shared state)
- Significant speedup for large batches

**Trade-offs**:
- More complex implementation (thread pool)
- Requires thread-safe logging
- May consume significant resources

**Benefits**:
- Dramatic speedup for batch execution
- Efficient use of multi-core CPUs
- Configurable parallelism (user can limit threads)
- Graceful error handling (failures don't stop batch)

### 6. Trace File Format

**Decision**: Use space-delimited text format for trace files

**Rationale**:
- Simple and human-readable
- Easy to parse with standard tools
- Compatible with existing analysis scripts
- Small file size

**Trade-offs**:
- Not as structured as JSON/XML
- Requires careful parsing

**Benefits**:
- Simple format (5 fields per line)
- Easy to inspect manually
- Fast to parse
- Compatible with awk, grep, etc.

### 7. Metrics Export Formats

**Decision**: Support both JSON and CSV export

**Rationale**:
- JSON for structured data and programmatic access
- CSV for spreadsheet analysis and plotting
- Both are widely supported

**Trade-offs**:
- Must maintain two export formats
- Slightly more code

**Benefits**:
- JSON for integration with other tools
- CSV for Excel, R, Python pandas
- User can choose preferred format
- Both formats are human-readable

### 8. Dependency Injection

**Decision**: Pass configuration to constructors (dependency injection)

**Rationale**:
- Reduces coupling between modules
- Improves testability (inject mock configurations)
- Makes dependencies explicit
- Supports multiple configurations

**Trade-offs**:
- More verbose constructors
- Configuration must be passed through call chain

**Benefits**:
- No hidden dependencies
- Easy to test with different configurations
- Thread-safe (no shared state)
- Clear ownership and lifetime

### 9. NetAnim as Primary Output

**Decision**: Generate NetAnim visualization by default and display prominently

**Rationale**:
- Provides immediate visual understanding of network behavior
- Intuitive representation of packet flow and collisions
- Protocol-specific color coding for quick identification
- Complements quantitative metrics with qualitative insights
- Makes simulation results more accessible to stakeholders

**Trade-offs**:
- Slightly larger output files (NetAnim XML)
- Requires NetAnim viewer installation for viewing
- May slow down very large simulations

**Benefits**:
- Immediate visual feedback on simulation behavior
- Easy to identify network issues (congestion, collisions)
- Protocol comparison through color coding
- Timeline controls for detailed analysis
- Enhances presentation and demonstration capabilities
- Reduces need for complex metric interpretation

**Implementation**:
- AnimationManager integrated into SimulationRunner
- NetAnim enabled by default in all configurations
- CLI displays NetAnim file path as first output
- System attempts to launch viewer automatically
- `--no-animation` flag available for batch processing
- Node colors: CSMA=blue, ADAPT-1=green, CSMA/CA=orange, ADAPT-3=purple
- Packet colors: success=green, failure=red

## Extension Points

### Adding New Protocols

To add a new MAC protocol:

1. **Add enum value** in `types.h`:
   ```cpp
   enum class MACProtocol {
       CSMA,
       ADAPT_1,
       CSMA_CA,
       ADAPT_3,
       NEW_PROTOCOL  // Add here
   };
   ```

2. **Add string conversion** in `types.cpp`:
   ```cpp
   std::string toString(MACProtocol protocol) {
       // Add case for NEW_PROTOCOL
   }
   ```

3. **Add configuration method** in `ProtocolConfigurator`:
   ```cpp
   void configureNewProtocol(ns3::NetDeviceContainer& serverDevices,
                             ns3::NetDeviceContainer& clientDevices);
   ```

4. **Update SimulationRunner** to call new configuration method

5. **Add validation** in `ConfigValidator`

6. **Add tests** for new protocol

### Adding New Metrics

To add a new performance metric:

1. **Add field** to `MetricsResult` in `types.h`:
   ```cpp
   struct MetricsResult {
       // Existing fields...
       double newMetric;  // Add here
   };
   ```

2. **Add calculation method** in `MetricsCalculator`:
   ```cpp
   double calculateNewMetric(const std::vector<TraceEntry>& traceData);
   ```

3. **Update MetricsExporter** to include new metric in JSON/CSV

4. **Add tests** for new metric calculation

5. **Update documentation** with metric description

### Adding New Configuration Templates

To add a new configuration template:

1. **Add factory method** in `SimulationConfig`:
   ```cpp
   static SimulationConfig createNewTemplate();
   ```

2. **Implement template** in `simulation_config.cpp`:
   ```cpp
   SimulationConfig SimulationConfig::createNewTemplate() {
       SimulationConfig config;
       // Set parameters for new template
       return config;
   }
   ```

3. **Document template** use case and parameters

4. **Add test** for template validation

### Adding New Modulation Schemes

To add a new modulation scheme:

1. **Add enum value** in `types.h`:
   ```cpp
   enum class ModulationScheme {
       // Existing values...
       NEW_MODULATION  // Add here
   };
   ```

2. **Add string conversion** in `types.cpp`

3. **Add data rate** in `NodeConfigurator::getDataRate()`

4. **Add bit energy** in `NodeConfigurator::getBitEnergy()`

5. **Add carrier sense threshold** calculation

6. **Add validation** in `ConfigValidator`

7. **Add tests** for new modulation scheme

### Customizing NetAnim Visualization

To customize NetAnim visualization appearance:

1. **Modify node colors** in `AnimationManager`:
   ```cpp
   void AnimationManager::setCustomNodeColor(uint32_t nodeId, 
                                              uint8_t r, uint8_t g, uint8_t b) {
       animationInterface_->UpdateNodeColor(nodeId, r, g, b);
   }
   ```

2. **Add custom node descriptions**:
   ```cpp
   void AnimationManager::setCustomNodeDescription(uint32_t nodeId,
                                                    const std::string& description) {
       animationInterface_->UpdateNodeDescription(nodeId, description);
   }
   ```

3. **Configure animation update interval**:
   ```cpp
   // In SimulationConfig
   config.animationUpdateInterval = 0.05;  // 50ms updates
   ```

4. **Add custom packet metadata**:
   ```cpp
   void AnimationManager::enableCustomPacketMetadata() {
       animationInterface_->EnablePacketMetadata(true);
   }
   ```

5. **Customize output path**:
   ```cpp
   // In configuration or CLI
   config.animationOutputPath = "custom_path/my_animation.xml";
   ```

### Adding New Output Formats

To add a new metrics export format:

1. **Add export method** in `MetricsExporter`:
   ```cpp
   void exportToNewFormat(const MetricsResult& result, 
                          const std::string& filepath);
   ```

2. **Implement format serialization**

3. **Add CLI option** for new format

4. **Add tests** for format export

5. **Update documentation**

## Sequence Diagrams

### Single Simulation Execution

```mermaid
sequenceDiagram
    participant CLI
    participant Executor as SimulationExecutor
    participant Cache as ResultCache
    participant Runner as SimulationRunner
    participant Builder as NetworkBuilder
    participant Configurator as NodeConfigurator
    participant NS3 as ns-3 Simulator
    
    CLI->>Executor: execute(config)
    Executor->>Cache: checkCache(configHash)
    Cache-->>Executor: cache miss
    Executor->>Runner: new SimulationRunner(config)
    Executor->>Runner: setup()
    Runner->>Builder: createNodes()
    Runner->>Builder: setupChannel()
    Runner->>Builder: installInternetStack()
    Runner->>Builder: assignAddresses()
    Runner->>Configurator: configurePhyLayer()
    Runner->>Configurator: configureMacLayer()
    Runner->>Configurator: configureAntennas()
    Runner->>Executor: setup complete
    Executor->>Runner: run()
    Runner->>NS3: Simulator::Run()
    NS3-->>Runner: simulation complete
    Runner->>Runner: generate trace file
    Runner-->>Executor: trace file path
    Executor->>Cache: storeResult(configHash, result)
    Executor-->>CLI: ExecutionResult
```

### Batch Execution (Parallel)

```mermaid
sequenceDiagram
    participant CLI
    participant Batch as BatchExecutor
    participant Executor as SimulationExecutor
    participant Cache as ResultCache
    participant Thread1
    participant Thread2
    participant ThreadN
    
    CLI->>Batch: executeParallel(configs, threads)
    Batch->>Batch: create thread pool
    
    par Thread 1
        Batch->>Thread1: execute config 1
        Thread1->>Executor: execute(config1)
        Executor->>Cache: checkCache()
        Cache-->>Executor: cache miss
        Executor->>Executor: run simulation
        Executor-->>Thread1: result 1
        Thread1-->>Batch: result 1
    and Thread 2
        Batch->>Thread2: execute config 2
        Thread2->>Executor: execute(config2)
        Executor->>Cache: checkCache()
        Cache-->>Executor: cache hit
        Executor-->>Thread2: cached result 2
        Thread2-->>Batch: result 2
    and Thread N
        Batch->>ThreadN: execute config N
        ThreadN->>Executor: execute(configN)
        Executor->>Cache: checkCache()
        Cache-->>Executor: cache miss
        Executor->>Executor: run simulation
        Executor-->>ThreadN: result N
        ThreadN-->>Batch: result N
    end
    
    Batch->>Batch: collect all results
    Batch->>Batch: generate summary
    Batch-->>CLI: Map<ConfigHash, ExecutionResult>
```

### Metrics Calculation

```mermaid
sequenceDiagram
    participant CLI
    participant Parser as TraceParser
    participant Calculator as MetricsCalculator
    participant Exporter as MetricsExporter
    
    CLI->>Parser: parseTraceFile(filepath)
    Parser->>Parser: read file line by line
    Parser->>Parser: validate format
    Parser->>Parser: extract fields
    Parser-->>CLI: Vector<TraceEntry>
    
    CLI->>Calculator: calculateThroughput(traceData)
    Calculator-->>CLI: throughput
    
    CLI->>Calculator: calculateLatencyStats(traceData)
    Calculator-->>CLI: LatencyStats
    
    CLI->>Calculator: calculateJitter(traceData)
    Calculator-->>CLI: JitterStats
    
    CLI->>Calculator: calculatePDR(traceData)
    Calculator-->>CLI: PDR
    
    CLI->>Calculator: calculateQoS(metrics)
    Calculator-->>CLI: QoS score
    
    CLI->>Calculator: calculateSpectralEfficiency(throughput, bandwidth)
    Calculator-->>CLI: spectral efficiency
    
    CLI->>Exporter: exportToJSON(result, filepath)
    Exporter-->>CLI: JSON file created
    
    CLI->>Exporter: exportToCSV(result, filepath)
    Exporter-->>CLI: CSV file created
```

### Configuration Loading and Validation

```mermaid
sequenceDiagram
    participant CLI
    participant Config as SimulationConfig
    participant Validator as ConfigValidator
    
    CLI->>Config: fromJSON(filepath)
    Config->>Config: parse JSON file
    Config->>Config: create SimulationConfig object
    Config-->>CLI: config object
    
    CLI->>Validator: validate(config)
    Validator->>Validator: validateNodeCount()
    Validator->>Validator: validatePacketSize()
    Validator->>Validator: validateInterArrivalTime()
    Validator->>Validator: validateProtocol()
    Validator->>Validator: validateModulation()
    
    alt Validation Success
        Validator-->>CLI: validation passed
        CLI->>CLI: proceed with simulation
    else Validation Failure
        Validator-->>CLI: throw ConfigurationError
        CLI->>CLI: display error message
        CLI->>CLI: exit with code 1
    end
```

## Summary

The 6G THz Network Simulation System architecture emphasizes:

1. **Modularity**: Clear separation of concerns into independent modules
2. **Maintainability**: Clean code structure with SOLID principles
3. **Extensibility**: Well-defined extension points for new features
4. **Performance**: C++ core for maximum simulation performance
5. **Testability**: Comprehensive unit and integration testing support
6. **Compatibility**: Full compatibility with existing ns-3 THz module

The architecture supports the complete simulation workflow from configuration to results analysis, with robust error handling, result caching, and batch execution capabilities.
