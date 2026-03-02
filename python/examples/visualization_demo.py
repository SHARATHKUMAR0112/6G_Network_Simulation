#!/usr/bin/env python3
"""
Visualization demonstration script.

This script demonstrates all visualization functions with sample data.
"""

import sys
import os
import json
import numpy as np

# Add parent directory to path to import visualization module
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import visualization as viz

def create_sample_data():
    """Create sample metrics data for demonstration."""
    
    # Create output directory
    os.makedirs('sample_data', exist_ok=True)
    os.makedirs('plots', exist_ok=True)
    
    # Sample 1: Latency vs nodes (multiple configurations)
    latency_vs_nodes = []
    for nodes in [5, 10, 15, 20, 25, 30]:
        latency_vs_nodes.append({
            'node_count': nodes,
            'latency': {
                'mean': 1.5 + 0.1 * nodes + np.random.normal(0, 0.2),
                'std_dev': 0.3 + 0.02 * nodes,
                'min': 1.0,
                'max': 3.0 + 0.2 * nodes,
                'p50': 1.4 + 0.1 * nodes,
                'p95': 2.0 + 0.15 * nodes,
                'p99': 2.5 + 0.18 * nodes
            }
        })
    
    with open('sample_data/latency_vs_nodes.json', 'w') as f:
        json.dump(latency_vs_nodes, f, indent=2)
    
    # Sample 2: Throughput vs packet size
    throughput_vs_size = []
    for size in [64, 128, 256, 512, 1024, 1500]:
        throughput_vs_size.append({
            'packet_size': size,
            'throughput': 50 + 0.05 * size + np.random.normal(0, 5)
        })
    
    with open('sample_data/throughput_vs_size.json', 'w') as f:
        json.dump(throughput_vs_size, f, indent=2)
    
    # Sample 3: PDR comparison (different protocols)
    protocols = ['CSMA', 'ADAPT-1', 'CSMA/CA', 'ADAPT-3']
    for i, protocol in enumerate(protocols):
        pdr_data = {
            'protocol': protocol,
            'pdr': 85 + i * 3 + np.random.normal(0, 2)
        }
        with open(f'sample_data/pdr_{protocol.lower().replace("/", "_")}.json', 'w') as f:
            json.dump(pdr_data, f, indent=2)
    
    # Sample 4: Jitter vs latency correlation
    jitter_latency = []
    for i in range(20):
        latency = 1.0 + i * 0.2 + np.random.normal(0, 0.1)
        jitter = 0.3 + 0.15 * latency + np.random.normal(0, 0.05)
        jitter_latency.append({
            'latency_mean': latency,
            'jitter_mean': jitter
        })
    
    with open('sample_data/jitter_latency.json', 'w') as f:
        json.dump(jitter_latency, f, indent=2)
    
    # Sample 5: Complete metrics for dashboard
    complete_metrics = {
        'throughput': 125.5,
        'spectral_efficiency': 2.51,
        'pdr': 92.3,
        'qos': 0.85,
        'latency': {
            'mean': 2.45,
            'std_dev': 0.52,
            'min': 1.2,
            'max': 4.8,
            'p50': 2.3,
            'p95': 3.5,
            'p99': 4.2
        },
        'jitter': {
            'mean': 0.38,
            'std_dev': 0.12
        },
        'per_node_metrics': {
            str(i): {
                'node_id': i,
                'throughput': 10 + i * 2 + np.random.normal(0, 1),
                'pdr': 90 + np.random.normal(0, 3)
            } for i in range(1, 11)
        }
    }
    
    with open('sample_data/complete_metrics.json', 'w') as f:
        json.dump(complete_metrics, f, indent=2)
    
    print("Sample data created in 'sample_data/' directory")


def demonstrate_plots():
    """Demonstrate all visualization functions."""
    
    print("\n=== THz Simulation Visualization Demo ===\n")
    
    # 1. Latency vs Nodes
    print("1. Creating latency vs nodes plot...")
    try:
        viz.plot_latency_vs_nodes(
            'sample_data/latency_vs_nodes.json',
            'plots/latency_vs_nodes.png',
            title='Network Latency vs Number of Nodes',
            show_error_bars=True
        )
        print("   ✓ Created plots/latency_vs_nodes.png")
    except Exception as e:
        print(f"   ✗ Error: {e}")
    
    # 2. Throughput vs Packet Size
    print("\n2. Creating throughput vs packet size plot...")
    try:
        viz.plot_throughput_vs_packet_size(
            'sample_data/throughput_vs_size.json',
            'plots/throughput_vs_size.pdf',
            title='Network Throughput vs Packet Size'
        )
        print("   ✓ Created plots/throughput_vs_size.pdf")
    except Exception as e:
        print(f"   ✗ Error: {e}")
    
    # 3. PDR Comparison
    print("\n3. Creating PDR comparison plot...")
    try:
        pdr_files = [
            'sample_data/pdr_csma.json',
            'sample_data/pdr_adapt-1.json',
            'sample_data/pdr_csma_ca.json',
            'sample_data/pdr_adapt-3.json'
        ]
        labels = ['CSMA', 'ADAPT-1', 'CSMA/CA', 'ADAPT-3']
        
        viz.plot_pdr_comparison(
            pdr_files,
            labels,
            'plots/pdr_comparison.svg',
            title='Packet Delivery Ratio: Protocol Comparison'
        )
        print("   ✓ Created plots/pdr_comparison.svg")
    except Exception as e:
        print(f"   ✗ Error: {e}")
    
    # 4. Jitter vs Latency
    print("\n4. Creating jitter vs latency correlation plot...")
    try:
        viz.plot_jitter_vs_latency(
            'sample_data/jitter_latency.json',
            'plots/jitter_latency.png',
            title='Jitter-Latency Correlation Analysis',
            show_correlation=True
        )
        print("   ✓ Created plots/jitter_latency.png")
    except Exception as e:
        print(f"   ✗ Error: {e}")
    
    # 5. Multi-metric Comparison
    print("\n5. Creating multi-metric comparison plot...")
    try:
        viz.plot_multi_metric_comparison(
            pdr_files,
            labels,
            'plots/multi_metric_comparison.png',
            metrics=['throughput', 'pdr'],
            title='Multi-Metric Protocol Comparison'
        )
        print("   ✓ Created plots/multi_metric_comparison.png")
    except Exception as e:
        print(f"   ✗ Error: {e}")
    
    # 6. Summary Dashboard
    print("\n6. Creating summary dashboard...")
    try:
        viz.create_summary_dashboard(
            'sample_data/complete_metrics.json',
            'plots/dashboard.png',
            title='6G THz Network Performance Dashboard'
        )
        print("   ✓ Created plots/dashboard.png")
    except Exception as e:
        print(f"   ✗ Error: {e}")
    
    print("\n=== All plots created in 'plots/' directory ===")
    print("\nSupported output formats:")
    print("  - PNG: High-quality raster images (default)")
    print("  - PDF: Vector graphics for publications")
    print("  - SVG: Scalable vector graphics for web")
    print("\nAll plots use:")
    print("  - Times New Roman font (12pt+ labels, 14pt titles)")
    print("  - 300 DPI resolution")
    print("  - Grid lines for readability")
    print("  - Proper axis labels with units")
    print("  - Legends for multiple series")


def cleanup():
    """Clean up sample data and plots."""
    import shutil
    
    print("\nCleaning up sample data and plots...")
    for directory in ['sample_data', 'plots']:
        if os.path.exists(directory):
            shutil.rmtree(directory)
            print(f"  Removed {directory}/")


if __name__ == "__main__":
    import argparse
    
    parser = argparse.ArgumentParser(description='THz Simulation Visualization Demo')
    parser.add_argument('--cleanup', action='store_true',
                       help='Clean up sample data and plots after demo')
    args = parser.parse_args()
    
    # Create sample data
    create_sample_data()
    
    # Demonstrate all plots
    demonstrate_plots()
    
    # Cleanup if requested
    if args.cleanup:
        cleanup()
    else:
        print("\nTo clean up sample data and plots, run:")
        print("  python visualization_demo.py --cleanup")
