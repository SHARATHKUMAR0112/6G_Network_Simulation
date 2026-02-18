# Build Instructions

This document provides detailed instructions for building the 6G THz Network Simulation project.

## Prerequisites

### Platform Requirements

- **Operating System**: Windows 10/11 with WSL2 (Ubuntu 20.04 or later)
- **Architecture**: x86_64

### Required Software

1. **WSL2 with Ubuntu**
   - Install from Microsoft Store or using `wsl --install`
   - Ensure WSL2 is the default version: `wsl --set-default-version 2`

2. **Build Tools** (in WSL):
   - GCC 7+ or Clang 6+ (with C++17 support)
   - CMake 3.15+
   - Make or Ninja

3. **ns-3 Network Simulator**
   - Version 3.30 or higher recommended
   - Must be built and installed

4. **THz Module**
   - Custom ns-3 contrib module for THz band simulation
   - Should be located in `ThZ_module/thz/` directory

### Optional Software

- **nlohmann/json**: For JSON configuration support
- **yaml-cpp**: For YAML configuration support
- **Google Test**: For unit and property-based testing
- **Doxygen**: For API documentation generation

## Installation Steps

### 1. Set Up WSL2

If you haven't installed WSL2 yet:

```powershell
# In Windows PowerShell (as Administrator)
wsl --install
wsl --set-default-version 2
```

Restart your computer if prompted.

### 2. Install Dependencies in WSL

Open WSL terminal (run `wsl` in PowerShell or use Windows Terminal):

```bash
# Update package lists
sudo apt update

# Install build essentials
sudo apt install -y build-essential cmake git

# Install optional libraries
sudo apt install -y nlohmann-json3-dev libyaml-cpp-dev libgtest-dev

# Install documentation tools
sudo apt install -y doxygen graphviz
```

### 3. Install ns-3

If ns-3 is not already installed:

```bash
# Download ns-3 (example with version 3.38)
cd ~
wget https://www.nsnam.org/releases/ns-allinone-3.38.tar.bz2
tar xjf ns-allinone-3.38.tar.bz2
cd ns-allinone-3.38/ns-3.38

# Configure ns-3
./ns3 configure --enable-examples --enable-tests

# Build ns-3 (this may take 10-30 minutes)
./ns3 build

# Optionally install system-wide
sudo ./ns3 install
```

### 4. Verify THz Module

Ensure the THz module is present:

```bash
# Navigate to project directory
cd /mnt/host/f/Agent_Projects/6G_Network_Sim  # Adjust path as needed

# Check for THz module
ls -la ThZ_module/thz/
```

You should see the THz module source files.

### 5. Verify Build Setup

Run the verification script:

```bash
# Make script executable
chmod +x scripts/verify_build_setup.sh

# Run verification
./scripts/verify_build_setup.sh
```

Or from Windows PowerShell:

```powershell
.\scripts\verify_build_setup.ps1
```

## Building the Project

### Quick Build

```bash
# In WSL, navigate to project directory
cd /mnt/host/f/Agent_Projects/6G_Network_Sim

# Run build script
chmod +x scripts/build.sh
./scripts/build.sh
```

### Manual Build

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build (use all available cores)
make -j$(nproc)

# Run tests
ctest --output-on-failure
```

### Build Types

#### Debug Build
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make -j$(nproc)
```

Debug builds include:
- Debug symbols for GDB
- No optimization
- Additional runtime checks

#### Release Build (Default)
```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
```

Release builds include:
- Full optimization (-O3)
- No debug symbols
- Maximum performance

### Custom ns-3 Location

If ns-3 is installed in a non-standard location:

```bash
cmake -DNS3_DIR=/path/to/ns3/installation ..
```

## Build Targets

### Main Targets

- `make` or `make all`: Build all targets
- `make clean`: Clean build artifacts
- `make test` or `ctest`: Run test suite
- `make docs`: Generate API documentation (requires Doxygen)

### Specific Targets

As modules are implemented, specific targets will be available:
- `thz-sim`: Main simulation executable
- `placeholder_test`: Test framework verification

## Troubleshooting

### CMake Cannot Find ns-3

**Problem**: CMake reports "ns-3 not found"

**Solutions**:
1. Ensure ns-3 is built (not just downloaded)
2. Set `NS3_DIR` environment variable:
   ```bash
   export NS3_DIR=/path/to/ns3
   cmake ..
   ```
3. Check that ns-3 headers exist:
   ```bash
   ls /usr/local/include/ns3/
   ```

### THz Module Not Found

**Problem**: CMake warns "THz module not found"

**Solutions**:
1. Verify the module exists:
   ```bash
   ls ThZ_module/thz/
   ```
2. Ensure you're in the correct directory
3. Check that the module structure is correct

### Missing Dependencies

**Problem**: CMake warns about missing nlohmann/json or yaml-cpp

**Solutions**:
1. Install from package manager:
   ```bash
   sudo apt install nlohmann-json3-dev libyaml-cpp-dev
   ```
2. Or build from source if not available in your distribution

### Compiler Errors

**Problem**: Compilation fails with C++17 errors

**Solutions**:
1. Ensure GCC 7+ or Clang 6+:
   ```bash
   gcc --version
   ```
2. Update compiler if needed:
   ```bash
   sudo apt install gcc-9 g++-9
   sudo update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-9 90
   sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-9 90
   ```

### Google Test Not Found

**Problem**: Tests are not built

**Solutions**:
1. Install Google Test:
   ```bash
   sudo apt install libgtest-dev
   ```
2. Tests are optional; the project will build without them

### WSL Path Issues

**Problem**: Cannot access Windows files from WSL

**Solutions**:
1. Windows drives are mounted under `/mnt/host/` or `/mnt/`
2. Use WSL path: `/mnt/host/f/Agent_Projects/6G_Network_Sim`
3. Check mount points: `mount | grep mnt`

## Build Output

After a successful build, you'll find:

```
build/
├── CMakeCache.txt
├── compile_commands.json    # For IDE integration
├── tests/
│   └── placeholder_test     # Test executable
└── [other build artifacts]
```

## Next Steps

After building successfully:

1. Run tests: `ctest --output-on-failure`
2. Generate documentation: `make docs`
3. Proceed with implementing modules (see tasks.md)

## Performance Tips

- Use `-j$(nproc)` with make to use all CPU cores
- Use Ninja instead of Make for faster builds:
  ```bash
  cmake -G Ninja ..
  ninja
  ```
- Use ccache to speed up rebuilds:
  ```bash
  sudo apt install ccache
  cmake -DCMAKE_CXX_COMPILER_LAUNCHER=ccache ..
  ```

## Clean Build

To start fresh:

```bash
# Remove build directory
rm -rf build

# Rebuild
mkdir build && cd build && cmake .. && make -j$(nproc)
```

Or use the build script:

```bash
./scripts/build.sh Release clean
```
