# 6G THz Network Simulation - Tutorial

## Table of Contents

1. [Introduction](#introduction)
2. [Prerequisites](#prerequisites)
3. [Tutorial 1: Running Your First Simulation](#tutorial-1-running-your-first-simulation)
4. [Tutorial 2: Understanding Configuration Files](#tutorial-2-understanding-configuration-files)
5. [Tutorial 3: Interpreting Results](#tutorial-3-interpreting-results)
6. [Tutorial 4: Running Batch Experiments](#tutorial-4-running-batch-experiments)
7. [Tutorial 5: Using Cache for Faster Iterations](#tutorial-5-using-cache-for-faster-iterations)
8. [Tutorial 6: Parameter Sweeps](#tutorial-6-parameter-sweeps)
9. [Tutorial 7: Visualizing Networks with NetAnim](#tutorial-7-visualizing-networks-with-netanim)
10. [Next Steps](#next-steps)

## Introduction

This tutorial will guide you through using the 6G THz Network Simulation System, from running your first simulation to conducting advanced parameter sweeps. Each tutorial builds on the previous one, so it's recommended to follow them in order.

### What You'll Learn

- How to run simulations with different configurations
- How to interpret simulation results and metrics
- How to conduct batch experiments and parameter sweeps
- How to use result caching for faster iterations
- How to visualize network topology and packet flow

### Time Required

- Each tutorial: 10-15 minutes
- Complete tutorial series: 1-2 hours

## Prerequisites

Before starting this tutorial, ensure you have:

1. **Installed WSL2 with Ubuntu** on Windows
2. **Built the project** successfully (see [BUILD.md](BUILD.md))
3. **Verified the build** by running tests
4. **Basic understanding** of network simulation concepts

### Verify Installation

Open WSL Ubuntu terminal and verify:

```bash
# Navigate to project directory
cd /mnt/c/path/to/6G_Network_Sim

# Check that build succeeded
ls build/thz_sim

# Check that configuration files exist
ls configs/
```

You should see the `thz_sim` executable and configuration files.

## Tutorial 1: Running Your First Simulation

### Step 1: Navigate to Build Directory

```bash
cd /mnt/c/path/to/6G_Network_Sim/build
```

### Step 2: Run a Simple Simulation

Let's run a simulation with the nanoscale template:

```bash
./thz_sim run --config ../configs/nanoscale.json --verbose
```

**What's happening:**
- `run`: Command to execute a single simulation
- `--config ../configs/nanoscale.json`: Load configuration from file
- `--verbose`: Display detailed output to console

### Step 3: Observe the Output

You should see output similar to:

```
[INFO] [Config] Loading configuration from: ../configs/nanoscale.json
[INFO] [Config] Configuration loaded successfully
[INFO] [Config] Validating configuration...
[INFO] [Config] Configuration validated successfully
[INFO] [Executor] Initializing random seed: 42
[INFO] [Executor] Starting simulation...
[INFO] [SimRunner] Setting up network...
[INFO] [SimRunner] Network setup complete
[INFO] [SimRunner] Running simulation...
[INFO] [SimRunner] Simulation complete
[INFO] [Executor] Simulation completed successfully
[INFO] [Executor] Trace file: ./results/trace_a1b2c3d4_20260301_120000.txt
[INFO] [Executor] Execution time: 45.3 seconds
```

### Step 4: Check the Output Files

```bash
ls -lh results/
```

You should see:
- `trace_*.txt`: Trace file with packet transmission data

### Step 5: Analyze the Results

```bash
./thz_sim analyze --analyze results/trace_*.txt --format both
```

This will generate:
- `trace_*_metrics.json`: Metrics in JSON format
- `trace_*_metrics.csv`: Metrics in CSV format

### Step 6: View the Metrics

```bash
# View JSON metrics
cat results/trace_*_metrics.json | head -20

# View CSV metrics
cat results/trace_*_metrics.csv
```

**Congratulations!** You've run your first simulation and analyzed the results.

## Tutorial 2: Understanding Configuration Files

### Step 1: Examine a Configuration File

```bash
cat ../configs/nanoscale.json
```

You'll see:

```json
{
  "nodeCount": 20,
  "packetSize": 256,
  "interArrivalTime": 0.05,
  "protocol": "ADAPT_1",
  "modulation": "QAM_64",
  "antennaType": "DIRECTIONAL",
  "simulationDuration": 5.0,
  "randomSeed": 42,
  "configuration": 1,
  "enableAnimation": false
}
```

### Step 2: Understand Each Parameter

| Parameter | Value | Meaning |
|-----------|-------|---------|
| `nodeCount` | 20 | 20 client nodes (plus 1 server) |
| `packetSize` | 256 | Each packet is 256 bytes |
| `interArrivalTime` | 0.05 | Packets generated every 0.05 seconds (20 packets/sec) |
| `protocol` | ADAPT_1 | Use ADAPT-1 protocol (1-way handshake) |
| `modulation` | QAM_64 | Use 64-QAM modulation (high data rate) |
| `antennaType` | DIRECTIONAL | Use directional antennas |
| `simulationDuration` | 5.0 | Run simulation for 5 seconds |
| `randomSeed` | 42 | Use seed 42 for reproducibility |
| `configuration` | 1 | Network configuration ID (affects node placement) |
| `enableAnimation` | false | Don't generate NetAnim XML |

### Step 3: Create Your Own Configuration

Create a new configuration file:

```bash
cat > ../configs/my_first_config.json <<EOF
{
  "nodeCount": 10,
  "packetSize": 512,
  "interArrivalTime": 0.1,
  "protocol": "ADAPT_1",
  "modulation": "QPSK",
  "antennaType": "DIRECTIONAL",
  "simulationDuration": 10.0,
  "randomSeed": 12345,
  "configuration": 1,
  "enableAnimation": false
}
EOF
```

### Step 4: Run with Your Configuration

```bash
./thz_sim run --config ../configs/my_first_config.json --verbose
```

### Step 5: Compare with Nanoscale

Notice the differences:
- Fewer nodes (10 vs 20)
- Larger packets (512 vs 256 bytes)
- Lower packet rate (0.1 vs 0.05 seconds)
- Different modulation (QPSK vs QAM-64)
- Longer simulation (10 vs 5 seconds)

**Key Takeaway**: Configuration parameters significantly affect simulation behavior and results.

## Tutorial 3: Interpreting Results

### Step 1: Run a Simulation

```bash
./thz_sim run --config ../configs/nanoscale.json
```

### Step 2: Analyze the Results

```bash
./thz_sim analyze --analyze results/trace_*.txt --format json
```

### Step 3: Examine the Metrics

```bash
cat results/trace_*_metrics.json
```

You'll see metrics like:

```json
{
  "throughput": 125.4,
  "spectralEfficiency": 12.54,
  "latency": {
    "mean": 2.34,
    "stdDev": 0.45,
    "min": 1.2,
    "max": 5.6,
    "p50": 2.1,
    "p95": 3.8,
    "p99": 4.9
  },
  "jitter": {
    "mean": 0.45,
    "stdDev": 0.12
  },
  "pdr": 98.5,
  "qos": 0.87
}
```

### Step 4: Interpret Each Metric

#### Throughput: 125.4 Mbps

**What it means**: The network successfully delivered 125.4 megabits per second.

**Is it good?**
- ✅ Excellent: > 100 Mbps
- ⚠️ Moderate: 50-100 Mbps
- ❌ Poor: < 50 Mbps

**Interpretation**: This is excellent throughput for a THz network.

#### Latency: Mean 2.34 ms

**What it means**: On average, packets take 2.34 milliseconds to travel from source to destination.

**Is it good?**
- ✅ Excellent: < 5 ms
- ⚠️ Moderate: 5-20 ms
- ❌ Poor: > 20 ms

**Interpretation**: This is excellent latency, suitable for real-time applications.

#### Latency Percentiles

- **p50 (2.1 ms)**: 50% of packets have latency ≤ 2.1 ms (median)
- **p95 (3.8 ms)**: 95% of packets have latency ≤ 3.8 ms
- **p99 (4.9 ms)**: 99% of packets have latency ≤ 4.9 ms

**Interpretation**: Most packets (95%) have latency under 4 ms, with only 5% experiencing higher delays.

#### Jitter: Mean 0.45 ms

**What it means**: The variation between consecutive packet delays is 0.45 ms on average.

**Is it good?**
- ✅ Excellent: < 1 ms
- ⚠️ Moderate: 1-5 ms
- ❌ Poor: > 5 ms

**Interpretation**: Very low jitter indicates stable, consistent network performance.

#### PDR: 98.5%

**What it means**: 98.5% of packets were successfully delivered.

**Is it good?**
- ✅ Excellent: > 95%
- ⚠️ Moderate: 85-95%
- ❌ Poor: < 85%

**Interpretation**: Excellent packet delivery ratio with minimal losses.

#### QoS Score: 0.87

**What it means**: Composite quality score combining throughput, latency, and PDR.

**Is it good?**
- ✅ Excellent: > 0.8
- ⚠️ Moderate: 0.6-0.8
- ❌ Poor: < 0.6

**Interpretation**: Excellent overall network quality.

### Step 5: Compare Different Configurations

Run simulations with different protocols:

```bash
# ADAPT-1 (1-way handshake)
./thz_sim run --nodes 20 --protocol ADAPT_1 --output results/adapt1/

# ADAPT-3 (3-way handshake)
./thz_sim run --nodes 20 --protocol ADAPT_3 --output results/adapt3/

# CSMA (0-way handshake)
./thz_sim run --nodes 20 --protocol CSMA --output results/csma/

# CSMA/CA (2-way handshake)
./thz_sim run --nodes 20 --protocol CSMA_CA --output results/csmaca/
```

Analyze and compare:

```bash
for dir in results/*/; do
  echo "=== $(basename $dir) ==="
  ./thz_sim analyze --analyze ${dir}trace_*.txt --format json
  cat ${dir}trace_*_metrics.json | grep -E '"throughput"|"pdr"|"latency"'
  echo
done
```

**Key Takeaway**: Different protocols have different performance characteristics. ADAPT protocols typically offer better throughput, while CSMA protocols may have lower latency.

## Tutorial 4: Running Batch Experiments

### Step 1: Create Multiple Configurations

Create a directory for batch experiments:

```bash
mkdir -p ../configs/batch_experiment
```

Create configurations for different node counts:

```bash
for nodes in 10 20 30 40 50; do
  cat > ../configs/batch_experiment/config_n${nodes}.json <<EOF
{
  "nodeCount": ${nodes},
  "packetSize": 1024,
  "interArrivalTime": 0.1,
  "protocol": "ADAPT_1",
  "modulation": "QPSK",
  "antennaType": "DIRECTIONAL",
  "simulationDuration": 10.0,
  "randomSeed": 42,
  "configuration": 1,
  "enableAnimation": false
}
EOF
done
```

### Step 2: Run Batch Execution (Sequential)

```bash
./thz_sim batch --batch ../configs/batch_experiment/ --output results/batch/
```

You'll see progress updates:

```
[1/5] Running: config_n10.json
[1/5] ✓ Completed: a1b2c3d4... (42.3s)
[2/5] Running: config_n20.json
[2/5] ✓ Completed: e5f6g7h8... (45.7s)
...
```

### Step 3: Run Batch Execution (Parallel)

For faster execution, use parallel mode:

```bash
./thz_sim batch --batch ../configs/batch_experiment/ --parallel 4 --output results/batch_parallel/
```

This will run 4 simulations concurrently.

### Step 4: View Batch Summary

At the end, you'll see a summary:

```
=== Batch Execution Summary ===
Total runs: 5
Successful: 5
Failed: 0
Cached: 0
Total time: 215.3 seconds
Average time: 43.1 seconds per simulation
```

### Step 5: Analyze All Results

```bash
for trace in results/batch/trace_*.txt; do
  ./thz_sim analyze --analyze $trace --format csv
done
```

### Step 6: Aggregate Results

Create a summary of all results:

```bash
echo "nodes,throughput,latency_mean,pdr" > results/batch_summary.csv

for csv in results/batch/trace_*_metrics.csv; do
  # Extract node count from filename
  nodes=$(echo $csv | grep -oP 'n\K\d+')
  
  # Extract metrics
  throughput=$(grep "^throughput," $csv | cut -d',' -f2)
  latency=$(grep "^latency_mean," $csv | cut -d',' -f2)
  pdr=$(grep "^pdr," $csv | cut -d',' -f2)
  
  echo "$nodes,$throughput,$latency,$pdr" >> results/batch_summary.csv
done

cat results/batch_summary.csv
```

**Key Takeaway**: Batch execution enables efficient parameter sweeps and comparative analysis.

## Tutorial 5: Using Cache for Faster Iterations

### Step 1: Run a Simulation

```bash
./thz_sim run --config ../configs/nanoscale.json
```

Note the execution time (e.g., 45 seconds).

### Step 2: Run the Same Simulation Again

```bash
./thz_sim run --config ../configs/nanoscale.json
```

**Notice**: The second run is instant! The result was cached.

### Step 3: Check Cache Status

```bash
./thz_sim cache list
```

You'll see:

```
=== Cached Results ===
Config Hash: a1b2c3d4e5f6...
  Status: COMPLETED
  Trace File: ./results/trace_a1b2c3d4_20260301_120000.txt
  Execution Time: 45.3 seconds
  Cached At: 2026-03-01 12:00:00

Total cached results: 1
```

### Step 4: Invalidate Cache

To force re-execution:

```bash
./thz_sim cache invalidate a1b2c3d4e5f6...
```

Or clear all cache:

```bash
./thz_sim cache clear
```

### Step 5: Verify Cache Cleared

```bash
./thz_sim cache list
```

You should see:

```
=== Cached Results ===
Total cached results: 0
```

### Step 6: Run Again (No Cache)

```bash
./thz_sim run --config ../configs/nanoscale.json
```

Now it will execute the simulation again (takes ~45 seconds).

**Key Takeaway**: Cache dramatically speeds up iterations when experimenting with configurations. Use `cache clear` when you want to ensure fresh results.

## Tutorial 6: Parameter Sweeps

### Step 1: Design Your Experiment

Let's investigate how packet size affects throughput.

**Hypothesis**: Larger packets should increase throughput (less overhead).

**Variables**:
- Independent: Packet size (256, 512, 1024, 1500 bytes)
- Dependent: Throughput (Mbps)
- Controlled: All other parameters (nodes, protocol, modulation, etc.)

### Step 2: Create Configurations

```bash
mkdir -p ../configs/packet_size_sweep

for size in 256 512 1024 1500; do
  cat > ../configs/packet_size_sweep/config_ps${size}.json <<EOF
{
  "nodeCount": 20,
  "packetSize": ${size},
  "interArrivalTime": 0.1,
  "protocol": "ADAPT_1",
  "modulation": "QPSK",
  "antennaType": "DIRECTIONAL",
  "simulationDuration": 10.0,
  "randomSeed": 42,
  "configuration": 1,
  "enableAnimation": false
}
EOF
done
```

### Step 3: Run Batch Experiment

```bash
./thz_sim batch --batch ../configs/packet_size_sweep/ --parallel 0 --output results/packet_size_sweep/
```

### Step 4: Analyze Results

```bash
for trace in results/packet_size_sweep/trace_*.txt; do
  ./thz_sim analyze --analyze $trace --format csv
done
```

### Step 5: Extract and Plot Data

```bash
echo "packet_size,throughput,latency_mean,pdr" > results/packet_size_results.csv

for csv in results/packet_size_sweep/trace_*_metrics.csv; do
  size=$(echo $csv | grep -oP 'ps\K\d+')
  throughput=$(grep "^throughput," $csv | cut -d',' -f2)
  latency=$(grep "^latency_mean," $csv | cut -d',' -f2)
  pdr=$(grep "^pdr," $csv | cut -d',' -f2)
  echo "$size,$throughput,$latency,$pdr" >> results/packet_size_results.csv
done

cat results/packet_size_results.csv
```

Expected output:

```
packet_size,throughput,latency_mean,pdr
256,95.3,2.1,98.2
512,118.7,2.3,98.5
1024,142.5,2.5,98.7
1500,156.2,2.8,98.9
```

### Step 6: Interpret Results

**Observations**:
- Throughput increases with packet size (95.3 → 156.2 Mbps)
- Latency slightly increases with packet size (2.1 → 2.8 ms)
- PDR remains high across all packet sizes (98.2-98.9%)

**Conclusion**: Larger packets improve throughput with minimal impact on latency. The hypothesis is confirmed.

### Step 7: Multi-Variable Sweep

Now let's sweep both packet size and protocol:

```bash
mkdir -p ../configs/multi_sweep

for size in 512 1024; do
  for protocol in ADAPT_1 ADAPT_3 CSMA CSMA_CA; do
    cat > ../configs/multi_sweep/config_ps${size}_${protocol}.json <<EOF
{
  "nodeCount": 20,
  "packetSize": ${size},
  "interArrivalTime": 0.1,
  "protocol": "${protocol}",
  "modulation": "QPSK",
  "antennaType": "DIRECTIONAL",
  "simulationDuration": 10.0,
  "randomSeed": 42,
  "configuration": 1,
  "enableAnimation": false
}
EOF
  done
done
```

Run and analyze:

```bash
./thz_sim batch --batch ../configs/multi_sweep/ --parallel 0 --output results/multi_sweep/

# Analyze all results
for trace in results/multi_sweep/trace_*.txt; do
  ./thz_sim analyze --analyze $trace --format csv
done

# Create summary
echo "packet_size,protocol,throughput,latency_mean,pdr" > results/multi_sweep_results.csv

for csv in results/multi_sweep/trace_*_metrics.csv; do
  filename=$(basename $csv)
  size=$(echo $filename | grep -oP 'ps\K\d+')
  protocol=$(echo $filename | grep -oP 'ps\d+_\K[A-Z_]+')
  throughput=$(grep "^throughput," $csv | cut -d',' -f2)
  latency=$(grep "^latency_mean," $csv | cut -d',' -f2)
  pdr=$(grep "^pdr," $csv | cut -d',' -f2)
  echo "$size,$protocol,$throughput,$latency,$pdr" >> results/multi_sweep_results.csv
done

cat results/multi_sweep_results.csv
```

**Key Takeaway**: Parameter sweeps enable systematic investigation of network performance under different conditions.

## Tutorial 7: Visualizing Networks with NetAnim

### Step 1: Enable Animation

Create a configuration with animation enabled:

```bash
cat > ../configs/with_animation.json <<EOF
{
  "nodeCount": 10,
  "packetSize": 1024,
  "interArrivalTime": 0.1,
  "protocol": "ADAPT_1",
  "modulation": "QPSK",
  "antennaType": "DIRECTIONAL",
  "simulationDuration": 5.0,
  "randomSeed": 42,
  "configuration": 1,
  "enableAnimation": true
}
EOF
```

### Step 2: Run Simulation

```bash
./thz_sim run --config ../configs/with_animation.json --output results/animation/
```

### Step 3: Check Output Files

```bash
ls results/animation/
```

You should see:
- `trace_*.txt`: Trace file
- `anim_*.xml`: NetAnim XML file

### Step 4: Open with NetAnim

If you have NetAnim installed:

```bash
netanim results/animation/anim_*.xml
```

**Note**: NetAnim is a separate tool that must be installed. See [NetAnim documentation](https://www.nsnam.org/wiki/NetAnim) for installation instructions.

### Step 5: Explore the Visualization

In NetAnim, you can:
- **View network topology**: See node positions and connections
- **Play packet animations**: Watch packets travel between nodes
- **Inspect packet details**: Click on packets to see size, delay, etc.
- **Adjust playback speed**: Slow down or speed up the animation
- **Export frames**: Save screenshots or videos

### Step 6: Interpret the Visualization

**What to look for**:
- **Node distribution**: Are clients evenly distributed around the server?
- **Packet flow**: Are packets successfully reaching the server?
- **Congestion**: Are there areas with many simultaneous transmissions?
- **Failures**: Do you see packets being dropped?

**Key Takeaway**: NetAnim provides visual insight into network behavior, helping identify issues and understand packet flow.

## Next Steps

### Congratulations!

You've completed the tutorial series and learned how to:
- ✅ Run simulations with different configurations
- ✅ Interpret simulation results and metrics
- ✅ Conduct batch experiments and parameter sweeps
- ✅ Use result caching for faster iterations
- ✅ Visualize network topology and packet flow

### Continue Learning

1. **Explore Advanced Features**:
   - Try different modulation schemes (BPSK, 8-PSK, 16-QAM, 64-QAM)
   - Experiment with different protocols (CSMA, ADAPT-1, CSMA/CA, ADAPT-3)
   - Test with different network configurations (1, 20-29)

2. **Conduct Research Experiments**:
   - Investigate protocol performance under different node densities
   - Study the impact of packet size on latency and throughput
   - Compare modulation schemes for different scenarios
   - Analyze network behavior under varying traffic loads

3. **Extend the System**:
   - Add new metrics (e.g., energy consumption, fairness)
   - Implement new protocols
   - Create custom configuration templates
   - Develop visualization scripts

4. **Read Documentation**:
   - [User Guide](USER_GUIDE.md): Comprehensive usage guide
   - [Architecture Documentation](ARCHITECTURE.md): System design and internals
   - [CLI Usage](CLI_USAGE.md): Command-line interface reference
   - [Build Instructions](BUILD.md): Detailed build instructions

### Getting Help

If you encounter issues or have questions:

1. Check the [Troubleshooting](USER_GUIDE.md#troubleshooting) section
2. Review the [FAQ](USER_GUIDE.md#faq) (if available)
3. Examine log files for detailed error messages
4. Run with `--verbose` flag for more output

### Share Your Results

Consider sharing your findings:
- Write research papers using the simulation results
- Create visualizations and plots for presentations
- Contribute improvements back to the project
- Help others by documenting your experiments

**Happy Simulating!** 🚀
