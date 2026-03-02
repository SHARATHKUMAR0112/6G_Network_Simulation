# Visualization Module Documentation

## Overview

The visualization module provides publication-quality plotting functions for 6G THz network simulation results. All plots are designed to meet academic publication standards with proper formatting, high resolution, and clear presentation.

## Features

- **Publication-Quality Output**: 300 DPI resolution, Times New Roman fonts, proper sizing
- **Multiple Plot Types**: Line plots, bar charts, scatter plots, dashboards
- **Flexible Data Input**: Supports JSON and CSV metrics files
- **Multiple Export Formats**: PNG, PDF, SVG
- **Comprehensive Metrics**: Latency, throughput, PDR, jitter, spectral efficiency

## Installation

### Prerequisites

```bash
pip install matplotlib numpy
```

### Optional Dependencies

For enhanced functionality:

```bash
pip install pandas scipy
```

## Plot Types

### 1. Latency vs Nodes

Line plot showing how latency scales with network size, including error bars for standard deviation.

**Function**: `plot_latency_vs_nodes(metrics_file, output_file, title, show_error_bars)`

**Parameters**:
- `metrics_file`: Path to JSON/CSV file with latency data
- `output_file`: Output path (PNG, PDF, or SVG)
- `title`: Plot title (optional)
- `show_error_bars`: Show standard deviation bars (default: True)

**Data Format** (JSON):
```json
[
  {
    "node_count": 10,
    "latency": {
      "mean": 2.5,
      "std_dev": 0.3
    }
  },
  ...
]
```

**Example**:
```python
import visualization as viz

viz.plot_latency_vs_nodes(
    'metrics/latency_sweep.json',
    'plots/latency_vs_nodes.png',
    title='Network Latency Scaling',
    show_error_bars=True
)
```

### 2. Throughput vs Packet Size

Line plot showing throughput variation with packet size.

**Function**: `plot_throughput_vs_packet_size(metrics_file, output_file, title)`

**Parameters**:
- `metrics_file`: Path to JSON/CSV file with throughput data
- `output_file`: Output path
- `title`: Plot title (optional)

**Data Format** (JSON):
```json
[
  {
    "packet_size": 256,
    "throughput": 125.5
  },
  ...
]
```

**Example**:
```python
viz.plot_throughput_vs_packet_size(
    'metrics/throughput_sweep.json',
    'plots/throughput_vs_size.pdf'
)
```

### 3. PDR Comparison

Bar chart comparing Packet Delivery Ratio across different protocols or configurations.

**Function**: `plot_pdr_comparison(metrics_files, labels, output_file, title)`

**Parameters**:
- `metrics_files`: List of paths to metrics files
- `labels`: List of labels for each file (e.g., protocol names)
- `output_file`: Output path
- `title`: Plot title (optional)

**Data Format** (JSON):
```json
{
  "protocol": "ADAPT-3",
  "pdr": 92.5
}
```

**Example**:
```python
viz.plot_pdr_comparison(
    ['metrics/csma.json', 'metrics/adapt1.json', 'metrics/adapt3.json'],
    ['CSMA', 'ADAPT-1', 'ADAPT-3'],
    'plots/pdr_comparison.svg',
    title='Protocol Performance Comparison'
)
```

### 4. Jitter vs Latency Correlation

Scatter plot showing correlation between jitter and latency with regression line.

**Function**: `plot_jitter_vs_latency(metrics_file, output_file, title, show_correlation)`

**Parameters**:
- `metrics_file`: Path to JSON/CSV file
- `output_file`: Output path
- `title`: Plot title (optional)
- `show_correlation`: Show correlation line (default: True)

**Data Format** (JSON):
```json
[
  {
    "latency_mean": 2.5,
    "jitter_mean": 0.38
  },
  ...
]
```

**Example**:
```python
viz.plot_jitter_vs_latency(
    'metrics/correlation_data.json',
    'plots/jitter_latency.png',
    show_correlation=True
)
```

### 5. Multi-Metric Comparison

Grouped bar chart comparing multiple metrics across configurations.

**Function**: `plot_multi_metric_comparison(metrics_files, labels, output_file, metrics, title)`

**Parameters**:
- `metrics_files`: List of paths to metrics files
- `labels`: List of labels for each file
- `output_file`: Output path
- `metrics`: List of metrics to compare (default: ['throughput', 'pdr', 'latency'])
- `title`: Plot title (optional)

**Example**:
```python
viz.plot_multi_metric_comparison(
    ['metrics/config1.json', 'metrics/config2.json'],
    ['Config 1', 'Config 2'],
    'plots/multi_metric.png',
    metrics=['throughput', 'pdr', 'latency']
)
```

### 6. Summary Dashboard

Comprehensive dashboard with multiple subplots showing all key metrics.

**Function**: `create_summary_dashboard(metrics_file, output_file, title)`

**Parameters**:
- `metrics_file`: Path to complete metrics JSON file
- `output_file`: Output path
- `title`: Dashboard title (optional)

**Data Format** (JSON):
```json
{
  "throughput": 125.5,
  "pdr": 92.3,
  "spectral_efficiency": 2.51,
  "latency": {
    "mean": 2.45,
    "std_dev": 0.52,
    "min": 1.2,
    "max": 4.8,
    "p50": 2.3,
    "p95": 3.5,
    "p99": 4.2
  },
  "jitter": {
    "mean": 0.38,
    "std_dev": 0.12
  },
  "per_node_metrics": {
    "1": {
      "node_id": 1,
      "throughput": 12.5,
      "pdr": 91.2
    },
    ...
  }
}
```

**Example**:
```python
viz.create_summary_dashboard(
    'metrics/complete_results.json',
    'plots/dashboard.png',
    title='Network Performance Dashboard'
)
```

## Publication Standards

All plots adhere to the following publication standards:

### Typography
- **Font Family**: Times New Roman (serif)
- **Label Font Size**: 12pt
- **Title Font Size**: 14pt (bold)
- **Tick Label Size**: 11pt
- **Legend Font Size**: 11pt

### Resolution
- **DPI**: 300 (suitable for print publications)
- **Format**: PNG (default), PDF (vector), SVG (web)

### Layout
- **Grid Lines**: Enabled with 30% opacity, dashed style
- **Axis Labels**: Always include units (ms, Mbps, %, etc.)
- **Legends**: Positioned automatically for best fit
- **Margins**: Tight bounding box to minimize whitespace

### Colors
- **Color Palette**: Carefully selected for print and colorblind accessibility
  - Primary: #2E86AB (blue)
  - Secondary: #F18F01 (orange)
  - Tertiary: #A23B72 (purple)
  - Quaternary: #6A994E (green)
  - Quinary: #C73E1D (red)

## Data Format Specifications

### JSON Format

The visualization module accepts JSON files with the following structures:

**Single Result**:
```json
{
  "throughput": 125.5,
  "pdr": 92.3,
  "latency": {
    "mean": 2.45,
    "std_dev": 0.52,
    "min": 1.2,
    "max": 4.8,
    "p50": 2.3,
    "p95": 3.5,
    "p99": 4.2
  },
  "jitter": {
    "mean": 0.38,
    "std_dev": 0.12
  }
}
```

**Multiple Results** (for parameter sweeps):
```json
[
  {
    "node_count": 10,
    "packet_size": 256,
    "throughput": 120.0,
    "pdr": 90.5,
    "latency": { "mean": 2.3, "std_dev": 0.4 }
  },
  {
    "node_count": 20,
    "packet_size": 256,
    "throughput": 110.0,
    "pdr": 88.2,
    "latency": { "mean": 2.8, "std_dev": 0.5 }
  }
]
```

### CSV Format

CSV files should have headers matching the metric names:

```csv
node_count,packet_size,throughput,pdr,latency_mean,latency_std_dev
10,256,120.0,90.5,2.3,0.4
20,256,110.0,88.2,2.8,0.5
```

## Integration with Simulation

### Complete Workflow

```python
import thz_sim
import visualization as viz

# 1. Run simulation
config = thz_sim.SimulationConfig.create_nanoscale()
executor = thz_sim.SimulationExecutor()
result = executor.execute(config)

# 2. Parse trace file (using TraceParser)
# trace_data = parse_trace_file(result.trace_file_path)

# 3. Calculate metrics
# metrics = calculate_all_metrics(trace_data)

# 4. Export metrics to JSON
# with open('metrics.json', 'w') as f:
#     json.dump(metrics, f)

# 5. Generate visualizations
viz.create_summary_dashboard('metrics.json', 'dashboard.png')
```

### Parameter Sweep Workflow

```python
import thz_sim
import visualization as viz
import json

# Run parameter sweep
results = []
for node_count in [5, 10, 15, 20, 25]:
    config = thz_sim.SimulationConfig.create_nanoscale()
    config.set_node_count(node_count)
    
    result = executor.execute(config)
    # Calculate and store metrics
    results.append({
        'node_count': node_count,
        'latency': calculate_latency(result.trace_file_path),
        'throughput': calculate_throughput(result.trace_file_path)
    })

# Save results
with open('sweep_results.json', 'w') as f:
    json.dump(results, f)

# Visualize
viz.plot_latency_vs_nodes('sweep_results.json', 'latency_sweep.png')
```

## Example Scripts

The `examples/` directory contains complete example scripts:

### visualization_demo.py

Demonstrates all plot types with sample data. Creates sample metrics files and generates all plot types.

**Usage**:
```bash
cd python/examples
python3 visualization_demo.py

# Clean up after demo
python3 visualization_demo.py --cleanup
```

### simulation_and_visualization.py

Complete workflow example showing simulation execution and visualization.

**Usage**:
```bash
cd python/examples
python3 simulation_and_visualization.py
```

## Customization

### Custom Colors

```python
import matplotlib.pyplot as plt

# Before calling visualization functions
plt.rcParams['axes.prop_cycle'] = plt.cycler(color=['#FF0000', '#00FF00', '#0000FF'])
```

### Custom Font

```python
import matplotlib

# Use different font
matplotlib.rcParams['font.family'] = 'sans-serif'
matplotlib.rcParams['font.sans-serif'] = ['Arial']
```

### Custom DPI

```python
import matplotlib

# Higher resolution for posters
matplotlib.rcParams['figure.dpi'] = 600
matplotlib.rcParams['savefig.dpi'] = 600
```

## Troubleshooting

### Font Not Found

If Times New Roman is not available:

```python
import matplotlib

# Use alternative serif font
matplotlib.rcParams['font.serif'] = ['DejaVu Serif', 'Times New Roman']
```

### Memory Issues with Large Datasets

For very large datasets, consider:

1. Downsampling data before plotting
2. Using lower DPI for preview plots
3. Plotting subsets of data

### Import Errors

Ensure matplotlib and numpy are installed:

```bash
pip install matplotlib numpy
```

## Best Practices

1. **Always include units** in axis labels
2. **Use descriptive titles** that explain what is being shown
3. **Choose appropriate plot types** for your data
4. **Export to PDF** for publications (vector graphics)
5. **Use PNG** for presentations and web
6. **Include error bars** when showing statistical data
7. **Label all series** in multi-line plots
8. **Keep plots simple** - avoid cluttering with too much information

## License

Same license as the main 6G THz simulation project.
