# Python Bindings for 6G THz Network Simulation

This directory contains Python bindings for the 6G THz network simulation system, built using pybind11.

## Overview

The Python bindings provide access to the core C++ simulation functionality through a Python interface, enabling:

- Configuration management (create, load, validate, save configurations)
- Simulation execution (run simulations from Python)
- Metrics calculation (analyze trace data and compute performance metrics)
- Integration with Python visualization tools

## Building the Bindings

### Prerequisites

1. **Python 3.6+** with pip
2. **pybind11**: Install with `pip install pybind11`
3. **All C++ dependencies**: ns-3, nlohmann-json, yaml-cpp, etc.

### Build Instructions

The Python bindings are optional and must be explicitly enabled during CMake configuration:

```bash
# In WSL Ubuntu terminal
cd /path/to/6g-thz-simulation
mkdir build && cd build

# Configure with Python bindings enabled
cmake -DBUILD_PYTHON_BINDINGS=ON ..

# Build
make -j$(nproc)
```

After building, the `thz_sim` Python module will be created in the build directory.

### Using the Module

To use the module, you need to add the build directory to your Python path:

```python
import sys
sys.path.insert(0, '/path/to/build')
import thz_sim
```

Or install it to your Python environment:

```bash
# From the build directory
pip install .
```

## API Reference

### Enumerations

- **MACProtocol**: CSMA, ADAPT_1, CSMA_CA, ADAPT_3
- **ModulationScheme**: BPSK, QPSK, PSK_8, QAM_16, QAM_64
- **AntennaType**: DIRECTIONAL, OMNIDIRECTIONAL
- **ExecutionStatus**: PENDING, RUNNING, COMPLETED, FAILED, CACHED

### Data Structures

- **TraceEntry**: Represents a single packet transmission event
  - `client_id`: Source node ID
  - `packet_size`: Packet size in bytes
  - `packet_delay`: Packet delay in microseconds
  - `success`: Whether packet was successfully delivered
  - `discard`: Whether packet was discarded

- **LatencyStats**: Latency statistics
  - `mean`, `std_dev`, `min`, `max`: Basic statistics in milliseconds
  - `p50`, `p95`, `p99`: Percentiles in milliseconds

- **JitterStats**: Jitter statistics
  - `mean`, `std_dev`: Jitter statistics in milliseconds

- **NodeMetrics**: Per-node performance metrics
  - `node_id`: Node identifier
  - `throughput`: Throughput in Mbps
  - `latency`: LatencyStats object
  - `jitter`: JitterStats object
  - `pdr`: Packet Delivery Ratio (0-100%)

- **MetricsResult**: Aggregate metrics result
  - `throughput`: Aggregate throughput in Mbps
  - `spectral_efficiency`: Spectral efficiency in bits/s/Hz
  - `latency`: Aggregate latency statistics
  - `jitter`: Aggregate jitter statistics
  - `pdr`: Aggregate PDR (0-100%)
  - `qos`: Quality of Service composite score (0-1)
  - `per_node_metrics`: Dictionary of node_id to NodeMetrics

- **ExecutionResult**: Simulation execution result
  - `status`: ExecutionStatus enum
  - `trace_file_path`: Path to generated trace file
  - `error_message`: Error message if failed
  - `execution_time`: Execution time in seconds
  - `config_hash`: Configuration hash

### SimulationConfig Class

Configuration management for simulations.

**Factory Methods:**
- `SimulationConfig.from_json(filepath)`: Load from JSON file
- `SimulationConfig.from_yaml(filepath)`: Load from YAML file
- `SimulationConfig.create_nanoscale()`: Create nanoscale template
- `SimulationConfig.create_macroscale()`: Create macroscale template
- `SimulationConfig.create_high_density()`: Create high-density template

**Methods:**
- `validate()`: Validate configuration parameters
- `to_json()`: Serialize to JSON string
- `to_yaml()`: Serialize to YAML string
- `compute_hash()`: Compute deterministic hash

**Getters/Setters:**
- `get_node_count()` / `set_node_count(count)`
- `get_packet_size()` / `set_packet_size(size)`
- `get_inter_arrival_time()` / `set_inter_arrival_time(time)`
- `get_protocol()` / `set_protocol(protocol)`
- `get_modulation()` / `set_modulation(modulation)`
- `get_antenna_type()` / `set_antenna_type(type)`
- `get_random_seed()` / `set_random_seed(seed)`
- `get_simulation_duration()` / `set_simulation_duration(duration)`
- `get_configuration()` / `set_configuration(config)`
- `get_enable_animation()` / `set_enable_animation(enable)`

### SimulationExecutor Class

Execute simulations from Python.

**Methods:**
- `execute(config)`: Execute simulation with configuration
- `execute(config, progress_callback)`: Execute with progress monitoring
- `set_output_directory(directory)`: Set output directory for trace files
- `get_output_directory()`: Get output directory

**Progress Callback:**
```python
def progress_callback(current_time: float, progress: float):
    print(f"Progress: {progress:.1f}% (time: {current_time:.2f}s)")
```

### MetricsCalculator Class

Calculate performance metrics from trace data.

**Static Methods:**
- `calculate_throughput(trace_data, simulation_duration)`: Calculate throughput
- `calculate_per_node_throughput(trace_data, simulation_duration)`: Per-node throughput
- `calculate_aggregate_throughput(per_node_throughput)`: Aggregate throughput
- `calculate_latency_stats(trace_data)`: Latency statistics
- `calculate_per_node_latency(trace_data)`: Per-node latency
- `calculate_jitter(trace_data)`: Jitter statistics
- `calculate_per_node_jitter(trace_data)`: Per-node jitter
- `calculate_pdr(trace_data)`: Packet Delivery Ratio
- `calculate_per_node_pdr(trace_data)`: Per-node PDR
- `calculate_qos(metrics_result, throughput_weight, latency_weight, pdr_weight)`: QoS score
- `calculate_spectral_efficiency(throughput, bandwidth)`: Spectral efficiency
- `validate_metrics(metrics_result)`: Validate metrics

## Examples

### Basic Usage

```python
import thz_sim

# Create configuration from template
config = thz_sim.SimulationConfig.create_nanoscale()
config.set_node_count(20)
config.set_random_seed(42)

# Validate configuration
config.validate()

# Execute simulation
executor = thz_sim.SimulationExecutor()
result = executor.execute(config)

print(f"Status: {result.status}")
print(f"Trace file: {result.trace_file_path}")
```

### Configuration Management

```python
import thz_sim

# Create custom configuration
config = thz_sim.SimulationConfig()
config.set_node_count(25)
config.set_packet_size(512)
config.set_protocol(thz_sim.MACProtocol.ADAPT_3)
config.set_modulation(thz_sim.ModulationScheme.QAM_16)

# Save to file
json_str = config.to_json()
with open('my_config.json', 'w') as f:
    f.write(json_str)

# Load from file
loaded = thz_sim.SimulationConfig.from_json('my_config.json')
```

### Metrics Calculation

```python
import thz_sim

# Create sample trace data
trace_data = [
    thz_sim.TraceEntry(1, 256, 1500.0, True, False),
    thz_sim.TraceEntry(1, 256, 1600.0, True, False),
    thz_sim.TraceEntry(2, 256, 1550.0, True, False),
]

# Calculate metrics
throughput = thz_sim.MetricsCalculator.calculate_throughput(trace_data, 5.0)
pdr = thz_sim.MetricsCalculator.calculate_pdr(trace_data)
latency = thz_sim.MetricsCalculator.calculate_latency_stats(trace_data)

print(f"Throughput: {throughput:.4f} Mbps")
print(f"PDR: {pdr:.2f}%")
print(f"Mean latency: {latency.mean:.2f} ms")
```

## Example Scripts

The `examples/` directory contains complete example scripts:

- **basic_usage.py**: Demonstrates basic configuration, execution, and metrics
- **config_management.py**: Shows configuration creation, validation, and serialization

Run examples:

```bash
cd python/examples
python3 basic_usage.py
python3 config_management.py
```

## Integration with Visualization

The Python bindings are designed to work seamlessly with the visualization module (see `visualization.py`). You can:

1. Execute simulations using `SimulationExecutor`
2. Parse trace files or use trace data directly
3. Calculate metrics using `MetricsCalculator`
4. Visualize results using the visualization module

## Limitations

- Simulation execution requires ns-3 and the THz module to be installed
- If ns-3 is not available, configuration and metrics functionality still works
- The bindings expose the C++ API directly, so error messages may be C++ exceptions

## Troubleshooting

### Import Error: No module named 'thz_sim'

Make sure the build directory is in your Python path:

```python
import sys
sys.path.insert(0, '/path/to/build')
import thz_sim
```

### Build Error: pybind11 not found

Install pybind11:

```bash
pip install pybind11
```

### Simulation Execution Fails

Ensure ns-3 and the THz module are properly installed and the simulation module was built. Check the CMake output for warnings about missing dependencies.

## License

Same license as the main 6G THz simulation project.
