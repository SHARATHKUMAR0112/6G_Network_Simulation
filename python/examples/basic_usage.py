#!/usr/bin/env python3
"""
Basic usage example for THz simulation Python bindings.

This example demonstrates:
1. Creating a simulation configuration
2. Running a simulation
3. Calculating metrics from trace data
"""

import thz_sim

def main():
    print("=== THz Simulation Python Bindings - Basic Usage ===\n")
    
    # Example 1: Create configuration from template
    print("1. Creating nanoscale configuration template...")
    config = thz_sim.SimulationConfig.create_nanoscale()
    print(f"   Node count: {config.get_node_count()}")
    print(f"   Packet size: {config.get_packet_size()} bytes")
    print(f"   Protocol: {config.get_protocol()}")
    print(f"   Modulation: {config.get_modulation()}")
    print()
    
    # Example 2: Modify configuration
    print("2. Modifying configuration...")
    config.set_node_count(15)
    config.set_random_seed(42)
    print(f"   Updated node count: {config.get_node_count()}")
    print(f"   Random seed: {config.get_random_seed()}")
    print()
    
    # Example 3: Validate configuration
    print("3. Validating configuration...")
    try:
        config.validate()
        print("   Configuration is valid!")
    except Exception as e:
        print(f"   Validation error: {e}")
    print()
    
    # Example 4: Serialize configuration
    print("4. Serializing configuration to JSON...")
    json_str = config.to_json()
    print(f"   JSON length: {len(json_str)} characters")
    print(f"   Config hash: {config.compute_hash()}")
    print()
    
    # Example 5: Load configuration from file
    print("5. Loading configuration from file...")
    try:
        config_from_file = thz_sim.SimulationConfig.from_json("../configs/nanoscale.json")
        print(f"   Loaded config with {config_from_file.get_node_count()} nodes")
    except Exception as e:
        print(f"   Could not load file: {e}")
    print()
    
    # Example 6: Execute simulation (requires ns-3)
    print("6. Executing simulation...")
    try:
        executor = thz_sim.SimulationExecutor()
        executor.set_output_directory("./results")
        
        # Define progress callback
        def progress_callback(current_time, progress):
            print(f"   Progress: {progress:.1f}% (time: {current_time:.2f}s)")
        
        result = executor.execute(config, progress_callback)
        
        print(f"   Status: {result.status}")
        print(f"   Execution time: {result.execution_time:.2f}s")
        print(f"   Trace file: {result.trace_file_path}")
        
        if result.status == thz_sim.ExecutionStatus.FAILED:
            print(f"   Error: {result.error_message}")
    except Exception as e:
        print(f"   Simulation execution not available: {e}")
        print("   (This is expected if ns-3 is not installed)")
    print()
    
    # Example 7: Calculate metrics from trace data
    print("7. Calculating metrics from trace data...")
    # Create sample trace data
    trace_data = [
        thz_sim.TraceEntry(1, 256, 1500.0, True, False),
        thz_sim.TraceEntry(1, 256, 1600.0, True, False),
        thz_sim.TraceEntry(2, 256, 1550.0, True, False),
        thz_sim.TraceEntry(2, 256, 1700.0, False, False),
    ]
    
    simulation_duration = 5.0  # seconds
    
    try:
        throughput = thz_sim.MetricsCalculator.calculate_throughput(
            trace_data, simulation_duration)
        print(f"   Throughput: {throughput:.4f} Mbps")
        
        pdr = thz_sim.MetricsCalculator.calculate_pdr(trace_data)
        print(f"   PDR: {pdr:.2f}%")
        
        latency_stats = thz_sim.MetricsCalculator.calculate_latency_stats(trace_data)
        print(f"   Mean latency: {latency_stats.mean:.2f} ms")
        print(f"   Latency std dev: {latency_stats.std_dev:.2f} ms")
        
        per_node_throughput = thz_sim.MetricsCalculator.calculate_per_node_throughput(
            trace_data, simulation_duration)
        print(f"   Per-node throughput: {dict(per_node_throughput)}")
    except Exception as e:
        print(f"   Metrics calculation error: {e}")
    print()
    
    print("=== Example completed ===")

if __name__ == "__main__":
    main()
