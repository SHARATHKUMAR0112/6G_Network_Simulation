#!/usr/bin/env python3
"""
Complete workflow example: Simulation execution and visualization.

This script demonstrates the complete workflow:
1. Create simulation configurations
2. Execute simulations (if ns-3 available)
3. Parse trace files
4. Calculate metrics
5. Generate visualizations
"""

import sys
import os
import json

# Add parent directory to path
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

try:
    import thz_sim
    HAS_THZ_SIM = True
except ImportError:
    HAS_THZ_SIM = False
    print("Warning: thz_sim module not available. Using mock data instead.")

import visualization as viz


def run_parameter_sweep():
    """
    Run a parameter sweep varying node count and generate comparison plots.
    """
    print("=== Parameter Sweep: Node Count ===\n")
    
    if not HAS_THZ_SIM:
        print("Simulation module not available. Using mock data.")
        create_mock_sweep_data()
        return
    
    # Create configurations with different node counts
    node_counts = [5, 10, 15, 20, 25]
    results = []
    
    print("Running simulations...")
    executor = thz_sim.SimulationExecutor()
    executor.set_output_directory("./results")
    
    for node_count in node_counts:
        print(f"\n  Simulating with {node_count} nodes...")
        
        # Create configuration
        config = thz_sim.SimulationConfig.create_nanoscale()
        config.set_node_count(node_count)
        config.set_random_seed(42)  # Fixed seed for reproducibility
        
        try:
            # Execute simulation
            result = executor.execute(config)
            
            if result.status == thz_sim.ExecutionStatus.COMPLETED:
                print(f"    ✓ Completed in {result.execution_time:.2f}s")
                
                # Parse trace file and calculate metrics
                # (In real implementation, you would parse the trace file here)
                # For now, store the result
                results.append({
                    'node_count': node_count,
                    'trace_file': result.trace_file_path,
                    'execution_time': result.execution_time
                })
            else:
                print(f"    ✗ Failed: {result.error_message}")
        
        except Exception as e:
            print(f"    ✗ Error: {e}")
    
    print(f"\nCompleted {len(results)} simulations")
    
    # Save results
    with open('sweep_results.json', 'w') as f:
        json.dump(results, f, indent=2)
    
    print("Results saved to sweep_results.json")


def create_mock_sweep_data():
    """Create mock data for demonstration when simulation is not available."""
    import numpy as np
    
    os.makedirs('mock_results', exist_ok=True)
    
    # Generate mock metrics for different node counts
    sweep_data = []
    for node_count in [5, 10, 15, 20, 25]:
        metrics = {
            'node_count': node_count,
            'throughput': 100 - node_count * 2 + np.random.normal(0, 5),
            'pdr': 95 - node_count * 0.5 + np.random.normal(0, 2),
            'latency': {
                'mean': 1.5 + node_count * 0.1 + np.random.normal(0, 0.2),
                'std_dev': 0.3 + node_count * 0.02,
                'min': 1.0,
                'max': 3.0 + node_count * 0.2,
                'p50': 1.4 + node_count * 0.1,
                'p95': 2.0 + node_count * 0.15,
                'p99': 2.5 + node_count * 0.18
            },
            'jitter': {
                'mean': 0.3 + node_count * 0.02,
                'std_dev': 0.1
            }
        }
        sweep_data.append(metrics)
    
    with open('mock_results/sweep_metrics.json', 'w') as f:
        json.dump(sweep_data, f, indent=2)
    
    print("Mock sweep data created in mock_results/")


def visualize_sweep_results():
    """Generate visualizations from sweep results."""
    print("\n=== Generating Visualizations ===\n")
    
    os.makedirs('plots', exist_ok=True)
    
    # Determine data source
    if os.path.exists('mock_results/sweep_metrics.json'):
        data_file = 'mock_results/sweep_metrics.json'
        print("Using mock data for visualization")
    else:
        print("No sweep data available")
        return
    
    # 1. Latency vs Nodes
    print("1. Creating latency vs nodes plot...")
    try:
        viz.plot_latency_vs_nodes(
            data_file,
            'plots/sweep_latency.png',
            title='Latency Scaling with Network Size'
        )
        print("   ✓ Created plots/sweep_latency.png")
    except Exception as e:
        print(f"   ✗ Error: {e}")
    
    # 2. Throughput vs Nodes (using CSV export)
    print("\n2. Creating throughput vs nodes plot...")
    try:
        # Convert JSON to format suitable for throughput plot
        # (In real implementation, you would have proper data structure)
        print("   (Skipped - requires proper data structure)")
    except Exception as e:
        print(f"   ✗ Error: {e}")
    
    print("\n=== Visualization complete ===")


def compare_protocols():
    """Compare different MAC protocols."""
    print("\n=== Protocol Comparison ===\n")
    
    if not HAS_THZ_SIM:
        print("Simulation module not available. Creating mock comparison data.")
        create_mock_protocol_comparison()
        return
    
    protocols = [
        (thz_sim.MACProtocol.CSMA, "CSMA"),
        (thz_sim.MACProtocol.ADAPT_1, "ADAPT-1"),
        (thz_sim.MACProtocol.CSMA_CA, "CSMA/CA"),
        (thz_sim.MACProtocol.ADAPT_3, "ADAPT-3")
    ]
    
    print("Running protocol comparison simulations...")
    executor = thz_sim.SimulationExecutor()
    
    for protocol, name in protocols:
        print(f"\n  Testing {name}...")
        
        config = thz_sim.SimulationConfig.create_nanoscale()
        config.set_protocol(protocol)
        config.set_random_seed(42)
        
        try:
            result = executor.execute(config)
            if result.status == thz_sim.ExecutionStatus.COMPLETED:
                print(f"    ✓ Completed")
            else:
                print(f"    ✗ Failed")
        except Exception as e:
            print(f"    ✗ Error: {e}")


def create_mock_protocol_comparison():
    """Create mock protocol comparison data."""
    import numpy as np
    
    os.makedirs('mock_results', exist_ok=True)
    
    protocols = ['CSMA', 'ADAPT-1', 'CSMA/CA', 'ADAPT-3']
    base_pdrs = [85, 88, 90, 93]
    
    for protocol, base_pdr in zip(protocols, base_pdrs):
        metrics = {
            'protocol': protocol,
            'pdr': base_pdr + np.random.normal(0, 2),
            'throughput': 80 + np.random.normal(0, 10),
            'latency': {
                'mean': 2.0 + np.random.normal(0, 0.3)
            }
        }
        
        filename = f'mock_results/protocol_{protocol.lower().replace("/", "_")}.json'
        with open(filename, 'w') as f:
            json.dump(metrics, f, indent=2)
    
    print("Mock protocol comparison data created")
    
    # Create comparison plot
    print("\nCreating protocol comparison plot...")
    try:
        pdr_files = [f'mock_results/protocol_{p.lower().replace("/", "_")}.json' 
                     for p in protocols]
        
        viz.plot_pdr_comparison(
            pdr_files,
            protocols,
            'plots/protocol_comparison.png',
            title='MAC Protocol Performance Comparison'
        )
        print("✓ Created plots/protocol_comparison.png")
    except Exception as e:
        print(f"✗ Error: {e}")


def main():
    """Main workflow."""
    print("=" * 60)
    print("THz Simulation: Complete Workflow Example")
    print("=" * 60)
    
    # Check if simulation module is available
    if HAS_THZ_SIM:
        print("\n✓ thz_sim module available")
        print("  Simulation execution enabled")
    else:
        print("\n✗ thz_sim module not available")
        print("  Using mock data for demonstration")
    
    # Run parameter sweep
    run_parameter_sweep()
    
    # Visualize results
    visualize_sweep_results()
    
    # Compare protocols
    compare_protocols()
    
    print("\n" + "=" * 60)
    print("Workflow complete!")
    print("=" * 60)
    print("\nGenerated files:")
    print("  - plots/: Visualization outputs")
    if not HAS_THZ_SIM:
        print("  - mock_results/: Mock simulation data")
    print("\nTo run with actual simulations:")
    print("  1. Build the project with Python bindings enabled")
    print("  2. Ensure ns-3 and THz module are installed")
    print("  3. Add build directory to PYTHONPATH")
    print("  4. Run this script again")


if __name__ == "__main__":
    main()
