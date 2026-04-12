# NetAnim Visualization Guide

## Overview

NetAnim is the primary output mechanism for the 6G THz Network Simulation system. This guide explains how to interpret NetAnim visualizations, understand node and packet color coding, and troubleshoot common issues.

## What is NetAnim?

NetAnim (Network Animator) is a standalone Qt-based application that visualizes ns-3 network simulations. It provides:

- **Real-time network topology visualization**
- **Packet transmission animations**
- **Node mobility tracking**
- **Timeline controls for replay and analysis**
- **Statistical overlays and metrics**

## Getting Started

### Installation

```bash
# Ubuntu/WSL2
sudo apt-get install netanim

# Verify installation
which netanim
netanim --version
```

### Opening Animation Files

```bash
# Open a specific animation file
netanim path/to/animation.xml

# Example
netanim animations/simulation_12345.xml
```

The system automatically generates NetAnim XML files for all simulations (unless disabled with `--no-animation`).

## Understanding the Visualization

### Node Color Coding by Protocol

Nodes are color-coded based on their MAC protocol configuration:

| Protocol | Color | RGB Values | Description |
|----------|-------|------------|-------------|
| **CSMA** | Blue | (0, 100, 255) | 0-way handshake protocol |
| **ADAPT-1** | Green | (0, 255, 100) | 1-way handshake protocol |
| **CSMA/CA** | Orange | (255, 165, 0) | 2-way handshake protocol |
| **ADAPT-3** | Purple | (200, 0, 255) | 3-way handshake protocol |

**Why color coding matters**: Quickly identify which protocol is being used in the simulation and distinguish between different node types in mixed-protocol scenarios.

### Packet Color Coding

Packets are color-coded based on transmission outcome:

| Status | Color | Meaning |
|--------|-------|---------|
| **Success** | Green | Packet successfully delivered to destination |
| **Failure** | Red | Packet failed to reach destination (collision, interference, or timeout) |

**Interpreting packet flows**:
- **Dense green packets**: High successful transmission rate, good network performance
- **Frequent red packets**: Network congestion, interference, or configuration issues
- **Mixed green/red**: Normal operation with some packet loss (typical in wireless networks)

### Node Descriptions and Labels

Each node displays descriptive information when selected or hovered:

- **Node ID**: Unique identifier (e.g., "Client 0", "Server 0")
- **Protocol**: MAC protocol in use (CSMA, ADAPT-1, CSMA/CA, ADAPT-3)
- **Modulation**: Modulation scheme (BPSK, QPSK, 8-PSK, 16-QAM, 64-QAM)
- **Packet Size**: Configured packet size in bytes
- **Position**: X, Y coordinates in the topology

**Example node description**:
```
Node: Client 3
Protocol: ADAPT-1
Modulation: QPSK
Packet Size: 1024 bytes
Position: (50.0, 75.0)
```

### Network Topology Layout

The simulation uses specific topology patterns:

- **Server nodes**: Typically positioned at the center or in a fixed location
- **Client nodes**: Distributed around the server(s) based on the scenario:
  - **Nanoscale**: Tight clustering, short distances
  - **Macroscale**: Wider distribution, longer distances
  - **High-density**: Many nodes in moderate area

### Directional Antenna Visualization

For simulations using directional antennas:

- **Antenna orientation**: Indicated by node shape or directional markers
- **Beam patterns**: May be visible as directional indicators
- **Dynamic steering**: Watch for antenna reorientation during ADAPT protocol operation

## Timeline Controls and Replay Features

### Basic Controls

| Control | Function |
|---------|----------|
| **Play** | Start/resume animation playback |
| **Pause** | Pause animation at current time |
| **Stop** | Stop and reset to beginning |
| **Speed slider** | Adjust playback speed (slower for detailed analysis, faster for overview) |
| **Timeline scrubber** | Jump to specific simulation time |

### Advanced Features

- **Step-by-step playback**: Use frame-by-frame controls to analyze specific events
- **Time markers**: Set bookmarks at interesting simulation moments
- **Zoom controls**: Zoom in/out to see topology details or overview
- **Pan**: Click and drag to move around the topology
- **Node selection**: Click nodes to see detailed information

### Analyzing Specific Time Periods

To analyze a specific time period:

1. Use the timeline scrubber to jump to the start time
2. Slow down playback speed for detailed observation
3. Use pause to freeze at critical moments
4. Step forward frame-by-frame to see packet-by-packet behavior

## Interpretation Guidelines for Common Patterns

### Successful Network Operation

**What to look for**:
- Steady stream of green packets from clients to server
- Minimal red (failed) packets
- Smooth, consistent packet flow
- No long gaps in transmission

**Metrics correlation**:
- High PDR (Packet Delivery Ratio) > 95%
- Low latency and jitter
- High throughput

### Network Congestion

**What to look for**:
- Increasing number of red (failed) packets
- Packet bursts followed by gaps
- Multiple simultaneous transmissions (collisions)
- Irregular packet timing

**Metrics correlation**:
- Decreased PDR < 80%
- Increased latency and jitter
- Reduced throughput

### Protocol-Specific Patterns

#### CSMA (Blue nodes)
- **Expected behavior**: Simple carrier sensing, immediate transmission when channel is clear
- **Collision pattern**: Multiple nodes may transmit simultaneously, causing red packets
- **Best for**: Low-density scenarios with minimal contention

#### ADAPT-1 (Green nodes)
- **Expected behavior**: 1-way handshake before data transmission
- **Collision pattern**: Fewer collisions than CSMA due to handshake
- **Best for**: Moderate density with directional antennas

#### CSMA/CA (Orange nodes)
- **Expected behavior**: 2-way handshake (RTS/CTS) before data transmission
- **Collision pattern**: Minimal collisions, but higher overhead
- **Best for**: High-density scenarios where collision avoidance is critical

#### ADAPT-3 (Purple nodes)
- **Expected behavior**: 3-way handshake with full collision avoidance
- **Collision pattern**: Very few collisions, highest overhead
- **Best for**: Dense networks with directional antennas requiring maximum reliability

### Mobility Patterns

If mobility is enabled:

- **Static nodes**: Remain in fixed positions (typical for server nodes)
- **Random walk**: Nodes move in random directions (typical for client nodes)
- **Directional movement**: Nodes move along specific paths
- **Antenna steering**: Watch for antenna reorientation as nodes move

### Interference and Signal Issues

**Visual indicators**:
- Red packets concentrated in specific areas (dead zones)
- Successful transmissions only at close range
- Asymmetric communication (one direction works, other doesn't)

**Possible causes**:
- Insufficient transmission power
- High noise floor
- Incorrect SINR threshold
- Antenna misalignment

## Common Visualization Scenarios

### Scenario 1: Nanoscale Network (10 nodes, short range)

**Expected visualization**:
- Nodes clustered tightly around server
- Rapid packet exchanges
- High success rate (mostly green packets)
- Minimal propagation delay visible

**Typical protocol**: ADAPT-1 (green nodes)

### Scenario 2: Macroscale Network (50 nodes, long range)

**Expected visualization**:
- Nodes spread across larger area
- Longer packet transmission times (visible propagation)
- More varied success/failure patterns
- Potential for spatial reuse

**Typical protocol**: ADAPT-3 (purple nodes)

### Scenario 3: High-Density Network (many nodes, moderate range)

**Expected visualization**:
- Many nodes in moderate area
- High contention for channel access
- More red packets due to collisions
- Bursty traffic patterns

**Typical protocol**: CSMA/CA (orange nodes) or ADAPT-3 (purple nodes)

## Troubleshooting NetAnim Issues

### NetAnim Won't Open

**Problem**: `netanim` command not found

**Solution**:
```bash
# Install NetAnim
sudo apt-get update
sudo apt-get install netanim

# Verify installation
which netanim
```

**Problem**: NetAnim installed but won't launch in WSL2

**Solution**: WSL2 requires X server for GUI applications
```bash
# Install X server (VcXsrv or Xming on Windows)
# Set DISPLAY environment variable
export DISPLAY=:0

# Or use WSLg (Windows 11)
# WSLg provides built-in GUI support
```

### Animation File Not Generated

**Problem**: Simulation completes but no animation file

**Solution**:
1. Check if animation was disabled: `--no-animation` flag
2. Verify animation is enabled in configuration: `"animationEnabled": true`
3. Check output directory exists and is writable
4. Review simulation logs for errors

### Animation File Corrupted or Won't Load

**Problem**: NetAnim shows error loading XML file

**Solution**:
1. Verify file is complete (simulation finished successfully)
2. Check file size (should be > 0 bytes)
3. Validate XML format:
```bash
xmllint --noout animations/simulation.xml
```
4. Check for disk space issues during simulation

### Animation Playback Issues

**Problem**: Animation is too fast or too slow

**Solution**: Use the speed slider in NetAnim to adjust playback rate

**Problem**: Can't see packet transmissions

**Solution**:
1. Zoom in to see packet details
2. Slow down playback speed
3. Check that packets are actually being transmitted (review trace file)
4. Verify packet metadata is enabled in configuration

**Problem**: Nodes not visible or off-screen

**Solution**:
1. Use zoom out to see full topology
2. Check node positions in configuration
3. Reset view to default (View → Reset)

### Performance Issues

**Problem**: NetAnim is slow or unresponsive with large simulations

**Solution**:
1. Reduce animation update interval in configuration (less frequent updates)
2. Reduce simulation duration for initial testing
3. Use fewer nodes for visualization testing
4. Close other applications to free memory

**Problem**: Animation file is very large

**Solution**:
1. Reduce simulation duration
2. Increase animation update interval (e.g., 0.1s instead of 0.01s)
3. Reduce number of nodes
4. Compress animation file: `gzip animations/simulation.xml`

### WSL2-Specific Issues

**Problem**: GUI doesn't display in WSL2

**Solution**:
1. **Windows 11**: Use WSLg (built-in GUI support)
   - Update WSL: `wsl --update`
   - Restart WSL: `wsl --shutdown` then reopen

2. **Windows 10**: Install X server
   - Install VcXsrv or Xming on Windows
   - Configure X server to allow connections
   - Set DISPLAY variable: `export DISPLAY=$(cat /etc/resolv.conf | grep nameserver | awk '{print $2}'):0`

**Problem**: NetAnim crashes on startup in WSL2

**Solution**:
1. Update graphics drivers on Windows host
2. Try different X server (VcXsrv vs Xming)
3. Check X server configuration (disable access control)
4. Use native Linux installation if WSL2 issues persist

## Advanced Tips

### Comparing Multiple Simulations

To compare different configurations:

1. Generate animations with descriptive names:
   ```bash
   ./thz-sim run --config config1.json --animation-output compare_csma.xml
   ./thz-sim run --config config2.json --animation-output compare_adapt1.xml
   ```

2. Open animations side-by-side in separate NetAnim windows

3. Synchronize playback manually to compare behavior at same simulation time

### Extracting Insights from Animations

**Protocol performance comparison**:
- Run same scenario with different protocols
- Compare packet success rates visually
- Note differences in collision patterns

**Scaling analysis**:
- Run with increasing node counts
- Observe when network becomes congested
- Identify optimal density for protocol

**Range testing**:
- Vary node distances
- Observe maximum successful transmission range
- Identify dead zones or coverage gaps

### Creating Presentation Materials

**Screenshots**:
1. Pause animation at interesting moment
2. Use NetAnim's screenshot feature (File → Save Screenshot)
3. Annotate screenshots to highlight key features

**Video capture**:
1. Use screen recording software (OBS Studio, SimpleScreenRecorder)
2. Record NetAnim playback at appropriate speed
3. Add narration or annotations in video editor

## Integration with Metrics Analysis

NetAnim visualization complements quantitative metrics:

| Visual Observation | Corresponding Metric |
|-------------------|---------------------|
| Green packet density | PDR (Packet Delivery Ratio) |
| Packet timing regularity | Jitter |
| Packet transmission frequency | Throughput |
| Red packet clusters | Collision rate, interference |
| Transmission gaps | Channel utilization |

**Workflow**:
1. Run simulation (generates both animation and trace file)
2. View NetAnim to understand qualitative behavior
3. Analyze metrics to quantify performance
4. Correlate visual patterns with metric values

## Summary

NetAnim visualization provides immediate, intuitive understanding of network behavior:

- **Node colors** indicate protocol type
- **Packet colors** show success/failure
- **Timeline controls** enable detailed analysis
- **Troubleshooting** addresses common issues

Use NetAnim as your primary tool for understanding simulation results, then dive into quantitative metrics for detailed analysis.

## Additional Resources

- **NetAnim Documentation**: https://www.nsnam.org/wiki/NetAnim
- **ns-3 Animation Tutorial**: https://www.nsnam.org/docs/animation/html/
- **Project User Guide**: [USER_GUIDE.md](USER_GUIDE.md)
- **Architecture Documentation**: [ARCHITECTURE.md](ARCHITECTURE.md)

## Quick Reference

```bash
# Install NetAnim
sudo apt-get install netanim

# Run demo with visualization
./thz-sim --demo

# Run simulation with custom animation output
./thz-sim run --config myconfig.json --animation-output my_animation.xml

# Disable animation
./thz-sim run --no-animation

# Open animation
netanim animations/simulation.xml
```

**Node Colors**: CSMA=Blue, ADAPT-1=Green, CSMA/CA=Orange, ADAPT-3=Purple  
**Packet Colors**: Success=Green, Failure=Red
