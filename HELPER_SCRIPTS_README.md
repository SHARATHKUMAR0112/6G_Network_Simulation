# Helper Scripts for Windows Users

This document describes the PowerShell helper scripts created to make it easy to run the 6G THz Network Simulation on Windows.

## Overview

These scripts automatically bridge Windows PowerShell and WSL (Windows Subsystem for Linux), allowing you to run the Linux-based simulation from Windows without manually typing WSL commands.

## Created Scripts

### 1. quick_start.ps1
**Purpose**: One-command setup and demo

**What it does**:
- Checks if WSL is installed
- Checks if the project is built
- Builds the project if needed
- Runs the configuration demo
- Shows next steps

**Usage**:
```powershell
.\quick_start.ps1
```

**When to use**: First time setup or when you want to quickly verify everything works.

---

### 2. build_project.ps1
**Purpose**: Build or rebuild the project in WSL

**What it does**:
- Checks WSL availability
- Optionally cleans the build directory
- Runs CMake configuration
- Compiles the project using make
- Reports build status

**Usage**:
```powershell
# Default build (Release mode)
.\build_project.ps1

# Debug build
.\build_project.ps1 -BuildType Debug

# Clean build (removes build directory first)
.\build_project.ps1 -Clean

# Help
.\build_project.ps1 -Help
```

**When to use**: After making code changes or when you need to rebuild.

---

### 3. run_config_demo.ps1
**Purpose**: Run the configuration module demonstration

**What it does**:
- Converts Windows path to WSL path
- Runs the config_demo executable in WSL
- Shows configuration templates, validation, and serialization examples

**Usage**:
```powershell
.\run_config_demo.ps1
```

**When to use**: To see how the configuration module works or to verify it's functioning correctly.

**Output includes**:
- Default configuration
- Nanoscale template (20 nodes, QAM-64)
- Macroscale template (10 nodes, QPSK)
- High-density template (50 nodes, CSMA/CA)
- JSON/YAML serialization examples
- Configuration validation examples
- Hash consistency verification

---

### 4. run_simulation.ps1
**Purpose**: Run a full simulation with a configuration file

**What it does**:
- Converts Windows path to WSL path
- Runs the thz_sim executable with specified config
- Optionally enables verbose output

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

**When to use**: To run actual network simulations.

**Note**: Requires ns-3 to be installed in WSL. See docs/BUILD.md for installation.

---

### 5. run_tests.ps1
**Purpose**: Run the test suite

**What it does**:
- Converts Windows path to WSL path
- Runs ctest (CMake test runner) in WSL
- Optionally runs specific tests or all tests
- Shows test results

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

**When to use**: To verify code changes haven't broken anything or to run specific tests.

**Available tests**:
- config_test - Configuration module tests
- types_test - Core data structures tests
- metrics_test - Metrics module tests
- exceptions_test - Exception handling tests
- logger_test - Logging functionality tests
- And more...

---

## How These Scripts Work

### Path Conversion
All scripts automatically convert Windows paths to WSL paths:
- Windows: `F:\Agent_Projects\6G_Network_Sim`
- WSL: `/mnt/f/Agent_Projects/6G_Network_Sim`

### WSL Command Execution
Scripts use the pattern:
```powershell
$cmd = "cd '$wslPath/build'; ./executable"
wsl bash -c $cmd
```

This:
1. Changes to the correct directory in WSL
2. Runs the Linux executable
3. Returns the exit code to PowerShell

### Error Handling
All scripts check exit codes and provide helpful error messages with troubleshooting steps.

## Common Workflows

### First Time Setup
```powershell
# Run quick start (checks everything and runs demo)
.\quick_start.ps1
```

### Development Workflow
```powershell
# 1. Make code changes in your editor

# 2. Rebuild
.\build_project.ps1

# 3. Run tests
.\run_tests.ps1

# 4. Run simulation
.\run_simulation.ps1
```

### Testing Different Configurations
```powershell
# Test nanoscale scenario
.\run_simulation.ps1 -Config configs/nanoscale.json

# Test macroscale scenario
.\run_simulation.ps1 -Config configs/macroscale.yaml

# Test high-density scenario
.\run_simulation.ps1 -Config configs/high_density.json -Verbose
```

### Clean Rebuild
```powershell
# Clean and rebuild from scratch
.\build_project.ps1 -Clean

# Verify with tests
.\run_tests.ps1 -Verbose
```

## Troubleshooting

### "WSL is not available"
**Problem**: WSL is not installed or not running

**Solution**:
```powershell
# In PowerShell as Administrator
wsl --install
# Restart computer
```

### "Execution of scripts is disabled"
**Problem**: PowerShell script execution is disabled

**Solution**:
```powershell
# In PowerShell as Administrator
Set-ExecutionPolicy RemoteSigned -Scope CurrentUser
```

### "Build failed - missing dependencies"
**Problem**: Required libraries not installed in WSL

**Solution**:
```bash
# In WSL terminal
sudo apt update
sudo apt install -y build-essential cmake nlohmann-json3-dev libyaml-cpp-dev libgtest-dev
```

### "thz_sim not found"
**Problem**: Main executable requires ns-3 which may not be installed

**Solution**:
- You can still use config_demo: `.\run_config_demo.ps1`
- To build full simulation, install ns-3 in WSL (see docs/BUILD.md)

### "Cannot find path"
**Problem**: Running script from wrong directory

**Solution**:
```powershell
# Navigate to project root first
cd F:\Agent_Projects\6G_Network_Sim
.\quick_start.ps1
```

## Script Parameters Summary

### build_project.ps1
- `-BuildType <Release|Debug>` - Build type (default: Release)
- `-Clean` - Clean build directory before building
- `-Help` - Show help message

### run_simulation.ps1
- `-Config <path>` - Path to configuration file (default: configs/nanoscale.json)
- `-Verbose` - Enable verbose output
- `-Help` - Show help message

### run_tests.ps1
- `-TestName <name>` - Run specific test (default: run all tests)
- `-Verbose` - Show detailed test output
- `-Help` - Show help message

## Benefits of These Scripts

1. **No manual WSL commands**: Just run PowerShell scripts
2. **Automatic path conversion**: Windows paths work seamlessly
3. **Error handling**: Clear error messages with solutions
4. **Help system**: Every script has `-Help` flag
5. **Consistent interface**: All scripts follow same patterns
6. **Time saving**: One command instead of multiple steps

## Next Steps

1. Run `.\quick_start.ps1` to verify everything works
2. Explore different configurations with `.\run_simulation.ps1`
3. Make code changes and use `.\build_project.ps1` to rebuild
4. Run tests with `.\run_tests.ps1` to verify changes

## Additional Resources

- [Windows Quick Start Guide](WINDOWS_QUICK_START.md) - Detailed Windows setup
- [Build Instructions](docs/BUILD.md) - Comprehensive build guide
- [User Guide](docs/USER_GUIDE.md) - How to use the simulation
- [CLI Usage](docs/CLI_USAGE.md) - Command-line interface reference

## Feedback

If you encounter issues with these scripts or have suggestions for improvements, please report them.
