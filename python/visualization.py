#!/usr/bin/env python3
"""
Visualization module for 6G THz Network Simulation.

This module provides publication-quality plotting functions for network
performance metrics including latency, throughput, PDR, and jitter analysis.

All plots use:
- Times New Roman font (12pt+ for labels, 14pt for titles)
- 300 DPI resolution
- Grid lines for readability
- Axis labels with units
- Legends for multiple series
- Support for PNG, PDF, and SVG export formats
"""

import json
import csv
import matplotlib.pyplot as plt
import matplotlib
import numpy as np
from typing import List, Dict, Tuple, Optional
from pathlib import Path

# Configure matplotlib for publication-quality output
matplotlib.rcParams['font.family'] = 'serif'
matplotlib.rcParams['font.serif'] = ['Times New Roman']
matplotlib.rcParams['font.size'] = 12
matplotlib.rcParams['axes.labelsize'] = 12
matplotlib.rcParams['axes.titlesize'] = 14
matplotlib.rcParams['xtick.labelsize'] = 11
matplotlib.rcParams['ytick.labelsize'] = 11
matplotlib.rcParams['legend.fontsize'] = 11
matplotlib.rcParams['figure.dpi'] = 300
matplotlib.rcParams['savefig.dpi'] = 300
matplotlib.rcParams['savefig.bbox'] = 'tight'


def load_metrics_json(filepath: str) -> Dict:
    """
    Load metrics from JSON file.
    
    Args:
        filepath: Path to JSON metrics file
        
    Returns:
        Dictionary containing metrics data
        
    Raises:
        FileNotFoundError: If file doesn't exist
        json.JSONDecodeError: If file is not valid JSON
    """
    with open(filepath, 'r') as f:
        return json.load(f)


def load_metrics_csv(filepath: str) -> List[Dict]:
    """
    Load metrics from CSV file.
    
    Args:
        filepath: Path to CSV metrics file
        
    Returns:
        List of dictionaries containing metrics data
        
    Raises:
        FileNotFoundError: If file doesn't exist
    """
    metrics = []
    with open(filepath, 'r') as f:
        reader = csv.DictReader(f)
        for row in reader:
            # Convert numeric fields
            for key in row:
                try:
                    row[key] = float(row[key])
                except (ValueError, TypeError):
                    pass
            metrics.append(row)
    return metrics


def plot_latency_vs_nodes(metrics_file: str, output_file: str,
                          title: str = "Latency vs Number of Nodes",
                          show_error_bars: bool = True) -> None:
    """
    Generate line plot of latency vs number of nodes with error bars.
    
    Args:
        metrics_file: Path to metrics file (JSON or CSV)
        output_file: Path to output plot file (PNG, PDF, or SVG)
        title: Plot title
        show_error_bars: Whether to show error bars (std dev)
    """
    # Load data
    if metrics_file.endswith('.json'):
        data = load_metrics_json(metrics_file)
        # Assume data is a list of results with different node counts
        if isinstance(data, list):
            node_counts = [d.get('node_count', 0) for d in data]
            mean_latencies = [d.get('latency', {}).get('mean', 0) for d in data]
            std_latencies = [d.get('latency', {}).get('std_dev', 0) for d in data]
        else:
            # Single result - extract per-node data
            per_node = data.get('per_node_metrics', {})
            node_counts = list(per_node.keys())
            mean_latencies = [per_node[n].get('latency', {}).get('mean', 0) for n in node_counts]
            std_latencies = [per_node[n].get('latency', {}).get('std_dev', 0) for n in node_counts]
    else:
        data = load_metrics_csv(metrics_file)
        node_counts = [d.get('node_count', 0) for d in data]
        mean_latencies = [d.get('latency_mean', 0) for d in data]
        std_latencies = [d.get('latency_std_dev', 0) for d in data]
    
    # Create plot
    fig, ax = plt.subplots(figsize=(8, 6))
    
    if show_error_bars and std_latencies:
        ax.errorbar(node_counts, mean_latencies, yerr=std_latencies,
                   marker='o', linestyle='-', linewidth=2, markersize=8,
                   capsize=5, capthick=2, label='Mean ± Std Dev')
    else:
        ax.plot(node_counts, mean_latencies, marker='o', linestyle='-',
               linewidth=2, markersize=8, label='Mean Latency')
    
    ax.set_xlabel('Number of Nodes', fontsize=12)
    ax.set_ylabel('Latency (ms)', fontsize=12)
    ax.set_title(title, fontsize=14, fontweight='bold')
    ax.grid(True, alpha=0.3, linestyle='--')
    ax.legend()
    
    # Save plot
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    plt.close()
    print(f"Saved plot to {output_file}")


def plot_throughput_vs_packet_size(metrics_file: str, output_file: str,
                                   title: str = "Throughput vs Packet Size") -> None:
    """
    Generate line plot of throughput vs packet size.
    
    Args:
        metrics_file: Path to metrics file (JSON or CSV)
        output_file: Path to output plot file (PNG, PDF, or SVG)
        title: Plot title
    """
    # Load data
    if metrics_file.endswith('.json'):
        data = load_metrics_json(metrics_file)
        if isinstance(data, list):
            packet_sizes = [d.get('packet_size', 0) for d in data]
            throughputs = [d.get('throughput', 0) for d in data]
        else:
            # Single result - cannot plot vs packet size
            raise ValueError("Single result JSON cannot be plotted vs packet size")
    else:
        data = load_metrics_csv(metrics_file)
        packet_sizes = [d.get('packet_size', 0) for d in data]
        throughputs = [d.get('throughput', 0) for d in data]
    
    # Create plot
    fig, ax = plt.subplots(figsize=(8, 6))
    
    ax.plot(packet_sizes, throughputs, marker='s', linestyle='-',
           linewidth=2, markersize=8, color='#2E86AB', label='Throughput')
    
    ax.set_xlabel('Packet Size (bytes)', fontsize=12)
    ax.set_ylabel('Throughput (Mbps)', fontsize=12)
    ax.set_title(title, fontsize=14, fontweight='bold')
    ax.grid(True, alpha=0.3, linestyle='--')
    ax.legend()
    
    # Save plot
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    plt.close()
    print(f"Saved plot to {output_file}")


def plot_pdr_comparison(metrics_files: List[str], labels: List[str],
                       output_file: str,
                       title: str = "Packet Delivery Ratio Comparison") -> None:
    """
    Generate bar chart comparing PDR across different protocols/configurations.
    
    Args:
        metrics_files: List of paths to metrics files
        labels: List of labels for each metrics file (e.g., protocol names)
        output_file: Path to output plot file (PNG, PDF, or SVG)
        title: Plot title
    """
    if len(metrics_files) != len(labels):
        raise ValueError("Number of metrics files must match number of labels")
    
    # Load data
    pdrs = []
    for filepath in metrics_files:
        if filepath.endswith('.json'):
            data = load_metrics_json(filepath)
            if isinstance(data, list):
                pdr = data[0].get('pdr', 0) if data else 0
            else:
                pdr = data.get('pdr', 0)
        else:
            data = load_metrics_csv(filepath)
            pdr = data[0].get('pdr', 0) if data else 0
        pdrs.append(pdr)
    
    # Create plot
    fig, ax = plt.subplots(figsize=(10, 6))
    
    x_pos = np.arange(len(labels))
    colors = ['#A23B72', '#F18F01', '#C73E1D', '#2E86AB', '#6A994E']
    
    bars = ax.bar(x_pos, pdrs, color=colors[:len(labels)], alpha=0.8, edgecolor='black')
    
    # Add value labels on bars
    for i, (bar, pdr) in enumerate(zip(bars, pdrs)):
        height = bar.get_height()
        ax.text(bar.get_x() + bar.get_width()/2., height,
               f'{pdr:.1f}%', ha='center', va='bottom', fontsize=11)
    
    ax.set_xlabel('Protocol / Configuration', fontsize=12)
    ax.set_ylabel('Packet Delivery Ratio (%)', fontsize=12)
    ax.set_title(title, fontsize=14, fontweight='bold')
    ax.set_xticks(x_pos)
    ax.set_xticklabels(labels, rotation=15, ha='right')
    ax.set_ylim(0, 105)  # PDR is 0-100%, add 5% margin
    ax.grid(True, alpha=0.3, linestyle='--', axis='y')
    
    # Save plot
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    plt.close()
    print(f"Saved plot to {output_file}")


def plot_jitter_vs_latency(metrics_file: str, output_file: str,
                           title: str = "Jitter vs Latency Correlation",
                           show_correlation: bool = True) -> None:
    """
    Generate scatter plot of jitter vs latency with correlation line.
    
    Args:
        metrics_file: Path to metrics file (JSON or CSV)
        output_file: Path to output plot file (PNG, PDF, or SVG)
        title: Plot title
        show_correlation: Whether to show correlation line
    """
    # Load data
    if metrics_file.endswith('.json'):
        data = load_metrics_json(metrics_file)
        if isinstance(data, list):
            latencies = [d.get('latency', {}).get('mean', 0) for d in data]
            jitters = [d.get('jitter', {}).get('mean', 0) for d in data]
        else:
            # Extract per-node data
            per_node = data.get('per_node_metrics', {})
            latencies = [per_node[n].get('latency', {}).get('mean', 0) for n in per_node]
            jitters = [per_node[n].get('jitter', {}).get('mean', 0) for n in per_node]
    else:
        data = load_metrics_csv(metrics_file)
        latencies = [d.get('latency_mean', 0) for d in data]
        jitters = [d.get('jitter_mean', 0) for d in data]
    
    # Create plot
    fig, ax = plt.subplots(figsize=(8, 6))
    
    # Scatter plot
    ax.scatter(latencies, jitters, s=100, alpha=0.6, color='#2E86AB',
              edgecolors='black', linewidth=1, label='Data Points')
    
    # Add correlation line if requested
    if show_correlation and len(latencies) > 1:
        # Calculate linear regression
        coeffs = np.polyfit(latencies, jitters, 1)
        poly = np.poly1d(coeffs)
        x_line = np.linspace(min(latencies), max(latencies), 100)
        y_line = poly(x_line)
        
        # Calculate correlation coefficient
        correlation = np.corrcoef(latencies, jitters)[0, 1]
        
        ax.plot(x_line, y_line, 'r--', linewidth=2,
               label=f'Correlation (r={correlation:.3f})')
    
    ax.set_xlabel('Mean Latency (ms)', fontsize=12)
    ax.set_ylabel('Mean Jitter (ms)', fontsize=12)
    ax.set_title(title, fontsize=14, fontweight='bold')
    ax.grid(True, alpha=0.3, linestyle='--')
    ax.legend()
    
    # Save plot
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    plt.close()
    print(f"Saved plot to {output_file}")


def plot_multi_metric_comparison(metrics_files: List[str], labels: List[str],
                                 output_file: str,
                                 metrics: List[str] = ['throughput', 'pdr', 'latency'],
                                 title: str = "Multi-Metric Comparison") -> None:
    """
    Generate grouped bar chart comparing multiple metrics across configurations.
    
    Args:
        metrics_files: List of paths to metrics files
        labels: List of labels for each metrics file
        output_file: Path to output plot file (PNG, PDF, or SVG)
        metrics: List of metrics to compare (e.g., ['throughput', 'pdr', 'latency'])
        title: Plot title
    """
    if len(metrics_files) != len(labels):
        raise ValueError("Number of metrics files must match number of labels")
    
    # Load data
    data_by_metric = {metric: [] for metric in metrics}
    
    for filepath in metrics_files:
        if filepath.endswith('.json'):
            data = load_metrics_json(filepath)
            if isinstance(data, list):
                data = data[0] if data else {}
        else:
            csv_data = load_metrics_csv(filepath)
            data = csv_data[0] if csv_data else {}
        
        for metric in metrics:
            if metric == 'latency':
                value = data.get('latency', {}).get('mean', 0)
            elif metric == 'jitter':
                value = data.get('jitter', {}).get('mean', 0)
            else:
                value = data.get(metric, 0)
            data_by_metric[metric].append(value)
    
    # Normalize data for comparison (0-100 scale)
    normalized_data = {}
    for metric, values in data_by_metric.items():
        max_val = max(values) if values else 1
        if metric in ['latency', 'jitter']:
            # Lower is better - invert
            normalized_data[metric] = [100 * (1 - v/max_val) for v in values]
        else:
            # Higher is better
            normalized_data[metric] = [100 * v/max_val for v in values]
    
    # Create plot
    fig, ax = plt.subplots(figsize=(12, 6))
    
    x = np.arange(len(labels))
    width = 0.8 / len(metrics)
    colors = ['#A23B72', '#F18F01', '#2E86AB', '#6A994E', '#C73E1D']
    
    for i, metric in enumerate(metrics):
        offset = (i - len(metrics)/2 + 0.5) * width
        ax.bar(x + offset, normalized_data[metric], width,
              label=metric.capitalize(), color=colors[i % len(colors)],
              alpha=0.8, edgecolor='black')
    
    ax.set_xlabel('Configuration', fontsize=12)
    ax.set_ylabel('Normalized Score (0-100)', fontsize=12)
    ax.set_title(title, fontsize=14, fontweight='bold')
    ax.set_xticks(x)
    ax.set_xticklabels(labels, rotation=15, ha='right')
    ax.legend()
    ax.grid(True, alpha=0.3, linestyle='--', axis='y')
    
    # Save plot
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    plt.close()
    print(f"Saved plot to {output_file}")


def create_summary_dashboard(metrics_file: str, output_file: str,
                             title: str = "Network Performance Dashboard") -> None:
    """
    Create a comprehensive dashboard with multiple subplots showing key metrics.
    
    Args:
        metrics_file: Path to metrics file (JSON or CSV)
        output_file: Path to output plot file (PNG, PDF, or SVG)
        title: Dashboard title
    """
    # Load data
    if metrics_file.endswith('.json'):
        data = load_metrics_json(metrics_file)
    else:
        csv_data = load_metrics_csv(metrics_file)
        data = csv_data[0] if csv_data else {}
    
    # Create figure with subplots
    fig = plt.figure(figsize=(14, 10))
    fig.suptitle(title, fontsize=16, fontweight='bold')
    
    # Subplot 1: Key metrics summary (bar chart)
    ax1 = plt.subplot(2, 2, 1)
    metrics_names = ['Throughput\n(Mbps)', 'PDR\n(%)', 'Spectral Eff.\n(bits/s/Hz)']
    metrics_values = [
        data.get('throughput', 0),
        data.get('pdr', 0),
        data.get('spectral_efficiency', 0)
    ]
    ax1.bar(metrics_names, metrics_values, color=['#2E86AB', '#F18F01', '#6A994E'],
           alpha=0.8, edgecolor='black')
    ax1.set_title('Key Performance Metrics', fontweight='bold')
    ax1.grid(True, alpha=0.3, linestyle='--', axis='y')
    
    # Subplot 2: Latency distribution (box plot style)
    ax2 = plt.subplot(2, 2, 2)
    latency = data.get('latency', {})
    lat_data = [latency.get('min', 0), latency.get('p50', 0),
                latency.get('mean', 0), latency.get('p95', 0),
                latency.get('max', 0)]
    lat_labels = ['Min', 'P50', 'Mean', 'P95', 'Max']
    ax2.bar(lat_labels, lat_data, color='#A23B72', alpha=0.8, edgecolor='black')
    ax2.set_title('Latency Distribution (ms)', fontweight='bold')
    ax2.set_ylabel('Latency (ms)')
    ax2.grid(True, alpha=0.3, linestyle='--', axis='y')
    
    # Subplot 3: Per-node throughput (if available)
    ax3 = plt.subplot(2, 2, 3)
    per_node = data.get('per_node_metrics', {})
    if per_node:
        node_ids = list(per_node.keys())[:10]  # Limit to 10 nodes
        node_throughputs = [per_node[nid].get('throughput', 0) for nid in node_ids]
        ax3.bar(range(len(node_ids)), node_throughputs, color='#2E86AB',
               alpha=0.8, edgecolor='black')
        ax3.set_xlabel('Node ID')
        ax3.set_ylabel('Throughput (Mbps)')
        ax3.set_title('Per-Node Throughput', fontweight='bold')
        ax3.set_xticks(range(len(node_ids)))
        ax3.set_xticklabels(node_ids)
    else:
        ax3.text(0.5, 0.5, 'No per-node data available',
                ha='center', va='center', transform=ax3.transAxes)
        ax3.set_title('Per-Node Throughput', fontweight='bold')
    ax3.grid(True, alpha=0.3, linestyle='--', axis='y')
    
    # Subplot 4: Jitter statistics
    ax4 = plt.subplot(2, 2, 4)
    jitter = data.get('jitter', {})
    jitter_mean = jitter.get('mean', 0)
    jitter_std = jitter.get('std_dev', 0)
    ax4.bar(['Mean', 'Std Dev'], [jitter_mean, jitter_std],
           color=['#F18F01', '#C73E1D'], alpha=0.8, edgecolor='black')
    ax4.set_title('Jitter Statistics (ms)', fontweight='bold')
    ax4.set_ylabel('Jitter (ms)')
    ax4.grid(True, alpha=0.3, linestyle='--', axis='y')
    
    plt.tight_layout()
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    plt.close()
    print(f"Saved dashboard to {output_file}")


if __name__ == "__main__":
    print("THz Simulation Visualization Module")
    print("This module provides functions for creating publication-quality plots.")
    print("Import this module in your Python scripts to use the visualization functions.")
