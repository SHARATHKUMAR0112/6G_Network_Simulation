# Configuration Module

The Configuration Module provides a comprehensive system for managing simulation parameters in the 6G THz Network Simulation system.

## Features

- **Type-safe configuration**: All parameters are strongly typed with validation
- **Multiple formats**: Support for JSON and YAML configuration files
- **Templates**: Pre-defined templates for common scenarios (nanoscale, macroscale, high-density)
- **Validation**: Comprehensive parameter validation with descriptive error messages
- **Hashing**: Deterministic configuration hashing for result caching
- **Serialization**: Round-trip serialization to JSON and YAML

## Classes

### SimulationConfig

Main configuration class that encapsulates all simulation parameters.

#### Parameters

- `nodeCount` (int): Number of nodes in the network (range: 1-100)
- `packetSize` (int): Size of packets in bytes (range: 64-1500)
- `interArrivalTime` (double): Time between packet transmissions in seconds (range: 0.001-10.0)
- `protocol` (MACProtocol): MAC protocol (CSMA, ADAPT_1, CSMA_CA, ADAPT_3)
- `modulation` (ModulationScheme): Modulation scheme (BPSK, QPSK, PSK_8, QAM_16, QAM_64)
- `antennaType` (AntennaType): Antenna type (DIRECTIONAL, OMNIDIRECTIONAL)
- `randomSeed` (int): Random seed for reproducibility
- `simulationDuration` (double): Duration of simulation in seconds
- `configuration` (int): Configuration identifier (1, 20-29)

#### Factory Methods

##### fromJSON(filepath)
Load configuration from a JSON file.

```cpp
SimulationConfig config = SimulationConfig::fromJSON("config.json");
```

##### fromYAML(filepath)
Load configuration from a YAML file.

```cpp
SimulationConfig config = SimulationConfig::fromYAML("config.yaml");
```

##### createNanoscale()
Create a nanoscale network configuration for short-range, high-density scenarios.

**Use case**: Dense nano-networks with high throughput requirements

**Parameters**:
- 20 nodes
- 256 byte packets
- 0.05s inter-arrival time
- ADAPT-1 protocol
- QAM-64 modulation
- 5s simulation duration

```cpp
SimulationConfig config = SimulationConfig::createNanoscale();
```

##### createMacroscale()
Create a macroscale network configuration for long-range, moderate-density scenarios.

**Use case**: Wide-area networks with reliability focus

**Parameters**:
- 10 nodes
- 1024 byte packets
- 0.2s inter-arrival time
- ADAPT-3 protocol
- QPSK modulation
- 20s simulation duration

```cpp
SimulationConfig config = SimulationConfig::createMacroscale();
```

##### createHighDensity()
Create a high-density network configuration for many-node, moderate-range scenarios.

**Use case**: Dense deployments with many competing nodes

**Parameters**:
- 50 nodes
- 512 byte packets
- 0.1s inter-arrival time
- CSMA/CA protocol
- QAM-16 modulation
- 15s simulation duration

```cpp
SimulationConfig config = SimulationConfig::createHighDensity();
```

#### Methods

##### validate()
Validate all configuration parameters. Throws `ConfigurationError` if any parameter is invalid.

```cpp
try {
    config.validate();
} catch (const ConfigurationError& e) {
    std::cerr << "Invalid parameter: " << e.getParameterName() << std::endl;
    std::cerr << "Error: " << e.what() << std::endl;
}
```

##### toJSON()
Serialize configuration to JSON string.

```cpp
std::string json = config.toJSON();
std::cout << json << std::endl;
```

##### toYAML()
Serialize configuration to YAML string.

```cpp
std::string yaml = config.toYAML();
std::cout << yaml << std::endl;
```

##### computeHash()
Compute a deterministic SHA-256 hash of the configuration for caching and identification.

```cpp
std::string hash = config.computeHash();
std::cout << "Config hash: " << hash << std::endl;
```

### ConfigValidator

Static validator class for configuration parameters.

#### Methods

- `validateNodeCount(int)`: Validate node count is in range [1, 100]
- `validatePacketSize(int)`: Validate packet size is in range [64, 1500]
- `validateInterArrivalTime(double)`: Validate inter-arrival time is in range [0.001, 10.0]
- `validateProtocol(MACProtocol)`: Validate protocol is a valid enum value
- `validateModulation(ModulationScheme)`: Validate modulation is a valid enum value
- `validate(SimulationConfig)`: Validate entire configuration

All methods throw `ConfigurationError` with descriptive messages on validation failure.

## Configuration File Formats

### JSON Format

```json
{
    "nodeCount": 20,
    "packetSize": 256,
    "interArrivalTime": 0.05,
    "protocol": "ADAPT_1",
    "modulation": "QAM_64",
    "antennaType": "DIRECTIONAL",
    "randomSeed": 42,
    "simulationDuration": 5.0,
    "configuration": 1
}
```

### YAML Format

```yaml
nodeCount: 20
packetSize: 256
interArrivalTime: 0.05
protocol: ADAPT_1
modulation: QAM_64
antennaType: DIRECTIONAL
randomSeed: 42
simulationDuration: 5.0
configuration: 1
```

## Usage Examples

### Example 1: Load and validate configuration

```cpp
#include "thz/config.h"
#include "thz/exceptions.h"

using namespace thz::config;
using namespace thz::util;

try {
    // Load from JSON
    SimulationConfig config = SimulationConfig::fromJSON("my_config.json");
    
    // Validate
    config.validate();
    
    // Use configuration
    std::cout << "Nodes: " << config.getNodeCount() << std::endl;
    
} catch (const IOError& e) {
    std::cerr << "File error: " << e.what() << std::endl;
} catch (const ConfigurationError& e) {
    std::cerr << "Invalid config: " << e.what() << std::endl;
}
```

### Example 2: Create and customize template

```cpp
// Start with nanoscale template
SimulationConfig config = SimulationConfig::createNanoscale();

// Customize parameters
config.setNodeCount(30);
config.setRandomSeed(123);

// Validate
config.validate();

// Save to file
std::ofstream file("custom_config.json");
file << config.toJSON();
file.close();
```

### Example 3: Configuration hashing for caching

```cpp
SimulationConfig config = SimulationConfig::fromJSON("config.json");

// Compute hash for cache lookup
std::string hash = config.computeHash();

// Check if results exist in cache
if (cache.has(hash)) {
    std::cout << "Using cached results" << std::endl;
    return cache.get(hash);
} else {
    // Run simulation and cache results
    auto results = runSimulation(config);
    cache.store(hash, results);
    return results;
}
```

## Error Handling

The configuration module uses exception-based error handling:

- **IOError**: Thrown when file operations fail (file not found, permission denied, etc.)
- **ParseError**: Thrown when JSON/YAML parsing fails
- **ConfigurationError**: Thrown when parameter validation fails

All exceptions inherit from `THzException` and provide descriptive error messages.

## Building

The configuration module requires:
- C++17 compiler
- nlohmann/json library
- yaml-cpp library
- OpenSSL (for SHA-256 hashing)

Build with CMake:

```bash
mkdir build && cd build
cmake ..
make
```

## Testing

Run unit tests:

```bash
cd build
ctest -R ConfigTest
```

Run demo program:

```bash
./config_demo
```

## See Also

- [Requirements Document](../requirements.md)
- [Design Document](../design.md)
- [API Documentation](../api/index.html) (generated with Doxygen)
