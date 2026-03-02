#!/usr/bin/env python3
"""
Configuration management example for THz simulation Python bindings.

This example demonstrates:
1. Creating configurations from templates
2. Customizing configuration parameters
3. Saving and loading configurations
4. Configuration validation
"""

import thz_sim
import os

def main():
    print("=== Configuration Management Example ===\n")
    
    # Example 1: Create all template configurations
    print("1. Creating template configurations...")
    
    nanoscale = thz_sim.SimulationConfig.create_nanoscale()
    print(f"   Nanoscale: {nanoscale.get_node_count()} nodes, "
          f"{nanoscale.get_packet_size()} bytes, "
          f"{nanoscale.get_simulation_duration()}s duration")
    
    macroscale = thz_sim.SimulationConfig.create_macroscale()
    print(f"   Macroscale: {macroscale.get_node_count()} nodes, "
          f"{macroscale.get_packet_size()} bytes, "
          f"{macroscale.get_simulation_duration()}s duration")
    
    high_density = thz_sim.SimulationConfig.create_high_density()
    print(f"   High-density: {high_density.get_node_count()} nodes, "
          f"{high_density.get_packet_size()} bytes, "
          f"{high_density.get_simulation_duration()}s duration")
    print()
    
    # Example 2: Create custom configuration
    print("2. Creating custom configuration...")
    custom = thz_sim.SimulationConfig()
    custom.set_node_count(25)
    custom.set_packet_size(512)
    custom.set_inter_arrival_time(0.1)
    custom.set_protocol(thz_sim.MACProtocol.ADAPT_3)
    custom.set_modulation(thz_sim.ModulationScheme.QAM_16)
    custom.set_antenna_type(thz_sim.AntennaType.DIRECTIONAL)
    custom.set_random_seed(12345)
    custom.set_simulation_duration(10.0)
    custom.set_configuration(1)
    custom.set_enable_animation(False)
    
    print(f"   Custom config: {custom.get_node_count()} nodes, "
          f"protocol={custom.get_protocol()}, "
          f"modulation={custom.get_modulation()}")
    print()
    
    # Example 3: Validate configurations
    print("3. Validating configurations...")
    configs = [
        ("Nanoscale", nanoscale),
        ("Macroscale", macroscale),
        ("High-density", high_density),
        ("Custom", custom)
    ]
    
    for name, config in configs:
        try:
            config.validate()
            print(f"   {name}: VALID")
        except Exception as e:
            print(f"   {name}: INVALID - {e}")
    print()
    
    # Example 4: Test invalid configuration
    print("4. Testing invalid configuration...")
    invalid = thz_sim.SimulationConfig()
    invalid.set_node_count(150)  # Too many nodes (max is 100)
    invalid.set_packet_size(64)
    invalid.set_inter_arrival_time(0.1)
    invalid.set_protocol(thz_sim.MACProtocol.CSMA)
    invalid.set_modulation(thz_sim.ModulationScheme.BPSK)
    invalid.set_simulation_duration(5.0)
    
    try:
        invalid.validate()
        print("   Validation passed (unexpected!)")
    except Exception as e:
        print(f"   Validation failed as expected: {e}")
    print()
    
    # Example 5: Save configuration to JSON
    print("5. Saving configuration to JSON...")
    json_output = custom.to_json()
    output_file = "custom_config.json"
    
    try:
        with open(output_file, 'w') as f:
            f.write(json_output)
        print(f"   Saved to {output_file}")
        print(f"   File size: {len(json_output)} bytes")
    except Exception as e:
        print(f"   Error saving file: {e}")
    print()
    
    # Example 6: Load configuration from JSON
    print("6. Loading configuration from JSON...")
    try:
        if os.path.exists(output_file):
            loaded = thz_sim.SimulationConfig.from_json(output_file)
            print(f"   Loaded config: {loaded.get_node_count()} nodes")
            print(f"   Config hash: {loaded.compute_hash()}")
            
            # Verify it matches original
            if loaded.compute_hash() == custom.compute_hash():
                print("   Hash matches original - configuration preserved!")
            else:
                print("   Warning: Hash mismatch!")
        else:
            print(f"   File {output_file} not found")
    except Exception as e:
        print(f"   Error loading file: {e}")
    print()
    
    # Example 7: Save configuration to YAML
    print("7. Saving configuration to YAML...")
    yaml_output = custom.to_yaml()
    yaml_file = "custom_config.yaml"
    
    try:
        with open(yaml_file, 'w') as f:
            f.write(yaml_output)
        print(f"   Saved to {yaml_file}")
        print(f"   File size: {len(yaml_output)} bytes")
    except Exception as e:
        print(f"   Error saving YAML: {e}")
    print()
    
    # Example 8: Configuration hashing
    print("8. Configuration hashing...")
    print(f"   Nanoscale hash: {nanoscale.compute_hash()}")
    print(f"   Macroscale hash: {macroscale.compute_hash()}")
    print(f"   Custom hash: {custom.compute_hash()}")
    
    # Create identical config and verify hash matches
    custom2 = thz_sim.SimulationConfig()
    custom2.set_node_count(25)
    custom2.set_packet_size(512)
    custom2.set_inter_arrival_time(0.1)
    custom2.set_protocol(thz_sim.MACProtocol.ADAPT_3)
    custom2.set_modulation(thz_sim.ModulationScheme.QAM_16)
    custom2.set_antenna_type(thz_sim.AntennaType.DIRECTIONAL)
    custom2.set_random_seed(12345)
    custom2.set_simulation_duration(10.0)
    custom2.set_configuration(1)
    custom2.set_enable_animation(False)
    
    print(f"   Custom2 hash: {custom2.compute_hash()}")
    if custom.compute_hash() == custom2.compute_hash():
        print("   Identical configurations have matching hashes!")
    print()
    
    # Cleanup
    print("9. Cleaning up temporary files...")
    for f in [output_file, yaml_file]:
        if os.path.exists(f):
            os.remove(f)
            print(f"   Removed {f}")
    print()
    
    print("=== Example completed ===")

if __name__ == "__main__":
    main()
