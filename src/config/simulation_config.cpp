#include "thz/config.h"
#include "thz/exceptions.h"
#include <nlohmann/json.hpp>
#include <yaml-cpp/yaml.h>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <openssl/sha.h>
#include <random>

using json = nlohmann::json;

namespace thz {
namespace config {

// Constructor with default values
SimulationConfig::SimulationConfig()
    : nodeCount_(10)
    , packetSize_(512)
    , interArrivalTime_(0.1)
    , protocol_(MACProtocol::CSMA)
    , modulation_(ModulationScheme::QPSK)
    , antennaType_(AntennaType::DIRECTIONAL)
    , randomSeed_(0)
    , simulationDuration_(10.0)
    , configuration_(1)
    , enableAnimation_(false)
    , animationEnabled_(true)  // NetAnim enabled by default
    , animationOutputPath_("animation.xml")
    , animationUpdateInterval_(0.01)  // 10ms update interval
{
}

// Factory method: Load from JSON file
SimulationConfig SimulationConfig::fromJSON(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw util::IOError(filepath, "Failed to open file for reading");
    }
    
    json j;
    try {
        file >> j;
    } catch (const json::parse_error& e) {
        throw util::ParseError(filepath, 0, std::string("JSON parse error: ") + e.what());
    }
    
    SimulationConfig config;
    
    // Parse required fields
    if (j.contains("nodeCount")) {
        config.nodeCount_ = j["nodeCount"].get<int>();
    }
    if (j.contains("packetSize")) {
        config.packetSize_ = j["packetSize"].get<int>();
    }
    if (j.contains("interArrivalTime")) {
        config.interArrivalTime_ = j["interArrivalTime"].get<double>();
    }
    if (j.contains("protocol")) {
        config.protocol_ = macProtocolFromString(j["protocol"].get<std::string>());
    }
    if (j.contains("modulation")) {
        config.modulation_ = modulationSchemeFromString(j["modulation"].get<std::string>());
    }
    if (j.contains("antennaType")) {
        config.antennaType_ = antennaTypeFromString(j["antennaType"].get<std::string>());
    }
    if (j.contains("randomSeed")) {
        config.randomSeed_ = j["randomSeed"].get<int>();
    }
    if (j.contains("simulationDuration")) {
        config.simulationDuration_ = j["simulationDuration"].get<double>();
    }
    if (j.contains("configuration")) {
        config.configuration_ = j["configuration"].get<int>();
    }
    if (j.contains("enableAnimation")) {
        config.enableAnimation_ = j["enableAnimation"].get<bool>();
    }
    
    // Parse NetAnim configuration fields with defaults
    if (j.contains("animation_enabled")) {
        config.animationEnabled_ = j["animation_enabled"].get<bool>();
    }
    if (j.contains("animation_output_path")) {
        config.animationOutputPath_ = j["animation_output_path"].get<std::string>();
    }
    if (j.contains("animation_update_interval")) {
        config.animationUpdateInterval_ = j["animation_update_interval"].get<double>();
    }
    
    return config;
}

// Factory method: Load from YAML file
SimulationConfig SimulationConfig::fromYAML(const std::string& filepath) {
    try {
        YAML::Node yaml = YAML::LoadFile(filepath);
        
        SimulationConfig config;
        
        // Parse required fields
        if (yaml["nodeCount"]) {
            config.nodeCount_ = yaml["nodeCount"].as<int>();
        }
        if (yaml["packetSize"]) {
            config.packetSize_ = yaml["packetSize"].as<int>();
        }
        if (yaml["interArrivalTime"]) {
            config.interArrivalTime_ = yaml["interArrivalTime"].as<double>();
        }
        if (yaml["protocol"]) {
            config.protocol_ = macProtocolFromString(yaml["protocol"].as<std::string>());
        }
        if (yaml["modulation"]) {
            config.modulation_ = modulationSchemeFromString(yaml["modulation"].as<std::string>());
        }
        if (yaml["antennaType"]) {
            config.antennaType_ = antennaTypeFromString(yaml["antennaType"].as<std::string>());
        }
        if (yaml["randomSeed"]) {
            config.randomSeed_ = yaml["randomSeed"].as<int>();
        }
        if (yaml["simulationDuration"]) {
            config.simulationDuration_ = yaml["simulationDuration"].as<double>();
        }
        if (yaml["configuration"]) {
            config.configuration_ = yaml["configuration"].as<int>();
        }
        if (yaml["enableAnimation"]) {
            config.enableAnimation_ = yaml["enableAnimation"].as<bool>();
        }
        
        // Parse NetAnim configuration fields with defaults
        if (yaml["animation_enabled"]) {
            config.animationEnabled_ = yaml["animation_enabled"].as<bool>();
        }
        if (yaml["animation_output_path"]) {
            config.animationOutputPath_ = yaml["animation_output_path"].as<std::string>();
        }
        if (yaml["animation_update_interval"]) {
            config.animationUpdateInterval_ = yaml["animation_update_interval"].as<double>();
        }
        
        return config;
    } catch (const YAML::Exception& e) {
        throw util::IOError(filepath, std::string("YAML parse error: ") + e.what());
    }
}

// Factory method: Create nanoscale configuration
SimulationConfig SimulationConfig::createNanoscale() {
    SimulationConfig config;
    config.nodeCount_ = 20;
    config.packetSize_ = 256;
    config.interArrivalTime_ = 0.05;
    config.protocol_ = MACProtocol::ADAPT_1;
    config.modulation_ = ModulationScheme::QAM_64;
    config.antennaType_ = AntennaType::DIRECTIONAL;
    config.randomSeed_ = 42;
    config.simulationDuration_ = 5.0;
    config.configuration_ = 1;
    
    // NetAnim configuration
    config.animationEnabled_ = true;
    config.animationOutputPath_ = "animations/nanoscale.xml";
    config.animationUpdateInterval_ = 0.01;  // 10ms updates for fine-grained visualization
    
    return config;
}

// Factory method: Create macroscale configuration
SimulationConfig SimulationConfig::createMacroscale() {
    SimulationConfig config;
    config.nodeCount_ = 10;
    config.packetSize_ = 1024;
    config.interArrivalTime_ = 0.2;
    config.protocol_ = MACProtocol::ADAPT_3;
    config.modulation_ = ModulationScheme::QPSK;
    config.antennaType_ = AntennaType::DIRECTIONAL;
    config.randomSeed_ = 42;
    config.simulationDuration_ = 20.0;
    config.configuration_ = 20;
    
    // NetAnim configuration
    config.animationEnabled_ = true;
    config.animationOutputPath_ = "animations/macroscale.xml";
    config.animationUpdateInterval_ = 0.05;  // 50ms updates for larger scale
    
    return config;
}

// Factory method: Create high-density configuration
SimulationConfig SimulationConfig::createHighDensity() {
    SimulationConfig config;
    config.nodeCount_ = 50;
    config.packetSize_ = 512;
    config.interArrivalTime_ = 0.1;
    config.protocol_ = MACProtocol::CSMA_CA;
    config.modulation_ = ModulationScheme::QAM_16;
    config.antennaType_ = AntennaType::DIRECTIONAL;
    config.randomSeed_ = 42;
    config.simulationDuration_ = 15.0;
    config.configuration_ = 25;
    
    // NetAnim configuration
    config.animationEnabled_ = true;
    config.animationOutputPath_ = "animations/high_density.xml";
    config.animationUpdateInterval_ = 0.02;  // 20ms updates for moderate scale
    
    return config;
}

// Validation
void SimulationConfig::validate() const {
    ConfigValidator::validate(*this);
}

// Serialize to JSON
std::string SimulationConfig::toJSON() const {
    json j;
    j["nodeCount"] = nodeCount_;
    j["packetSize"] = packetSize_;
    j["interArrivalTime"] = interArrivalTime_;
    j["protocol"] = toString(protocol_);
    j["modulation"] = toString(modulation_);
    j["antennaType"] = toString(antennaType_);
    j["randomSeed"] = randomSeed_;
    j["simulationDuration"] = simulationDuration_;
    j["configuration"] = configuration_;
    j["enableAnimation"] = enableAnimation_;
    
    // NetAnim configuration fields
    j["animation_enabled"] = animationEnabled_;
    j["animation_output_path"] = animationOutputPath_;
    j["animation_update_interval"] = animationUpdateInterval_;
    
    return j.dump(4); // Pretty print with 4-space indentation
}

// Serialize to YAML
std::string SimulationConfig::toYAML() const {
    YAML::Emitter out;
    out << YAML::BeginMap;
    out << YAML::Key << "nodeCount" << YAML::Value << nodeCount_;
    out << YAML::Key << "packetSize" << YAML::Value << packetSize_;
    out << YAML::Key << "interArrivalTime" << YAML::Value << interArrivalTime_;
    out << YAML::Key << "protocol" << YAML::Value << toString(protocol_);
    out << YAML::Key << "modulation" << YAML::Value << toString(modulation_);
    out << YAML::Key << "antennaType" << YAML::Value << toString(antennaType_);
    out << YAML::Key << "randomSeed" << YAML::Value << randomSeed_;
    out << YAML::Key << "simulationDuration" << YAML::Value << simulationDuration_;
    out << YAML::Key << "configuration" << YAML::Value << configuration_;
    out << YAML::Key << "enableAnimation" << YAML::Value << enableAnimation_;
    
    // NetAnim configuration fields
    out << YAML::Key << "animation_enabled" << YAML::Value << animationEnabled_;
    out << YAML::Key << "animation_output_path" << YAML::Value << animationOutputPath_;
    out << YAML::Key << "animation_update_interval" << YAML::Value << animationUpdateInterval_;
    
    out << YAML::EndMap;
    
    return out.c_str();
}

// Compute deterministic hash for configuration identity
std::string SimulationConfig::computeHash() const {
    // Create a canonical string representation
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(6);
    oss << nodeCount_ << "|"
        << packetSize_ << "|"
        << interArrivalTime_ << "|"
        << toString(protocol_) << "|"
        << toString(modulation_) << "|"
        << toString(antennaType_) << "|"
        << randomSeed_ << "|"
        << simulationDuration_ << "|"
        << configuration_;
    
    std::string canonical = oss.str();
    
    // Compute SHA256 hash
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(canonical.c_str()), 
           canonical.length(), hash);
    
    // Convert to hex string
    std::ostringstream hexStream;
    hexStream << std::hex << std::setfill('0');
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        hexStream << std::setw(2) << static_cast<int>(hash[i]);
    }
    
    return hexStream.str();
}

// ConfigValidator implementation

void ConfigValidator::validateNodeCount(int count) {
    if (count < 1 || count > 100) {
        throw util::ConfigurationError("nodeCount", 
            "Node count must be between 1 and 100, got " + std::to_string(count));
    }
}

void ConfigValidator::validatePacketSize(int size) {
    if (size < 64 || size > 1500) {
        throw util::ConfigurationError("packetSize",
            "Packet size must be between 64 and 1500 bytes, got " + std::to_string(size));
    }
}

void ConfigValidator::validateInterArrivalTime(double time) {
    if (time < 0.001 || time > 10.0) {
        throw util::ConfigurationError("interArrivalTime",
            "Inter-arrival time must be between 0.001 and 10.0 seconds, got " + std::to_string(time));
    }
}

void ConfigValidator::validateProtocol(MACProtocol protocol) {
    // All enum values are valid, but we check anyway for completeness
    switch (protocol) {
        case MACProtocol::CSMA:
        case MACProtocol::ADAPT_1:
        case MACProtocol::CSMA_CA:
        case MACProtocol::ADAPT_3:
            return;
        default:
            throw util::ConfigurationError("protocol", "Invalid MAC protocol");
    }
}

void ConfigValidator::validateModulation(ModulationScheme modulation) {
    // All enum values are valid, but we check anyway for completeness
    switch (modulation) {
        case ModulationScheme::BPSK:
        case ModulationScheme::QPSK:
        case ModulationScheme::PSK_8:
        case ModulationScheme::QAM_16:
        case ModulationScheme::QAM_64:
            return;
        default:
            throw util::ConfigurationError("modulation", "Invalid modulation scheme");
    }
}

void ConfigValidator::validate(const SimulationConfig& config) {
    validateNodeCount(config.getNodeCount());
    validatePacketSize(config.getPacketSize());
    validateInterArrivalTime(config.getInterArrivalTime());
    validateProtocol(config.getProtocol());
    validateModulation(config.getModulation());
}

} // namespace config
} // namespace thz
