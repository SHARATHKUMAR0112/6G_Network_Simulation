# NetAnim Animation Examples

This directory contains pre-generated NetAnim XML files demonstrating the 6G THz simulation system's visualization capabilities.

## Available Examples

### 1. Nanoscale Network Example

**File**: `nanoscale_example.xml`

**Configuration**:
- **Nodes**: 10 client nodes + 1 server
- **Protocol**: ADAPT-1 (Green nodes)
- **Modulation**: QPSK
- **Packet Size**: 512 bytes
- **Inter-arrival Time**: 0.01 seconds
- **Duration**: 10 seconds
- **Range**: Short (nanoscale)

**What to observe**:
- Green nodes (ADAPT-1 protocol) clustered tightly around server
- High packet density with rapid exchanges
- Mostly green packets indicating high success rate (PDR > 95%)
- Minimal red packets (low collision rate)
- Directional antenna behavior

**Typical metrics**:
- Throughput: 100-150 Mbps
- Latency: 2-5 ms
- PDR: 95-99%
- Jitter: < 1 ms

**View with**:
```bash
netanim nanoscale_example.xml
```

### 2. Macroscale Network Example

**File**: `macroscale_example.xml`

**Configuration**:
- **Nodes**: 50 client nodes + 1 server
- **Protocol**: ADAPT-3 (Purple nodes)
- **Modulation**: 64-QAM
- **Packet Size**: 1024 bytes
- **Inter-arrival Time**: 0.1 seconds
- **Duration**: 20 seconds
- **Range**: Long (macroscale)

**What to observe**:
- Purple nodes (ADAPT-3 protocol) spread across larger area
- Longer packet transmission times (visible propagation delay)
- Mixed green/red packets showing varied success patterns
- 3-way handshake overhead visible
- Spatial reuse patterns

**Typical metrics**:
- Throughput: 50-100 Mbps
- Latency: 5-15 ms
- PDR: 85-95%
- Jitter: 1-3 ms

**View with**:
```bash
netanim macroscale_example.xml
```

### 3. High-Density Network Example

**File**: `high_density_example.xml`

**Configuration**:
- **Nodes**: 75 client nodes + 1 server
- **Protocol**: CSMA/CA (Orange nodes)
- **Modulation**: 16-QAM
- **Packet Size**: 512 bytes
- **Inter-arrival Time**: 0.05 seconds
- **Duration**: 15 seconds
- **Range**: Moderate

**What to observe**:
- Orange nodes (CSMA/CA protocol) densely packed
- High contention for channel access
- More red packets indicating collisions
- Bursty traffic patterns
- RTS/CTS handshake reducing collisions

**Typical metrics**:
- Throughput: 30-80 Mbps (variable due to contention)
- Latency: 10-25 ms
- PDR: 75-90%
- Jitter: 2-5 ms

**View with**:
```bash
netanim high_density_example.xml
```

## Generating Your Own Examples

To generate NetAnim animations for your own configurations:

```bash
# Using configuration templates
./thz_sim run --config configs/nanoscale.json

# Using inline parameters
./thz_sim run --nodes 20 --protocol ADAPT_1 --duration 10

# Custom output path
./thz_sim run --config myconfig.json --animation-output my_animation.xml

# Quick demo
./thz_sim --demo
```

All simulations generate NetAnim output by default. Use `--no-animation` to disable.

## Viewing NetAnim Files

### Installation

```bash
# Ubuntu/WSL2
sudo apt-get install netanim

# Verify installation
which netanim
```

### Opening Files

```bash
# Open specific file
netanim nanoscale_example.xml

# Or use system default
xdg-open nanoscale_example.xml
```

### WSL2 GUI Support

**Windows 11**: Use WSLg (built-in GUI support)
```bash
# Update WSL
wsl --update

# Restart WSL
wsl --shutdown
# Then reopen WSL terminal
```

**Windows 10**: Install X server (VcXsrv or Xming)
```bash
# Set DISPLAY variable
export DISPLAY=$(cat /etc/resolv.conf | grep nameserver | awk '{print $2}'):0

# Launch NetAnim
netanim nanoscale_example.xml
```

## Understanding the Visualizations

### Node Color Coding

| Protocol | Color | Description |
|----------|-------|-------------|
| CSMA | Blue | 0-way handshake, simple carrier sensing |
| ADAPT-1 | Green | 1-way handshake, directional antennas |
| CSMA/CA | Orange | 2-way handshake (RTS/CTS) |
| ADAPT-3 | Purple | 3-way handshake, maximum reliability |

### Packet Color Coding

| Status | Color | Meaning |
|--------|-------|---------|
| Success | Green | Packet successfully delivered |
| Failure | Red | Packet failed (collision/interference/timeout) |

### Node Information

Click on any node to see:
- Node ID (Client X or Server)
- Protocol type
- Modulation scheme
- Packet size
- Position coordinates

### Timeline Controls

- **Play/Pause**: Control animation playback
- **Speed slider**: Adjust playback speed (slower for detailed analysis)
- **Timeline scrubber**: Jump to specific simulation time
- **Zoom**: Zoom in/out to see details or overview
- **Pan**: Click and drag to move around topology

## Example Screenshots

### Nanoscale Network
```
[Screenshot would show: Tight cluster of green nodes around central server,
 dense green packet flow, minimal red packets, high activity]
```

**Key features**:
- Compact topology (short range)
- High packet density
- Excellent success rate
- Rapid packet exchanges

### Macroscale Network
```
[Screenshot would show: Purple nodes spread across large area,
 longer packet paths, mixed green/red packets, visible propagation]
```

**Key features**:
- Wide distribution (long range)
- Visible propagation delays
- Spatial reuse patterns
- Moderate success rate

### High-Density Network
```
[Screenshot would show: Many orange nodes in moderate area,
 frequent red packets, bursty patterns, high contention]
```

**Key features**:
- Dense node placement
- High contention visible
- More collision events
- Irregular traffic patterns

## Interpreting Common Patterns

### Successful Operation
- **Visual**: Steady stream of green packets, minimal red
- **Metrics**: PDR > 95%, low latency, low jitter
- **Indicates**: Good network performance, proper configuration

### Network Congestion
- **Visual**: Increasing red packets, packet bursts, gaps
- **Metrics**: PDR < 80%, high latency, high jitter
- **Indicates**: Too many nodes, high contention, need optimization

### Protocol Comparison

**CSMA (Blue)**:
- Simplest protocol
- May show collision clusters
- Best for low-density scenarios

**ADAPT-1 (Green)**:
- 1-way handshake overhead
- Fewer collisions than CSMA
- Good for moderate density with directional antennas

**CSMA/CA (Orange)**:
- 2-way handshake (RTS/CTS)
- Minimal collisions
- Higher overhead but better for dense networks

**ADAPT-3 (Purple)**:
- 3-way handshake
- Very few collisions
- Highest overhead, maximum reliability

## Troubleshooting

### NetAnim Won't Open

**Problem**: `netanim` command not found

**Solution**:
```bash
sudo apt-get update
sudo apt-get install netanim
```

### GUI Doesn't Display in WSL2

**Windows 11 Solution**:
```bash
wsl --update
wsl --shutdown
# Reopen WSL terminal
```

**Windows 10 Solution**:
- Install VcXsrv or Xming on Windows
- Configure X server to allow connections
- Set DISPLAY variable in WSL

### Animation File Corrupted

**Problem**: NetAnim shows error loading XML

**Solution**:
1. Verify file is complete (check file size > 0)
2. Validate XML format: `xmllint --noout file.xml`
3. Re-generate animation if needed

### Performance Issues

**Problem**: NetAnim is slow with large simulations

**Solution**:
1. Reduce simulation duration for testing
2. Use fewer nodes for visualization
3. Increase animation update interval in configuration
4. Close other applications to free memory

## Additional Resources

- **NetAnim Guide**: [../docs/NETANIM_GUIDE.md](../docs/NETANIM_GUIDE.md)
- **User Guide**: [../docs/USER_GUIDE.md](../docs/USER_GUIDE.md)
- **Configuration Guide**: [../docs/CONFIG_MODULE.md](../docs/CONFIG_MODULE.md)
- **ns-3 NetAnim Documentation**: https://www.nsnam.org/wiki/NetAnim

## Quick Reference

```bash
# Install NetAnim
sudo apt-get install netanim

# View example
netanim nanoscale_example.xml

# Generate your own
./thz_sim run --config configs/nanoscale.json

# Quick demo
./thz_sim --demo

# Disable animation
./thz_sim run --no-animation
```

**Node Colors**: CSMA=Blue, ADAPT-1=Green, CSMA/CA=Orange, ADAPT-3=Purple  
**Packet Colors**: Success=Green, Failure=Red

## Notes

- Pre-generated examples are for demonstration purposes
- Actual simulation results may vary based on random seed
- Examples use fixed seeds for reproducibility
- All examples use directional antennas
- Server node is always at center (position 0,0)
- Client nodes are distributed in circular pattern

## Generating Examples

To regenerate these examples:

```bash
# Nanoscale
./thz_sim run --config configs/nanoscale.json --seed 12345 \
  --animation-output examples/animations/nanoscale_example.xml

# Macroscale
./thz_sim run --config configs/macroscale.yaml --seed 12345 \
  --animation-output examples/animations/macroscale_example.xml

# High-density
./thz_sim run --config configs/high_density.json --seed 12345 \
  --animation-output examples/animations/high_density_example.xml
```

Using fixed seeds ensures reproducible visualizations.
