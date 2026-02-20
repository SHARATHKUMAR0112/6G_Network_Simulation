#include "thz/config.h"
#include "thz/exceptions.h"
#include <iostream>
#include <iomanip>

using namespace thz;
using namespace thz::config;

void printConfig(const SimulationConfig& config, const std::string& name) {
    std::cout << "\n=== " << name << " ===" << std::endl;
    std::cout << "Node Count: " << config.getNodeCount() << std::endl;
    std::cout << "Packet Size: " << config.getPacketSize() << " bytes" << std::endl;
    std::cout << "Inter-Arrival Time: " << config.getInterArrivalTime() << " s" << std::endl;
    std::cout << "Protocol: " << toString(config.getProtocol()) << std::endl;
    std::cout << "Modulation: " << toString(config.getModulation()) << std::endl;
    std::cout << "Antenna Type: " << toString(config.getAntennaType()) << std::endl;
    std::cout << "Random Seed: " << config.getRandomSeed() << std::endl;
    std::cout << "Simulation Duration: " << config.getSimulationDuration() << " s" << std::endl;
    std::cout << "Configuration: " << config.getConfiguration() << std::endl;
    std::cout << "Hash: " << config.computeHash().substr(0, 16) << "..." << std::endl;
}

int main() {
    std::cout << "6G THz Simulation - Configuration Module Demo" << std::endl;
    std::cout << "=============================================" << std::endl;
    
    try {
        // Demo 1: Create default configuration
        std::cout << "\n1. Default Configuration:" << std::endl;
        SimulationConfig defaultConfig;
        printConfig(defaultConfig, "Default Config");
        
        // Demo 2: Create nanoscale template
        std::cout << "\n2. Nanoscale Template:" << std::endl;
        SimulationConfig nanoConfig = SimulationConfig::createNanoscale();
        printConfig(nanoConfig, "Nanoscale Config");
        
        // Demo 3: Create macroscale template
        std::cout << "\n3. Macroscale Template:" << std::endl;
        SimulationConfig macroConfig = SimulationConfig::createMacroscale();
        printConfig(macroConfig, "Macroscale Config");
        
        // Demo 4: Create high-density template
        std::cout << "\n4. High-Density Template:" << std::endl;
        SimulationConfig hdConfig = SimulationConfig::createHighDensity();
        printConfig(hdConfig, "High-Density Config");
        
        // Demo 5: JSON serialization
        std::cout << "\n5. JSON Serialization:" << std::endl;
        std::string json = nanoConfig.toJSON();
        std::cout << json << std::endl;
        
        // Demo 6: YAML serialization
        std::cout << "\n6. YAML Serialization:" << std::endl;
        std::string yaml = macroConfig.toYAML();
        std::cout << yaml << std::endl;
        
        // Demo 7: Load from JSON file
        std::cout << "\n7. Load from JSON file (configs/nanoscale.json):" << std::endl;
        try {
            SimulationConfig loadedConfig = SimulationConfig::fromJSON("configs/nanoscale.json");
            printConfig(loadedConfig, "Loaded from JSON");
        } catch (const util::IOError& e) {
            std::cout << "Error: " << e.what() << std::endl;
            std::cout << "(File may not exist - this is expected if running from build directory)" << std::endl;
        }
        
        // Demo 8: Validation
        std::cout << "\n8. Validation:" << std::endl;
        SimulationConfig validConfig;
        validConfig.setNodeCount(50);
        validConfig.setPacketSize(1024);
        validConfig.setInterArrivalTime(0.5);
        std::cout << "Valid config: ";
        try {
            validConfig.validate();
            std::cout << "PASSED" << std::endl;
        } catch (const util::ConfigurationError& e) {
            std::cout << "FAILED - " << e.what() << std::endl;
        }
        
        // Demo 9: Invalid configuration
        std::cout << "\n9. Invalid Configuration (node count = 0):" << std::endl;
        SimulationConfig invalidConfig;
        invalidConfig.setNodeCount(0);
        std::cout << "Invalid config: ";
        try {
            invalidConfig.validate();
            std::cout << "PASSED (unexpected!)" << std::endl;
        } catch (const util::ConfigurationError& e) {
            std::cout << "FAILED (expected) - " << e.what() << std::endl;
        }
        
        // Demo 10: Hash consistency
        std::cout << "\n10. Hash Consistency:" << std::endl;
        std::string hash1 = nanoConfig.computeHash();
        std::string hash2 = nanoConfig.computeHash();
        std::cout << "Hash 1: " << hash1.substr(0, 16) << "..." << std::endl;
        std::cout << "Hash 2: " << hash2.substr(0, 16) << "..." << std::endl;
        std::cout << "Hashes match: " << (hash1 == hash2 ? "YES" : "NO") << std::endl;
        
        std::cout << "\n=== Demo Complete ===" << std::endl;
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
