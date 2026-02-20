#include "thz/config.h"
#include "thz/exceptions.h"
#include <gtest/gtest.h>
#include <fstream>
#include <filesystem>

using namespace thz;
using namespace thz::config;
using namespace thz::util;

class ConfigTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create temp directory for test files
        std::filesystem::create_directories("test_configs");
    }
    
    void TearDown() override {
        // Clean up test files
        std::filesystem::remove_all("test_configs");
    }
};

// Test default constructor
TEST_F(ConfigTest, DefaultConstructor) {
    SimulationConfig config;
    EXPECT_EQ(config.getNodeCount(), 10);
    EXPECT_EQ(config.getPacketSize(), 512);
    EXPECT_DOUBLE_EQ(config.getInterArrivalTime(), 0.1);
    EXPECT_EQ(config.getProtocol(), MACProtocol::CSMA);
    EXPECT_EQ(config.getModulation(), ModulationScheme::QPSK);
    EXPECT_EQ(config.getAntennaType(), AntennaType::DIRECTIONAL);
}

// Test setters and getters
TEST_F(ConfigTest, SettersAndGetters) {
    SimulationConfig config;
    config.setNodeCount(25);
    config.setPacketSize(1024);
    config.setInterArrivalTime(0.5);
    config.setProtocol(MACProtocol::ADAPT_1);
    config.setModulation(ModulationScheme::QAM_64);
    config.setAntennaType(AntennaType::OMNIDIRECTIONAL);
    config.setRandomSeed(123);
    config.setSimulationDuration(30.0);
    config.setConfiguration(20);
    
    EXPECT_EQ(config.getNodeCount(), 25);
    EXPECT_EQ(config.getPacketSize(), 1024);
    EXPECT_DOUBLE_EQ(config.getInterArrivalTime(), 0.5);
    EXPECT_EQ(config.getProtocol(), MACProtocol::ADAPT_1);
    EXPECT_EQ(config.getModulation(), ModulationScheme::QAM_64);
    EXPECT_EQ(config.getAntennaType(), AntennaType::OMNIDIRECTIONAL);
    EXPECT_EQ(config.getRandomSeed(), 123);
    EXPECT_DOUBLE_EQ(config.getSimulationDuration(), 30.0);
    EXPECT_EQ(config.getConfiguration(), 20);
}

// Test JSON serialization and deserialization
TEST_F(ConfigTest, JSONRoundTrip) {
    SimulationConfig config1;
    config1.setNodeCount(15);
    config1.setPacketSize(768);
    config1.setInterArrivalTime(0.25);
    config1.setProtocol(MACProtocol::CSMA_CA);
    config1.setModulation(ModulationScheme::PSK_8);
    
    // Serialize to JSON
    std::string json = config1.toJSON();
    
    // Write to file
    std::ofstream file("test_configs/test.json");
    file << json;
    file.close();
    
    // Deserialize from file
    SimulationConfig config2 = SimulationConfig::fromJSON("test_configs/test.json");
    
    // Verify equality
    EXPECT_EQ(config2.getNodeCount(), 15);
    EXPECT_EQ(config2.getPacketSize(), 768);
    EXPECT_DOUBLE_EQ(config2.getInterArrivalTime(), 0.25);
    EXPECT_EQ(config2.getProtocol(), MACProtocol::CSMA_CA);
    EXPECT_EQ(config2.getModulation(), ModulationScheme::PSK_8);
}

// Test YAML serialization and deserialization
TEST_F(ConfigTest, YAMLRoundTrip) {
    SimulationConfig config1;
    config1.setNodeCount(30);
    config1.setPacketSize(256);
    config1.setInterArrivalTime(0.15);
    config1.setProtocol(MACProtocol::ADAPT_3);
    config1.setModulation(ModulationScheme::QAM_16);
    
    // Serialize to YAML
    std::string yaml = config1.toYAML();
    
    // Write to file
    std::ofstream file("test_configs/test.yaml");
    file << yaml;
    file.close();
    
    // Deserialize from file
    SimulationConfig config2 = SimulationConfig::fromYAML("test_configs/test.yaml");
    
    // Verify equality
    EXPECT_EQ(config2.getNodeCount(), 30);
    EXPECT_EQ(config2.getPacketSize(), 256);
    EXPECT_DOUBLE_EQ(config2.getInterArrivalTime(), 0.15);
    EXPECT_EQ(config2.getProtocol(), MACProtocol::ADAPT_3);
    EXPECT_EQ(config2.getModulation(), ModulationScheme::QAM_16);
}

// Test hash determinism
TEST_F(ConfigTest, HashDeterminism) {
    SimulationConfig config;
    config.setNodeCount(20);
    config.setPacketSize(512);
    
    std::string hash1 = config.computeHash();
    std::string hash2 = config.computeHash();
    
    EXPECT_EQ(hash1, hash2);
    EXPECT_FALSE(hash1.empty());
}

// Test hash uniqueness
TEST_F(ConfigTest, HashUniqueness) {
    SimulationConfig config1;
    config1.setNodeCount(20);
    
    SimulationConfig config2;
    config2.setNodeCount(21);
    
    std::string hash1 = config1.computeHash();
    std::string hash2 = config2.computeHash();
    
    EXPECT_NE(hash1, hash2);
}

// Test validation - valid config
TEST_F(ConfigTest, ValidationValid) {
    SimulationConfig config;
    config.setNodeCount(50);
    config.setPacketSize(1024);
    config.setInterArrivalTime(0.5);
    
    EXPECT_NO_THROW(config.validate());
}

// Test validation - invalid node count (too low)
TEST_F(ConfigTest, ValidationInvalidNodeCountLow) {
    SimulationConfig config;
    config.setNodeCount(0);
    
    EXPECT_THROW({
        try {
            config.validate();
        } catch (const ConfigurationError& e) {
            EXPECT_STREQ(e.getParameterName().c_str(), "nodeCount");
            throw;
        }
    }, ConfigurationError);
}

// Test validation - invalid node count (too high)
TEST_F(ConfigTest, ValidationInvalidNodeCountHigh) {
    SimulationConfig config;
    config.setNodeCount(101);
    
    EXPECT_THROW({
        try {
            config.validate();
        } catch (const ConfigurationError& e) {
            EXPECT_STREQ(e.getParameterName().c_str(), "nodeCount");
            throw;
        }
    }, ConfigurationError);
}

// Test validation - invalid packet size (too low)
TEST_F(ConfigTest, ValidationInvalidPacketSizeLow) {
    SimulationConfig config;
    config.setPacketSize(63);
    
    EXPECT_THROW({
        try {
            config.validate();
        } catch (const ConfigurationError& e) {
            EXPECT_STREQ(e.getParameterName().c_str(), "packetSize");
            throw;
        }
    }, ConfigurationError);
}

// Test validation - invalid packet size (too high)
TEST_F(ConfigTest, ValidationInvalidPacketSizeHigh) {
    SimulationConfig config;
    config.setPacketSize(1501);
    
    EXPECT_THROW({
        try {
            config.validate();
        } catch (const ConfigurationError& e) {
            EXPECT_STREQ(e.getParameterName().c_str(), "packetSize");
            throw;
        }
    }, ConfigurationError);
}

// Test validation - invalid inter-arrival time (too low)
TEST_F(ConfigTest, ValidationInvalidInterArrivalTimeLow) {
    SimulationConfig config;
    config.setInterArrivalTime(0.0009);
    
    EXPECT_THROW({
        try {
            config.validate();
        } catch (const ConfigurationError& e) {
            EXPECT_STREQ(e.getParameterName().c_str(), "interArrivalTime");
            throw;
        }
    }, ConfigurationError);
}

// Test validation - invalid inter-arrival time (too high)
TEST_F(ConfigTest, ValidationInvalidInterArrivalTimeHigh) {
    SimulationConfig config;
    config.setInterArrivalTime(10.1);
    
    EXPECT_THROW({
        try {
            config.validate();
        } catch (const ConfigurationError& e) {
            EXPECT_STREQ(e.getParameterName().c_str(), "interArrivalTime");
            throw;
        }
    }, ConfigurationError);
}

// Test nanoscale template
TEST_F(ConfigTest, NanoscaleTemplate) {
    SimulationConfig config = SimulationConfig::createNanoscale();
    
    EXPECT_EQ(config.getNodeCount(), 20);
    EXPECT_EQ(config.getPacketSize(), 256);
    EXPECT_DOUBLE_EQ(config.getInterArrivalTime(), 0.05);
    EXPECT_EQ(config.getProtocol(), MACProtocol::ADAPT_1);
    EXPECT_EQ(config.getModulation(), ModulationScheme::QAM_64);
    EXPECT_NO_THROW(config.validate());
}

// Test macroscale template
TEST_F(ConfigTest, MacroscaleTemplate) {
    SimulationConfig config = SimulationConfig::createMacroscale();
    
    EXPECT_EQ(config.getNodeCount(), 10);
    EXPECT_EQ(config.getPacketSize(), 1024);
    EXPECT_DOUBLE_EQ(config.getInterArrivalTime(), 0.2);
    EXPECT_EQ(config.getProtocol(), MACProtocol::ADAPT_3);
    EXPECT_EQ(config.getModulation(), ModulationScheme::QPSK);
    EXPECT_NO_THROW(config.validate());
}

// Test high-density template
TEST_F(ConfigTest, HighDensityTemplate) {
    SimulationConfig config = SimulationConfig::createHighDensity();
    
    EXPECT_EQ(config.getNodeCount(), 50);
    EXPECT_EQ(config.getPacketSize(), 512);
    EXPECT_DOUBLE_EQ(config.getInterArrivalTime(), 0.1);
    EXPECT_EQ(config.getProtocol(), MACProtocol::CSMA_CA);
    EXPECT_EQ(config.getModulation(), ModulationScheme::QAM_16);
    EXPECT_NO_THROW(config.validate());
}

// Test loading from non-existent file
TEST_F(ConfigTest, LoadFromNonExistentFile) {
    EXPECT_THROW({
        try {
            SimulationConfig::fromJSON("nonexistent.json");
        } catch (const IOError& e) {
            EXPECT_STREQ(e.getFilePath().c_str(), "nonexistent.json");
            throw;
        }
    }, IOError);
}
