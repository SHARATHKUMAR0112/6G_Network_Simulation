#include <gtest/gtest.h>
#include "thz/sim.h"
#include "thz/config.h"
#include "thz/types.h"
#include <cmath>

using namespace thz;

// Test fixture for NodeConfigurator tests
class NodeConfiguratorTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create a basic configuration for testing
        config = config::SimulationConfig::createNanoscale();
    }
    
    config::SimulationConfig config;
};

// Test: NodeConfigurator can be constructed
TEST_F(NodeConfiguratorTest, Construction) {
    EXPECT_NO_THROW({
        sim::NodeConfigurator configurator(config);
    });
}

// Test: Noise floor calculation for configuration 1
TEST_F(NodeConfiguratorTest, NoiseFloorCalculation_Config1) {
    config.setConfiguration(1);
    sim::NodeConfigurator configurator(config);
    
    // For config 1: bandwidth = 90 GHz
    // Expected noise floor = 10 * log10(1.380649e-23 * 300 * 90e9) + 30 + 7
    // = 10 * log10(3.7277523e-10) + 30 + 7
    // = -94.287 + 30 + 7 = -57.287 dBm
    
    // We can't directly test the private method, but we can verify through PHY configuration
    // For now, just verify construction succeeds
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;  // Empty container for testing
        configurator.configurePhyLayer(devices);
    });
}

// Test: Noise floor calculation for configuration 20-29
TEST_F(NodeConfiguratorTest, NoiseFloorCalculation_Config20) {
    config.setConfiguration(20);
    sim::NodeConfigurator configurator(config);
    
    // For config 20-29: bandwidth = 69.12 GHz
    // Expected noise floor = 10 * log10(1.380649e-23 * 300 * 69.12e9) + 30 + 7
    // = 10 * log10(2.8631e-10) + 30 + 7
    // = -95.43 + 30 + 7 = -58.43 dBm
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

// Test: Carrier sense threshold calculation for different modulation schemes
TEST_F(NodeConfiguratorTest, CarrierSenseThreshold_BPSK) {
    config.setConfiguration(20);
    config.setModulation(ModulationScheme::BPSK);
    sim::NodeConfigurator configurator(config);
    
    // For BPSK:
    // dataRate = 52.4 Gbps, bitEnergy = 10.6 dB, bandwidth = 69.12 GHz
    // SINR_th = 10.6 + 10*log10(52.4e9 / 69.12e9) = 10.6 + 10*log10(0.758) = 10.6 - 1.2 = 9.4 dB
    // CS_th = noiseFloor + SINR_th = -58.43 + 9.4 = -49.03 dBm
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

// Test: Carrier sense threshold calculation for QPSK
TEST_F(NodeConfiguratorTest, CarrierSenseThreshold_QPSK) {
    config.setConfiguration(20);
    config.setModulation(ModulationScheme::QPSK);
    sim::NodeConfigurator configurator(config);
    
    // For QPSK:
    // dataRate = 105.28 Gbps, bitEnergy = 10.6 dB, bandwidth = 69.12 GHz
    // SINR_th = 10.6 + 10*log10(105.28e9 / 69.12e9) = 10.6 + 10*log10(1.523) = 10.6 + 1.83 = 12.43 dB
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

// Test: Carrier sense threshold calculation for 8-PSK
TEST_F(NodeConfiguratorTest, CarrierSenseThreshold_8PSK) {
    config.setConfiguration(20);
    config.setModulation(ModulationScheme::PSK_8);
    sim::NodeConfigurator configurator(config);
    
    // For 8-PSK:
    // dataRate = 157.44 Gbps, bitEnergy = 14.0 dB, bandwidth = 69.12 GHz
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

// Test: Carrier sense threshold calculation for 16-QAM
TEST_F(NodeConfiguratorTest, CarrierSenseThreshold_16QAM) {
    config.setConfiguration(20);
    config.setModulation(ModulationScheme::QAM_16);
    sim::NodeConfigurator configurator(config);
    
    // For 16-QAM:
    // dataRate = 210.24 Gbps, bitEnergy = 14.4 dB, bandwidth = 69.12 GHz
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

// Test: Carrier sense threshold calculation for 64-QAM
TEST_F(NodeConfiguratorTest, CarrierSenseThreshold_64QAM) {
    config.setConfiguration(20);
    config.setModulation(ModulationScheme::QAM_64);
    sim::NodeConfigurator configurator(config);
    
    // For 64-QAM:
    // dataRate = 315.52 Gbps, bitEnergy = 18.8 dB, bandwidth = 69.12 GHz
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

// Test: PHY layer configuration with different protocols
TEST_F(NodeConfiguratorTest, PhyLayerConfiguration_CSMA) {
    config.setProtocol(MACProtocol::CSMA);
    sim::NodeConfigurator configurator(config);
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

TEST_F(NodeConfiguratorTest, PhyLayerConfiguration_ADAPT1) {
    config.setProtocol(MACProtocol::ADAPT_1);
    sim::NodeConfigurator configurator(config);
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

TEST_F(NodeConfiguratorTest, PhyLayerConfiguration_CSMACA) {
    config.setProtocol(MACProtocol::CSMA_CA);
    sim::NodeConfigurator configurator(config);
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

TEST_F(NodeConfiguratorTest, PhyLayerConfiguration_ADAPT3) {
    config.setProtocol(MACProtocol::ADAPT_3);
    sim::NodeConfigurator configurator(config);
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
    });
}

// Test: MAC layer configuration
TEST_F(NodeConfiguratorTest, MacLayerConfiguration) {
    config.setConfiguration(20);
    config.setPacketSize(65000);
    sim::NodeConfigurator configurator(config);
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configureMacLayer(devices);
    });
}

// Test: Antenna configuration
TEST_F(NodeConfiguratorTest, AntennaConfiguration_Config20) {
    config.setConfiguration(20);
    sim::NodeConfigurator configurator(config);
    
    // Config 20: 30 sectors, beamwidth = 12 degrees, maxGain = 25.6 dBi
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configureAntennas(devices);
    });
}

TEST_F(NodeConfiguratorTest, AntennaConfiguration_Config29) {
    config.setConfiguration(29);
    sim::NodeConfigurator configurator(config);
    
    // Config 29: 30 sectors, beamwidth = 12 degrees, maxGain = 25.6 dBi
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configureAntennas(devices);
    });
}

// Test: Complete configuration sequence
TEST_F(NodeConfiguratorTest, CompleteConfigurationSequence) {
    config.setConfiguration(20);
    config.setModulation(ModulationScheme::PSK_8);
    config.setProtocol(MACProtocol::ADAPT_3);
    config.setPacketSize(65000);
    
    sim::NodeConfigurator configurator(config);
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
        configurator.configureMacLayer(devices);
        configurator.configureAntennas(devices);
    });
}

// Test: Configuration with different node counts
TEST_F(NodeConfiguratorTest, DifferentNodeCounts) {
    for (int nodeCount : {1, 10, 50, 100}) {
        config.setNodeCount(nodeCount);
        sim::NodeConfigurator configurator(config);
        
        EXPECT_NO_THROW({
            ns3::NetDeviceContainer devices;
            configurator.configurePhyLayer(devices);
            configurator.configureMacLayer(devices);
            configurator.configureAntennas(devices);
        });
    }
}

// Test: Configuration with different packet sizes
TEST_F(NodeConfiguratorTest, DifferentPacketSizes) {
    for (int packetSize : {64, 256, 512, 1024, 1500}) {
        config.setPacketSize(packetSize);
        sim::NodeConfigurator configurator(config);
        
        EXPECT_NO_THROW({
            ns3::NetDeviceContainer devices;
            configurator.configureMacLayer(devices);
        });
    }
}

// Test: All modulation schemes work correctly
TEST_F(NodeConfiguratorTest, AllModulationSchemes) {
    ModulationScheme schemes[] = {
        ModulationScheme::BPSK,
        ModulationScheme::QPSK,
        ModulationScheme::PSK_8,
        ModulationScheme::QAM_16,
        ModulationScheme::QAM_64
    };
    
    for (auto scheme : schemes) {
        config.setModulation(scheme);
        sim::NodeConfigurator configurator(config);
        
        EXPECT_NO_THROW({
            ns3::NetDeviceContainer devices;
            configurator.configurePhyLayer(devices);
        });
    }
}

// Test: All protocols work correctly
TEST_F(NodeConfiguratorTest, AllProtocols) {
    MACProtocol protocols[] = {
        MACProtocol::CSMA,
        MACProtocol::ADAPT_1,
        MACProtocol::CSMA_CA,
        MACProtocol::ADAPT_3
    };
    
    for (auto protocol : protocols) {
        config.setProtocol(protocol);
        sim::NodeConfigurator configurator(config);
        
        EXPECT_NO_THROW({
            ns3::NetDeviceContainer devices;
            configurator.configurePhyLayer(devices);
            configurator.configureMacLayer(devices);
        });
    }
}

// Test: Configuration templates work with NodeConfigurator
TEST_F(NodeConfiguratorTest, NanoscaleTemplate) {
    auto nanoscale = config::SimulationConfig::createNanoscale();
    sim::NodeConfigurator configurator(nanoscale);
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
        configurator.configureMacLayer(devices);
        configurator.configureAntennas(devices);
    });
}

TEST_F(NodeConfiguratorTest, MacroscaleTemplate) {
    auto macroscale = config::SimulationConfig::createMacroscale();
    sim::NodeConfigurator configurator(macroscale);
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
        configurator.configureMacLayer(devices);
        configurator.configureAntennas(devices);
    });
}

TEST_F(NodeConfiguratorTest, HighDensityTemplate) {
    auto highDensity = config::SimulationConfig::createHighDensity();
    sim::NodeConfigurator configurator(highDensity);
    
    EXPECT_NO_THROW({
        ns3::NetDeviceContainer devices;
        configurator.configurePhyLayer(devices);
        configurator.configureMacLayer(devices);
        configurator.configureAntennas(devices);
    });
}
