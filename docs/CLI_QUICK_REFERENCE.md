# CLI Quick Reference - NetAnim Visualization

Quick reference guide for the THz Network Simulation System CLI with NetAnim visualization priority.

## Quick Start

### Run Demo (Fastest Way to See Visualization)
```bash
./thz_sim --demo
```
Runs a 5-node, 10-second simulation and automatically opens NetAnim viewer.

## Common Commands

### Run Single Simulation

**From config file:**
```bash
./thz_sim run --config configs/nanoscale.json
```

**With inline parameters:**
```bash
./thz_sim run --nodes 10 --packet-size 512 --protocol ADAPT_1 --modulation QPSK
```

**Disable animation:**
```bash
./thz_sim run --config configs/nanoscale.json --no-animation
```

### Run Batch Simulations

**Sequential execution:**
```bash
./thz_sim batch --batch configs/
```

**Parallel execution (4 threads):**
```bash
./thz_sim batch --batch configs/ --parallel 4
```

### Analyze Trace File

**Export to JSON and CSV:**
```bash
./thz_sim analyze --analyze results/trace_abc123.txt
```

**Export to JSON only:**
```bash
./thz_sim analyze --analyze results/trace_abc123.txt --format json
```

### Manage Cache

**List cached results:**
```bash
./thz_sim cache list
```

**Clear all cache:**
```bash
./thz_sim cache clear
```

**Invalidate specific entry:**
```bash
./thz_sim cache invalidate abc123def456
```

## Key Flags

### Animation Control
- `--animation` - Enable NetAnim (default: enabled)
- `--no-animation` - Disable NetAnim generation

### Configuration
- `--config <path>` - Load from JSON/YAML file
- `--nodes <N>` - Number of nodes (1-100)
- `--packet-size <N>` - Packet size in bytes (64-1500)
- `--inter-arrival <T>` - Inter-arrival time in seconds (0.001-10.0)
- `--protocol <name>` - MAC protocol (CSMA, ADAPT_1, CSMA_CA, ADAPT_3)
- `--modulation <name>` - Modulation (BPSK, QPSK, PSK_8, QAM_16, QAM_64)
- `--antenna <type>` - Antenna type (DIRECTIONAL, OMNIDIRECTIONAL)
- `--seed <N>` - Random seed for reproducibility
- `--duration <T>` - Simulation duration in seconds

### Output Control
- `--output <dir>` - Output directory for files
- `--verbose` - Enable verbose console logging
- `--format <fmt>` - Metrics format (json, csv, both)

### Batch Execution
- `--batch <dir>` - Directory with config files
- `--parallel <N>` - Number of parallel threads (0 = auto)

## Output Format

### Successful Simulation
```
========================================
Simulation Complete
========================================

📊 VISUALIZATION OUTPUT:
   NetAnim File: <path>
   View with: netanim <path>
   ✓ NetAnim viewer launched

📁 Data Files:
   Trace File: <path>
   Execution Time: <seconds>
   Config Hash: <hash>

========================================
```

### NetAnim Not Installed
```
📊 VISUALIZATION OUTPUT:
   NetAnim File: <path>
   View with: netanim <path>
   ⚠ NetAnim viewer not found
   Install with: sudo apt-get install netanim
```

### Animation Disabled
```
========================================
Simulation Complete
========================================

📁 Data Files:
   Trace File: <path>
   Execution Time: <seconds>
   Config Hash: <hash>

========================================
```

## Exit Codes

- `0` - Success
- `1` - Configuration error
- `2` - Simulation error
- `3` - I/O error

## Tips

1. **First Time Users**: Start with `./thz_sim --demo` to see visualization immediately
2. **Reproducibility**: Always use `--seed <N>` for reproducible results
3. **Performance**: Use `--no-animation` for faster execution when visualization not needed
4. **Batch Processing**: Use `--parallel` for faster batch execution on multi-core systems
5. **Cache**: Use cache to avoid re-running expensive simulations with same parameters

## NetAnim Viewer

### Install NetAnim
```bash
sudo apt-get install netanim
```

### Open Animation Manually
```bash
netanim <animation_file.xml>
```

### NetAnim Features
- Real-time packet transmission visualization
- Node position and mobility tracking
- Protocol-specific node colors
- Packet success/failure color coding
- Timeline controls for replay
- Zoom and pan controls

## Configuration Templates

The system provides three built-in templates:

1. **Nanoscale**: Short range, high density (10 nodes, small area)
2. **Macroscale**: Long range, moderate density (50 nodes, large area)
3. **High-Density**: Many nodes, moderate range (100 nodes, medium area)

All templates enable NetAnim animation by default.

## Help and Version

**Display help:**
```bash
./thz_sim --help
```

**Display version:**
```bash
./thz_sim --version
```

## Example Workflows

### Quick Demo
```bash
# Run demo and view visualization
./thz_sim --demo
```

### Single Simulation with Custom Parameters
```bash
# Run with specific parameters
./thz_sim run --nodes 20 --packet-size 1024 --protocol ADAPT_3 --seed 42

# View the generated NetAnim file
netanim <animation_file.xml>
```

### Parameter Sweep
```bash
# Create multiple config files with different parameters
# configs/sweep_nodes_10.json
# configs/sweep_nodes_20.json
# configs/sweep_nodes_30.json

# Run batch with parallel execution
./thz_sim batch --batch configs/ --parallel 4
```

### Reproducible Research
```bash
# Run with fixed seed
./thz_sim run --config configs/experiment.json --seed 12345

# Re-run with same seed (should produce identical results)
./thz_sim run --config configs/experiment.json --seed 12345

# Verify results are cached
./thz_sim cache list
```

### Analysis Only
```bash
# Analyze existing trace file
./thz_sim analyze --analyze results/trace_abc123.txt --format both

# View metrics
cat results/trace_abc123_metrics.json
```
