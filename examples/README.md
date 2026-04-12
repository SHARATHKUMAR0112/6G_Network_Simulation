# 6G THz Simulation Examples

This directory contains example files and pre-generated outputs demonstrating the 6G THz Network Simulation system.

## Directory Structure

```
examples/
├── README.md                    # This file
├── animations/                  # Pre-generated NetAnim visualization files
│   ├── README.md               # Detailed guide for NetAnim examples
│   ├── nanoscale_example.xml   # Nanoscale network visualization
│   ├── macroscale_example.xml  # Macroscale network visualization
│   └── high_density_example.xml # High-density network visualization
└── screenshots/                 # Screenshots of key visualization features
    ├── nanoscale_overview.png
    ├── macroscale_overview.png
    └── high_density_overview.png
```

## NetAnim Animations

The `animations/` directory contains pre-generated NetAnim XML files showcasing different network scenarios:

### Quick Start

```bash
# View nanoscale example (10 nodes, ADAPT-1, tight clustering)
netanim examples/animations/nanoscale_example.xml

# View macroscale example (50 nodes, ADAPT-3, wide distribution)
netanim examples/animations/macroscale_example.xml

# View high-density example (75 nodes, CSMA/CA, dense placement)
netanim examples/animations/high_density_example.xml
```

### What You'll See

**Nanoscale** (Green nodes):
- Tight node clustering around server
- Rapid packet exchanges
- High success rate (mostly green packets)
- ADAPT-1 protocol with directional antennas

**Macroscale** (Purple nodes):
- Wide node distribution
- Longer packet transmission times
- Mixed success/failure patterns
- ADAPT-3 protocol with 3-way handshake

**High-Density** (Orange nodes):
- Dense node placement
- High contention and collisions
- More red (failed) packets
- CSMA/CA protocol with RTS/CTS

### Installation

To view NetAnim files, install NetAnim:

```bash
# Ubuntu/WSL2
sudo apt-get install netanim

# Verify installation
which netanim
```

For detailed NetAnim usage, see [animations/README.md](animations/README.md)

## Generating Your Own Examples

All simulations generate NetAnim output by default:

```bash
# Run with configuration template
./thz_sim run --config configs/nanoscale.json

# Run with inline parameters
./thz_sim run --nodes 20 --protocol ADAPT_1 --duration 10

# Quick demo
./thz_sim --demo

# Custom output path
./thz_sim run --config myconfig.json --animation-output my_viz.xml
```

## Screenshots

The `screenshots/` directory contains example screenshots showing:

- Network topology layouts
- Node color coding by protocol
- Packet transmission patterns
- Success/failure visualization
- Timeline controls and features

These screenshots are useful for:
- Understanding what to expect in NetAnim
- Creating presentations and documentation
- Quick reference without running simulations

## Example Configurations

Example configuration files are in the `configs/` directory:

```bash
# Nanoscale configuration
configs/nanoscale.json

# Macroscale configuration
configs/macroscale.yaml

# High-density configuration
configs/high_density.json
```

Use these as templates for your own simulations.

## Protocol Comparison Examples

To compare different protocols visually:

```bash
# Generate animations for each protocol with same parameters
./thz_sim run --nodes 20 --packet-size 1024 --protocol CSMA \
  --seed 12345 --animation-output compare_csma.xml

./thz_sim run --nodes 20 --packet-size 1024 --protocol ADAPT_1 \
  --seed 12345 --animation-output compare_adapt1.xml

./thz_sim run --nodes 20 --packet-size 1024 --protocol CSMA_CA \
  --seed 12345 --animation-output compare_csmaca.xml

./thz_sim run --nodes 20 --packet-size 1024 --protocol ADAPT_3 \
  --seed 12345 --animation-output compare_adapt3.xml

# Open side-by-side to compare:
# - Blue nodes (CSMA): Simple, may show collisions
# - Green nodes (ADAPT-1): Fewer collisions, directional
# - Orange nodes (CSMA/CA): Minimal collisions, higher overhead
# - Purple nodes (ADAPT-3): Very few collisions, highest overhead
```

## Understanding Node Colors

| Protocol | Color | Handshake | Best For |
|----------|-------|-----------|----------|
| CSMA | Blue | 0-way | Low density, simple scenarios |
| ADAPT-1 | Green | 1-way | Moderate density, directional antennas |
| CSMA/CA | Orange | 2-way (RTS/CTS) | High density, collision avoidance |
| ADAPT-3 | Purple | 3-way | Dense networks, maximum reliability |

## Understanding Packet Colors

| Color | Status | Meaning |
|-------|--------|---------|
| Green | Success | Packet delivered successfully |
| Red | Failure | Packet failed (collision/interference/timeout) |

## Typical Metrics by Scenario

### Nanoscale (10 nodes, short range)
- **Throughput**: 100-150 Mbps
- **Latency**: 2-5 ms
- **PDR**: 95-99%
- **Jitter**: < 1 ms

### Macroscale (50 nodes, long range)
- **Throughput**: 50-100 Mbps
- **Latency**: 5-15 ms
- **PDR**: 85-95%
- **Jitter**: 1-3 ms

### High-Density (75 nodes, moderate range)
- **Throughput**: 30-80 Mbps (variable)
- **Latency**: 10-25 ms
- **PDR**: 75-90%
- **Jitter**: 2-5 ms

## Additional Resources

- **NetAnim Guide**: [../docs/NETANIM_GUIDE.md](../docs/NETANIM_GUIDE.md) - Comprehensive visualization guide
- **User Guide**: [../docs/USER_GUIDE.md](../docs/USER_GUIDE.md) - Complete user documentation
- **Tutorial**: [../docs/TUTORIAL.md](../docs/TUTORIAL.md) - Step-by-step tutorial
- **Configuration Guide**: [../docs/CONFIG_MODULE.md](../docs/CONFIG_MODULE.md) - Configuration details

## Quick Reference

```bash
# Install NetAnim
sudo apt-get install netanim

# View example
netanim examples/animations/nanoscale_example.xml

# Run demo
./thz_sim --demo

# Generate your own
./thz_sim run --config configs/nanoscale.json

# Disable animation
./thz_sim run --no-animation
```

## Notes

- All examples use fixed random seeds for reproducibility
- NetAnim files are generated by default for all simulations
- Use `--no-animation` flag to disable NetAnim generation
- Examples demonstrate typical behavior; actual results may vary
- Screenshots are for reference; actual NetAnim provides interactive controls

## Troubleshooting

**NetAnim not installed:**
```bash
sudo apt-get install netanim
```

**GUI doesn't work in WSL2:**
- Windows 11: Use WSLg (built-in)
- Windows 10: Install X server (VcXsrv/Xming)

**Animation file not generated:**
- Check if `--no-animation` was used
- Verify `animationEnabled: true` in config
- Check simulation logs for errors

For detailed troubleshooting, see [animations/README.md](animations/README.md)
