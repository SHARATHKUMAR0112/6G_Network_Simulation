# Python Bindings Installation Guide

## Overview

This guide explains how to build and install the Python bindings for the 6G THz Network Simulation system.

## Prerequisites

### Required

1. **Python 3.6 or later**
   ```bash
   python3 --version
   ```

2. **pip** (Python package manager)
   ```bash
   pip3 --version
   ```

3. **pybind11**
   ```bash
   pip3 install pybind11
   ```

4. **All C++ dependencies**:
   - ns-3 network simulator
   - nlohmann-json library
   - yaml-cpp library
   - CMake 3.15+
   - C++17 compatible compiler

### Optional (for visualization)

```bash
pip3 install matplotlib numpy
```

## Building Python Bindings

### Step 1: Install pybind11

```bash
pip3 install pybind11
```

Verify installation:
```bash
python3 -c "import pybind11; print(pybind11.get_include())"
```

### Step 2: Configure CMake with Python Bindings Enabled

**IMPORTANT**: All builds must be done in WSL Ubuntu terminal, not Windows PowerShell or CMD.

```bash
# Open WSL Ubuntu terminal
cd /path/to/6g-thz-simulation

# Create build directory
mkdir -p build
cd build

# Configure with Python bindings enabled
cmake -DBUILD_PYTHON_BINDINGS=ON ..
```

Expected output should include:
```
-- Found pybind11 - Python bindings will be built
-- Python bindings module 'thz_sim' will be built
```

### Step 3: Build the Project

```bash
# Build with all CPU cores
make -j$(nproc)
```

This will create the `thz_sim` Python module in the build directory.

### Step 4: Verify the Build

Check that the module was created:

```bash
ls -la thz_sim*.so
```

You should see a file like `thz_sim.cpython-38-x86_64-linux-gnu.so` (exact name depends on Python version).

## Using the Python Module

### Option 1: Add Build Directory to Python Path

```python
import sys
sys.path.insert(0, '/path/to/build')
import thz_sim

# Test import
config = thz_sim.SimulationConfig.create_nanoscale()
print(f"Node count: {config.get_node_count()}")
```

### Option 2: Install to Python Environment

From the build directory:

```bash
# Copy the module to Python site-packages
sudo cp thz_sim*.so $(python3 -c "import site; print(site.getsitepackages()[0])")
```

Or create a symbolic link:

```bash
ln -s $(pwd)/thz_sim*.so $(python3 -c "import site; print(site.getsitepackages()[0])")/thz_sim.so
```

Then you can import from anywhere:

```python
import thz_sim
```

### Option 3: Use PYTHONPATH Environment Variable

```bash
export PYTHONPATH=/path/to/build:$PYTHONPATH
python3 your_script.py
```

## Testing the Installation

### Basic Test

```python
import thz_sim

# Test enumerations
print("MAC Protocols:", dir(thz_sim.MACProtocol))

# Test configuration
config = thz_sim.SimulationConfig.create_nanoscale()
print(f"Nanoscale config: {config.get_node_count()} nodes")

# Test validation
config.validate()
print("Configuration is valid!")

# Test serialization
json_str = config.to_json()
print(f"JSON length: {len(json_str)} characters")
```

### Run Example Scripts

```bash
cd python/examples

# Add build directory to path
export PYTHONPATH=/path/to/build:$PYTHONPATH

# Run basic usage example
python3 basic_usage.py

# Run configuration management example
python3 config_management.py
```

## Troubleshooting

### Error: "No module named 'thz_sim'"

**Solution**: Make sure the build directory is in your Python path:

```python
import sys
sys.path.insert(0, '/path/to/build')
import thz_sim
```

### Error: "pybind11 not found" during CMake

**Solution**: Install pybind11:

```bash
pip3 install pybind11
```

If still not found, specify the path manually:

```bash
cmake -DBUILD_PYTHON_BINDINGS=ON -Dpybind11_DIR=/path/to/pybind11 ..
```

### Error: "undefined symbol" when importing

**Solution**: This usually means the C++ libraries weren't linked properly. Rebuild:

```bash
cd build
rm -rf *
cmake -DBUILD_PYTHON_BINDINGS=ON ..
make -j$(nproc)
```

### Error: "ImportError: dynamic module does not define module export function"

**Solution**: The module was built for a different Python version. Rebuild with the correct Python:

```bash
cmake -DBUILD_PYTHON_BINDINGS=ON -DPYTHON_EXECUTABLE=$(which python3) ..
make -j$(nproc)
```

### Python Bindings Not Built

Check CMake output for warnings. Common issues:

1. **pybind11 not installed**: `pip3 install pybind11`
2. **BUILD_PYTHON_BINDINGS not enabled**: Add `-DBUILD_PYTHON_BINDINGS=ON` to cmake command
3. **Python development headers missing**: `sudo apt install python3-dev`

### Simulation Execution Fails

The Python bindings expose the C++ API, so simulation execution requires:

1. ns-3 installed and found by CMake
2. THz module present in `ThZ_module/thz/`
3. All simulation modules built successfully

If ns-3 is not available, you can still use:
- Configuration management (create, load, validate, save)
- Metrics calculation (if you have trace data)
- Visualization module

## Building Without ns-3

If you only want configuration and metrics functionality without simulation execution:

```bash
cmake -DBUILD_PYTHON_BINDINGS=ON ..
make -j$(nproc)
```

The bindings will be built with limited functionality:
- ✓ SimulationConfig (all methods)
- ✓ MetricsCalculator (all methods)
- ✗ SimulationExecutor (requires ns-3)

## Platform-Specific Notes

### WSL Ubuntu (Recommended)

All development and building should be done in WSL Ubuntu terminal:

```bash
# Open WSL Ubuntu
wsl

# Navigate to project (Windows paths are mounted at /mnt/c/)
cd /mnt/c/path/to/project

# Build as normal
mkdir build && cd build
cmake -DBUILD_PYTHON_BINDINGS=ON ..
make -j$(nproc)
```

### Native Linux

Same as WSL Ubuntu instructions.

### macOS

Should work the same as Linux, but ensure you have:
- Xcode Command Line Tools
- Python 3 from Homebrew (recommended)

```bash
brew install python3
pip3 install pybind11
```

### Windows (Not Recommended)

Building on native Windows is not supported. Use WSL Ubuntu instead.

## Uninstalling

To remove the Python module:

```bash
# If installed to site-packages
sudo rm $(python3 -c "import site; print(site.getsitepackages()[0])")/thz_sim*.so

# If using symbolic link
sudo rm $(python3 -c "import site; print(site.getsitepackages()[0])")/thz_sim.so
```

## Next Steps

After successful installation:

1. Read `python/README.md` for API reference
2. Try example scripts in `python/examples/`
3. Read `python/VISUALIZATION.md` for visualization guide
4. Start building your own simulation scripts!

## Getting Help

If you encounter issues:

1. Check CMake output for warnings
2. Verify all prerequisites are installed
3. Try rebuilding from scratch (delete build directory)
4. Check that you're using WSL Ubuntu terminal (not Windows terminal)
5. Consult the main project README for C++ build issues
