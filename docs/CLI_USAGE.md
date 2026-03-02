# THz Simulation CLI Usage Guide

## Overview

The THz Network Simulation System provides a command-line interface for running simulations, batch processing, metrics analysis, and cache management.

## Building the CLI

**IMPORTANT**: All builds must be performed in WSL Ubuntu terminal, not Windows PowerShell or CMD.

```bash
# Open WSL Ubuntu terminal
cd /mnt/c/path/to/project

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build
make -j$(nproc)

# The executable will be: build/thz_sim
```

## Commands

### 1. Run Single Simulation

Execute a single simulation with configuration from file or inline parameters.

#### From Configuration File

```bash
./thz_sim run --config ../configs/nanoscale.json
```

#### With Inline Parameters

```bash
./thz_sim run --nodes 20 --packet-size 512 --protocol ADAPT_1 --modulation QAM_16
```

#### Available Parameters

- `--config <path>` - Load configuration from JSON/YAML file
- `--nodes <N>` - Number of nodes (1-100)
- `--packet-size <N>` - Packet size in bytes (64-1500)
- `--inter-arrival <T>` - Inter-arrival time in seconds (0.001-10.0)
- `--protocol <name>` - MAC protocol: CSMA, ADAPT_1, CSMA_CA, ADAPT_3
- `--modulation <name>` - Modulation: BPSK, QPSK, PSK_8, QAM_16, QAM_64
- `--antenna <type>` - Antenna type: DIRECTIONAL, OMNIDIRECTIONAL
- `--seed <N>` - Random seed for reproducibility
- `--duration <T>` - Simulation duration in seconds
- `--output <dir>` - Output directory for trace files (default: ./results)
- `--verbose` - Enable verbose logging to console
- `--animation` - Enable NetAnim XML generation

#### Example Output

```
Simulation completed successfully!
Trace file: ./results/trace_a1b2c3d4_20260301_120000.txt
Execution time: 45.3 seconds
Config hash: a1b2c3d4e5f6...
```

### 2. Batch Execution

Execute multiple simulations from a directory of configuration files.

#### Sequential Execution

```bash
./thz_sim batch --batch ../configs/
```

#### Parallel Execution

```bash
./thz_sim batch --batch ../configs/ --parallel 4
```

Use `--parallel 0` to automatically use all available CPU cores.

#### Options

- `--batch <dir>` - Directory containing JSON/YAML configuration files
- `--parallel <N>` - Number of parallel threads (0 = auto)
- `--output <dir>` - Output directory for trace files
- `--verbose` - Enable verbose logging

#### Example Output

```
[3/10] ✓ Completed: a1b2c3d4... (45.3s)

=== Batch Execution Summary ===
Total runs: 10
Successful: 9
Failed: 1
Cached: 2
Total time: 423.5 seconds
Average time: 42.4 seconds per simulation
```

### 3. Analyze Trace File

Calculate metrics from an existing trace file without running simulation.

```bash
./thz_sim analyze --analyze results/trace_abc123.txt
```

#### Options

- `--analyze <file>` - Trace file to analyze
- `--output <dir>` - Output directory for metrics files (default: ./results)
- `--format <fmt>` - Output format: json, csv, both (default: both)

#### Example Output

```
Metrics exported to: ./results/trace_abc123_metrics.json
Metrics exported to: ./results/trace_abc123_metrics.csv

=== Metrics Summary ===
Throughput: 125.4 Mbps
Latency (mean): 2.34 ms
Jitter (mean): 0.45 ms
PDR: 98.5 %
QoS Score: 0.87
Spectral Efficiency: 12.54 bits/s/Hz
```

### 4. Cache Management

Manage cached simulation results to avoid re-running expensive simulations.

#### List Cached Results

```bash
./thz_sim cache list
```

#### Clear All Cache

```bash
./thz_sim cache clear
```

#### Invalidate Specific Entry

```bash
./thz_sim cache invalidate a1b2c3d4e5f6...
```

## Exit Codes

The CLI uses the following exit codes:

- `0` - Success
- `1` - Configuration error (invalid parameters, missing files)
- `2` - Simulation error (ns-3 failures, runtime errors)
- `3` - I/O error (cannot write output files)

## Error Handling

All errors are displayed to stderr with clear descriptions:

```bash
Configuration Error: Invalid node count: 150 (valid range: 1-100)
Simulation Error: ns-3 initialization failed
I/O Error: Cannot write to output directory: /invalid/path
```

Errors are also logged to the log file with full context for debugging.

## Help and Version

```bash
# Display help
./thz_sim --help

# Display version
./thz_sim --version
```

## Examples

### Example 1: Quick Test Run

```bash
./thz_sim run --nodes 10 --duration 5 --verbose
```

### Example 2: Reproducible Experiment

```bash
./thz_sim run --config experiment.json --seed 12345 --output ./exp_results/
```

### Example 3: Parameter Sweep

Create multiple config files with different parameters, then:

```bash
./thz_sim batch --batch ./param_sweep/ --parallel 8 --output ./sweep_results/
```

### Example 4: Post-Processing

```bash
# Run simulation
./thz_sim run --config config.json --output ./results/

# Analyze results
./thz_sim analyze --analyze ./results/trace_*.txt --format json
```

## Tips

1. **Use verbose mode** during development: `--verbose`
2. **Set random seed** for reproducibility: `--seed 12345`
3. **Use parallel execution** for batch runs: `--parallel 0`
4. **Check cache** before long runs: `./thz_sim cache list`
5. **Organize outputs** with custom directories: `--output ./experiment_1/`

## Troubleshooting

### "Command not found"

Make sure you're in the build directory or use the full path:

```bash
cd build
./thz_sim --help
```

### "Configuration Error: File not found"

Use absolute paths or paths relative to current directory:

```bash
./thz_sim run --config /full/path/to/config.json
# or
./thz_sim run --config ../configs/nanoscale.json
```

### "Simulation Error: ns-3 not found"

Ensure ns-3 is properly installed and the THz module is built. See BUILD.md for details.

### "I/O Error: Cannot write to output directory"

Check that the output directory exists and you have write permissions:

```bash
mkdir -p ./results
chmod 755 ./results
```

## Advanced Usage

### Combining with Shell Scripts

```bash
#!/bin/bash
# Run parameter sweep
for nodes in 10 20 30 40 50; do
    ./thz_sim run --nodes $nodes --output ./sweep_n${nodes}/
done
```

### Piping and Redirection

```bash
# Save output to file
./thz_sim run --config config.json > simulation.log 2>&1

# Run in background
./thz_sim batch --batch ./configs/ --parallel 4 &
```

### Integration with Analysis Tools

```bash
# Export to JSON and process with jq
./thz_sim analyze --analyze trace.txt --format json
cat results/trace_metrics.json | jq '.throughput'
```

## See Also

- [Build Instructions](BUILD.md)
- [Configuration Guide](CONFIG_MODULE.md)
- [Metrics Documentation](METRICS_EXPORTER.md)
- [Project Setup](PROJECT_SETUP.md)
