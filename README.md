# 6G THz Network Simulation

A modular C++ simulation framework for 6G Terahertz (THz) band wireless networks built on ns-3.

## Quick Start (Windows)

```powershell
.\quick_start.ps1
```

This will check your environment, build the project if needed, and run a configuration demo.

## Requirements

- **Windows 10/11** with WSL2 (Windows Subsystem for Linux)
- **ns-3 Network Simulator** (for full simulation features)
- **Build tools**: GCC 7+, CMake 3.15+
- **Optional**: nlohmann/json, yaml-cpp, Google Test

## Available Commands

| Command | Description |
|---------|-------------|
| `.\quick_start.ps1` | One-command setup and demo |
| `.\build_project.ps1` | Build or rebuild the project |
| `.\run_config_demo.ps1` | Run configuration module demo |
| `.\run_simulation.ps1` | Run a simulation with config file |
| `.\run_tests.ps1` | Run the test suite |

Add `-Help` to any command for usage information.

## Project Structure

```
6G_Network_Sim/
├── src/                    # Source code
│   ├── config/            # Configuration management
│   ├── sim/               # Simulation core
│   ├── metrics/           # Metrics calculation
│   ├── exec/              # Execution engine
│   └── util/              # Utilities (logging, exceptions)
├── include/thz/           # Public headers
├── tests/                 # Test suite
├── configs/               # Configuration files
│   ├── nanoscale.json
│   ├── macroscale.yaml
│   └── high_density.json
├── docs/                  # Documentation
├── python/                # Python bindings
└── scripts/               # Build and utility scripts
```

## Features

- **Modular Architecture**: Clean separation of concerns (config, simulation, metrics, execution)
- **Flexible Configuration**: JSON/YAML support with validation and templates
- **Comprehensive Metrics**: Throughput, latency, jitter, PDR, QoS, spectral efficiency
- **Batch Execution**: Run multiple simulations in parallel
- **Result Caching**: Avoid re-running identical simulations
- **Python Bindings**: Use the simulation from Python
- **Visualization**: matplotlib-based visualization tools

## Simulation Scenarios

The project includes pre-configured scenarios:

- **Nanoscale**: 20 nodes, short range, high data rate (QAM-64)
- **Macroscale**: 10 nodes, long range, moderate data rate (QPSK)
- **High-Density**: 50 nodes, dense deployment, CSMA/CA

## Documentation

- [Windows Quick Start Guide](WINDOWS_QUICK_START.md) - Detailed Windows setup
- [Build Instructions](docs/BUILD.md) - Comprehensive build guide
- [User Guide](docs/USER_GUIDE.md) - How to use the simulation
- [CLI Usage](docs/CLI_USAGE.md) - Command-line interface reference
- [Architecture](docs/ARCHITECTURE.md) - System design and architecture
- [Tutorial](docs/TUTORIAL.md) - Step-by-step tutorial

## Example Usage

### Run Configuration Demo
```powershell
.\run_config_demo.ps1
```

### Run a Simulation
```powershell
# Run with default config (nanoscale)
.\run_simulation.ps1

# Run with specific config
.\run_simulation.ps1 -Config configs/macroscale.yaml

# Run with verbose output
.\run_simulation.ps1 -Config configs/high_density.json -Verbose
```

### Run Tests
```powershell
# Run all tests
.\run_tests.ps1

# Run specific test
.\run_tests.ps1 -TestName config_test

# Run with verbose output
.\run_tests.ps1 -Verbose
```

### Build Project
```powershell
# Default build (Release mode)
.\build_project.ps1

# Debug build
.\build_project.ps1 -BuildType Debug

# Clean build
.\build_project.ps1 -Clean
```

## Supported Protocols

- **CSMA**: Carrier Sense Multiple Access
- **ADAPT-1**: Adaptive MAC protocol variant 1
- **CSMA/CA**: CSMA with Collision Avoidance
- **ADAPT-3**: Adaptive MAC protocol variant 3

## Supported Modulation Schemes

- **BPSK**: Binary Phase Shift Keying
- **QPSK**: Quadrature Phase Shift Keying
- **8PSK**: 8-Phase Shift Keying
- **16QAM**: 16-Quadrature Amplitude Modulation
- **64QAM**: 64-Quadrature Amplitude Modulation

## Project Status

- ✅ Configuration Module - Fully functional
- ✅ Metrics Module - Fully functional
- ✅ Core Data Structures - Complete
- ✅ Exception Handling - Complete
- ⚠️ Simulation Core - Implemented (requires ns-3 for testing)
- ⚠️ Execution Module - Implemented (requires ns-3 for testing)
- ✅ Python Bindings - Implemented
- ✅ Visualization - Implemented

See [Project Verification Report](docs/PROJECT_VERIFICATION_REPORT.md) for detailed status.

## Troubleshooting

### WSL Not Available
```powershell
# Install WSL (as Administrator)
wsl --install
# Restart computer
```

### Script Execution Disabled
```powershell
# Enable script execution (as Administrator)
Set-ExecutionPolicy RemoteSigned -Scope CurrentUser
```

### Missing Dependencies
```bash
# In WSL terminal
sudo apt update
sudo apt install -y build-essential cmake nlohmann-json3-dev libyaml-cpp-dev libgtest-dev
```

### ns-3 Not Installed
The configuration and metrics modules work without ns-3. For full simulation features, see [Build Instructions](docs/BUILD.md) for ns-3 installation.

## Contributing

This project follows a modular architecture with clear separation of concerns. See [Architecture Documentation](docs/ARCHITECTURE.md) for design details.

## License

[Add license information here]

## References

- [ns-3 Network Simulator](https://www.nsnam.org/)
- [THz Band Communication](https://en.wikipedia.org/wiki/Terahertz_radiation)
- [6G Wireless Systems](https://en.wikipedia.org/wiki/6G_(network))

## Contact

[Add contact information here]
