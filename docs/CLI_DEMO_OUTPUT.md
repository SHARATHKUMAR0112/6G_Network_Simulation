# CLI Demo Output - NetAnim Visualization Priority

This document demonstrates the enhanced CLI output that prioritizes NetAnim visualization as the primary showcase mechanism.

## New Features

### 1. --demo Command
Quick demonstration command that runs a small, fast simulation and automatically displays NetAnim visualization.

```bash
./thz_sim --demo
```

**Output:**
```
Running demonstration simulation...
This will showcase NetAnim visualization capabilities.

========================================
Simulation Complete
========================================

📊 VISUALIZATION OUTPUT:
   NetAnim File: demo_animation.xml

   View with: netanim demo_animation.xml
   Attempting to launch NetAnim viewer...
   ✓ NetAnim viewer launched

📁 Data Files:
   Trace File: results/trace_abc123_20260304.txt
   Execution Time: 12.5 seconds
   Config Hash: abc123def456

========================================
```

### 2. Enhanced Simulation Results Display
All simulation runs now display NetAnim output FIRST and prominently.

```bash
./thz_sim run --config configs/nanoscale.json
```

**Output:**
```
========================================
Simulation Complete
========================================

📊 VISUALIZATION OUTPUT:
   NetAnim File: animations/nanoscale.xml

   View with: netanim animations/nanoscale.xml
   Attempting to launch NetAnim viewer...
   ✓ NetAnim viewer launched

📁 Data Files:
   Trace File: results/trace_xyz789_20260304.txt
   Execution Time: 45.2 seconds
   Config Hash: xyz789abc123

========================================
```

### 3. NetAnim Installation Detection
When NetAnim is not installed, the system provides clear installation instructions.

**Output (when NetAnim not installed):**
```
📊 VISUALIZATION OUTPUT:
   NetAnim File: demo_animation.xml

   View with: netanim demo_animation.xml
   ⚠ NetAnim viewer not found
   Install with: sudo apt-get install netanim
```

### 4. --no-animation Flag
Disable NetAnim generation when not needed (overrides configuration file settings).

```bash
./thz_sim run --config configs/nanoscale.json --no-animation
```

**Output:**
```
========================================
Simulation Complete
========================================

📁 Data Files:
   Trace File: results/trace_xyz789_20260304.txt
   Execution Time: 43.8 seconds
   Config Hash: xyz789abc123

========================================
```

## Updated Help Output

```bash
./thz_sim --help
```

**Output:**
```
THz Network Simulation System v1.0.0
Usage: ./thz_sim <command> [options]

Commands:
  run                 Execute a single simulation
  --demo              Run quick demonstration with NetAnim visualization
  batch               Execute multiple simulations from directory
  analyze             Analyze trace file and calculate metrics
  cache               Manage result cache
  --help, -h          Display this help message
  --version, -v       Display version information

Run Command Options:
  --config <path>     Load configuration from JSON/YAML file
  --nodes <N>         Number of nodes (1-100)
  --packet-size <N>   Packet size in bytes (64-1500)
  --inter-arrival <T> Inter-arrival time in seconds (0.001-10.0)
  --protocol <name>   MAC protocol (CSMA, ADAPT_1, CSMA_CA, ADAPT_3)
  --modulation <name> Modulation scheme (BPSK, QPSK, PSK_8, QAM_16, QAM_64)
  --antenna <type>    Antenna type (DIRECTIONAL, OMNIDIRECTIONAL)
  --seed <N>          Random seed for reproducibility
  --duration <T>      Simulation duration in seconds
  --output <dir>      Output directory for trace files
  --verbose           Enable verbose logging to console
  --animation         Enable NetAnim XML generation (default: enabled)
  --no-animation      Disable NetAnim XML generation

Examples:
  # Run quick demo with visualization
  ./thz_sim --demo

  # Run simulation from config file
  ./thz_sim run --config configs/nanoscale.json

  # Run simulation with inline parameters
  ./thz_sim run --nodes 20 --packet-size 512 --protocol ADAPT_1

  # Run batch simulations in parallel
  ./thz_sim batch --batch configs/ --parallel 4
```

## Key Design Decisions

1. **NetAnim First**: Visualization output is always displayed before data files
2. **Automatic Launch**: System attempts to launch NetAnim viewer automatically when available
3. **Clear Instructions**: When NetAnim is not installed, clear installation instructions are provided
4. **Demo Command**: Quick --demo command for immediate visualization showcase
5. **Override Control**: --no-animation flag allows disabling animation when needed
6. **Visual Indicators**: Emoji icons (📊, 📁, ✓, ⚠) make output sections easily identifiable

## Implementation Details

### displaySimulationResults Function
Located in `src/main.cpp`, this function:
- Displays "Simulation Complete" header
- Shows NetAnim output FIRST with prominent formatting
- Checks NetAnim installation status
- Attempts automatic viewer launch
- Displays data files and execution metrics after visualization

### executeDemoCommand Function
Located in `src/main.cpp`, this function:
- Creates a small, fast demo configuration (5 nodes, 10 seconds)
- Uses ADAPT-1 protocol and QPSK modulation
- Enables animation by default
- Executes simulation and displays results
- Automatically attempts to launch NetAnim viewer

### CLI Enhancements
- Added --demo command to main command handler
- Added --no-animation flag support in runSimulation
- Updated help text to feature --demo prominently
- Updated examples to show --demo as first example

## Requirements Validated

This implementation validates the following requirements:
- **8.9**: CLI displays NetAnim file path prominently in output
- **8.10**: CLI provides command to open NetAnim viewer
- **8.11**: CLI supports --no-animation flag
- **27.5**: Progress monitoring displays NetAnim file path with viewing instructions
- **31.2**: Simulation completes, NetAnim file path displayed prominently
- **31.3**: Quick-start --demo command runs demo and displays NetAnim output
- **31.8**: System validates NetAnim installation
- **31.9**: System provides installation instructions when NetAnim missing
- **31.10**: --no-animation flag disables NetAnim generation

## Testing Recommendations

1. **Test with NetAnim installed**: Verify automatic viewer launch works
2. **Test without NetAnim**: Verify installation instructions are displayed
3. **Test --demo command**: Verify quick demo runs and displays visualization
4. **Test --no-animation flag**: Verify animation is disabled when flag is present
5. **Test configuration override**: Verify --no-animation overrides config file settings
