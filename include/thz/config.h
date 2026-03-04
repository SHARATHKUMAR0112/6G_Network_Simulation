#ifndef THZ_CONFIG_H
#define THZ_CONFIG_H

#include "thz/types.h"
#include <string>
#include <memory>

namespace thz {
namespace config {

/**
 * @brief Configuration class for THz network simulations
 * 
 * Encapsulates all simulation parameters with validation, serialization,
 * and factory methods for common scenario templates.
 */
class SimulationConfig {
public:
    // Constructors
    SimulationConfig();
    
    // Factory methods for loading from files
    static SimulationConfig fromJSON(const std::string& filepath);
    static SimulationConfig fromYAML(const std::string& filepath);
    
    // Factory methods for common scenario templates
    /**
     * @brief Create a nanoscale network configuration
     * 
     * Intended for short-range, high-density scenarios with:
     * - 20 nodes
     * - Small packets (256 bytes)
     * - High frequency transmissions (0.05s inter-arrival)
     * - ADAPT-1 protocol for fast handshake
     * - QAM-64 modulation for high data rates
     * - Short simulation duration (5s)
     * 
     * Use case: Dense nano-networks with high throughput requirements
     */
    static SimulationConfig createNanoscale();
    
    /**
     * @brief Create a macroscale network configuration
     * 
     * Intended for long-range, moderate-density scenarios with:
     * - 10 nodes
     * - Large packets (1024 bytes)
     * - Lower frequency transmissions (0.2s inter-arrival)
     * - ADAPT-3 protocol for robust handshake
     * - QPSK modulation for reliable communication
     * - Longer simulation duration (20s)
     * 
     * Use case: Wide-area networks with reliability focus
     */
    static SimulationConfig createMacroscale();
    
    /**
     * @brief Create a high-density network configuration
     * 
     * Intended for many-node, moderate-range scenarios with:
     * - 50 nodes
     * - Medium packets (512 bytes)
     * - Moderate frequency transmissions (0.1s inter-arrival)
     * - CSMA/CA protocol for collision avoidance
     * - QAM-16 modulation for balanced performance
     * - Medium simulation duration (15s)
     * 
     * Use case: Dense deployments with many competing nodes
     */
    static SimulationConfig createHighDensity();
    
    // Validation
    void validate() const;
    
    // Getters
    int getNodeCount() const { return nodeCount_; }
    int getPacketSize() const { return packetSize_; }
    double getInterArrivalTime() const { return interArrivalTime_; }
    MACProtocol getProtocol() const { return protocol_; }
    ModulationScheme getModulation() const { return modulation_; }
    AntennaType getAntennaType() const { return antennaType_; }
    int getRandomSeed() const { return randomSeed_; }
    double getSimulationDuration() const { return simulationDuration_; }
    int getConfiguration() const { return configuration_; }
    bool getEnableAnimation() const { return enableAnimation_; }
    
    // NetAnim configuration getters
    bool isAnimationEnabled() const { return animationEnabled_; }
    std::string getAnimationOutputPath() const { return animationOutputPath_; }
    double getAnimationUpdateInterval() const { return animationUpdateInterval_; }
    
    // Setters
    void setNodeCount(int count) { nodeCount_ = count; }
    void setPacketSize(int size) { packetSize_ = size; }
    void setInterArrivalTime(double time) { interArrivalTime_ = time; }
    void setProtocol(MACProtocol protocol) { protocol_ = protocol; }
    void setModulation(ModulationScheme modulation) { modulation_ = modulation; }
    void setAntennaType(AntennaType type) { antennaType_ = type; }
    void setRandomSeed(int seed) { randomSeed_ = seed; }
    void setSimulationDuration(double duration) { simulationDuration_ = duration; }
    void setConfiguration(int config) { configuration_ = config; }
    void setEnableAnimation(bool enable) { enableAnimation_ = enable; }
    
    // NetAnim configuration setters
    void setAnimationEnabled(bool enabled) { animationEnabled_ = enabled; }
    void setAnimationOutputPath(const std::string& path) { animationOutputPath_ = path; }
    void setAnimationUpdateInterval(double interval) { animationUpdateInterval_ = interval; }
    
    // Serialization
    std::string toJSON() const;
    std::string toYAML() const;
    
    // Hash computation for configuration identity
    std::string computeHash() const;
    
private:
    int nodeCount_;
    int packetSize_;              // bytes
    double interArrivalTime_;     // seconds
    MACProtocol protocol_;
    ModulationScheme modulation_;
    AntennaType antennaType_;
    int randomSeed_;
    double simulationDuration_;   // seconds
    int configuration_;           // 1, 20-29
    bool enableAnimation_;        // Enable NetAnim XML generation
    
    // NetAnim configuration fields
    bool animationEnabled_;       // Enable NetAnim animation (default: true)
    std::string animationOutputPath_;  // Path to NetAnim XML output file
    double animationUpdateInterval_;   // Animation update interval in seconds (default: 0.01)
};

/**
 * @brief Validator class for simulation configuration parameters
 */
class ConfigValidator {
public:
    static void validateNodeCount(int count);
    static void validatePacketSize(int size);
    static void validateInterArrivalTime(double time);
    static void validateProtocol(MACProtocol protocol);
    static void validateModulation(ModulationScheme modulation);
    static void validate(const SimulationConfig& config);
};

} // namespace config
} // namespace thz

#endif // THZ_CONFIG_H
