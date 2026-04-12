# Windows Quick Start Guide

This guide helps you run the 6G THz Network Simulation on Windows using WSL (Windows Subsystem for Linux).

## Prerequisites

- Windows 10/11 with WSL2 installed
- If WSL is not installed, run in PowerShell as Administrator:
  ```powershell
  wsl --install
  ```
  Then restart your computer.

## Quick Start

The easiest way to get started is to run the quick start script:

```powershell
.\quick_start.ps1
```

This script will:
1. Check if WSL is available
2. Check if the project is built
3. Build the project if needed
4. Run the configuration demo

## Available Scripts

All scripts are PowerShell scripts (`.ps1`) that automatically run commands in WSL.

### 1. Quick Start Script

**File**: `quick_start.ps1`

**Description**: One-command setup and demo

**Usage**:
```powershell
.\quick_start.ps1
```

### 2. Build Project

**File**: `build_project.ps1`

**Description**: Build or rebuild the project

**Usage**:
```powershell
# Default build (Release mode)
.\build_project.ps1

# Debug build
.\build_project.ps1 -BuildType Debug

# Clean build
.\build_project.ps1 -Clean

# Help
.\build_project.ps1 -Help
```

### 3. Run Configuration Demo

**File**: `run_config_demo.ps1`

**Description**: Demonstrates the configuration module with various templates and validation

**Usage**:
```powershell
.\run_config_demo.ps1
```

**Output**: Shows default configurations, templates (nanoscale, macroscale, high-density), JSON/YAML serialization, and validation examples.

### 4. Run Simulation

**File**: `run_simulation.ps1`

**Description**: Run a full simulation with a configuration file

**Usage**:
```powershell
# Run with default config (nanoscale)
.\run_simulation.ps1

# Run with specific config
.\run_simulation.ps1 -Config configs/macroscale.yaml

# Run with verbose output
.\run_simulation.ps1 -Config configs/high_density.json -Verbose

# Help
.\run_simulation.ps1 -Help
```

**Note**: Requires ns-3 to be installed in WSL. See `docs/BUILD.md` for installation instructions.

### 5. Run Tests

**File**: `run_tests.ps1`

**Description**: Run the test suite

**Usage**:
```powershell
# Run all tests
.\run_tests.ps1

# Run all tests with verbose output
.\run_tests.ps1 -Verbose

# Run specific test
.\run_tests.ps1 -TestName config_test

# Help
.\run_tests.ps1 -Help
```

## Configuration Files

The project includes several pre-configured simulation scenarios:

- `configs/nanoscale.json` - Nanoscale network (10 nodes, short range)
- `configs/macroscale.yaml` - Macroscale network (50 nodes, long range)
- `configs/high_density.json` - High-density network (100 nodes)

## Troubleshooting

### "WSL is not available"

**Solution**: Install WSL
```powershell
# In PowerShell as Administrator
wsl --install
# Restart computer
```

### "Execution of scripts is disabled"

**Solution**: Enable script execution
```powershell
# In PowerShell as Administrator
Set-ExecutionPolicy RemoteSigned -Scope CurrentUser
```

### "Build failed - missing dependencies"

**Solution**: Install dependencies in WSL
```bash
# In WSL terminal
sudo apt update
sudo apt install -y build-essential cmake nlohmann-json3-dev libyaml-cpp-dev libgtest-dev
```

### "thz_sim not found"

**Cause**: The main simulation executable requires ns-3, which may not be installed.

**Solution**: 
1. You can still use the configuration demo: `.\run_config_demo.ps1`
2. To build the full simulation, install ns-3 in WSL (see `docs/BUILD.md`)

### "Cannot find path"

**Cause**: The scripts assume you're in the project root directory.

**Solution**: Navigate to the project directory first:
```powershell
cd F:\Agent_Projects\6G_Network_Sim
.\quick_start.ps1
```

## Project Structure

```
6G_Network_Sim/
├── quick_start.ps1              # Quick start script
├── build_project.ps1            # Build script
├── run_config_demo.ps1          # Config demo runner
├── run_simulation.ps1           # Simulation runner
├── run_tests.ps1                # Test runner
├── WINDOWS_QUICK_START.md       # This file
├── configs/                     # Configuration files
│   ├── nanoscale.json
│   ├── macroscale.yaml
│   └── high_density.json
├── docs/                        # Documentation
│   ├── README.md
│   ├── BUILD.md
│   ├── USER_GUIDE.md
│   └── CLI_USAGE.md
├── src/                         # Source code
├── tests/                       # Test files
└── build/                       # Build output (created by build script)
```

## Next Steps

After running the quick start:

1. **Explore configurations**: Edit files in `configs/` directory
2. **Read documentation**: Check `docs/USER_GUIDE.md` for detailed usage
3. **Run tests**: Use `.\run_tests.ps1` to verify functionality
4. **Build full simulation**: Install ns-3 in WSL (see `docs/BUILD.md`)

## Getting Help

- For build issues: See `docs/BUILD.md`
- For usage help: See `docs/USER_GUIDE.md`
- For CLI reference: See `docs/CLI_USAGE.md`
- For script help: Add `-Help` flag to any script

## Examples

### Example 1: First Time Setup
```powershell
# Run quick start (builds and runs demo)
.\quick_start.ps1
```

### Example 2: Run Different Configurations
```powershell
# Run nanoscale simulation
.\run_simulation.ps1 -Config configs/nanoscale.json

# Run macroscale simulation
.\run_simulation.ps1 -Config configs/macroscale.yaml

# Run high-density simulation
.\run_simulation.ps1 -Config configs/high_density.json -Verbose
```

### Example 3: Development Workflow
```powershell
# Make code changes...

# Rebuild
.\build_project.ps1

# Run tests
.\run_tests.ps1

# Run simulation
.\run_simulation.ps1
```

### Example 4: Clean Rebuild
```powershell
# Clean and rebuild
.\build_project.ps1 -Clean

# Run tests to verify
.\run_tests.ps1 -Verbose
```

## Additional Resources

- **Project Documentation**: `docs/README.md`
- **Architecture**: `docs/ARCHITECTURE.md`
- **Tutorial**: `docs/TUTORIAL.md`
- **Validation Report**: `docs/PROJECT_VERIFICATION_REPORT.md`
