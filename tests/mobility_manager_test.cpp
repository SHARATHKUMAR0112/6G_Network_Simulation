#include <gtest/gtest.h>
#include "thz/sim.h"
#include "thz/config.h"
#include "ns3/core-module.h"
#include "ns3/mobility-module.h"
#include "ns3/node-container.h"
#include <cmath>

using namespace thz;

class MobilityManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize ns-3 time resolution
        ns3::Time::SetResolution(ns3::Time::PS);
    }
};

// Test server mobility setup
TEST_F(MobilityManagerTest, ServerMobilityAtOrigin) {
    // Create configuration
    config::SimulationConfig config = config::SimulationConfig::createNanoscale();
    
    // Create MobilityManager
    sim::MobilityManager mobilityMgr(config);
    
    // Create server nodes
    ns3::NodeContainer serverNodes;
    serverNodes.Create(1);
    
    // Setup server mobility
    mobilityMgr.setupServerMobility(serverNodes);
    
    // Verify server is at origin
    ns3::Ptr<ns3::MobilityModel> mobility = serverNodes.Get(0)->GetObject<ns3::MobilityModel>();
    ASSERT_NE(mobility, nullptr);
    
    ns3::Vector position = mobility->GetPosition();
    EXPECT_DOUBLE_EQ(position.x, 0.0);
    EXPECT_DOUBLE_EQ(position.y, 0.0);
    EXPECT_DOUBLE_EQ(position.z, 0.0);
}

// Test client mobility setup
TEST_F(MobilityManagerTest, ClientMobilityWithinRadius) {
    // Create configuration with known radius (config 20 = 18m radius)
    config::SimulationConfig config = config::SimulationConfig::createMacroscale();
    
    // Create MobilityManager
    sim::MobilityManager mobilityMgr(config);
    
    // Create client nodes
    ns3::NodeContainer clientNodes;
    clientNodes.Create(10);
    
    // Setup client mobility
    mobilityMgr.setupClientMobility(clientNodes);
    
    // Verify all clients are within the radius
    double radius = mobilityMgr.getRadius();
    EXPECT_GT(radius, 0.0);
    
    for (uint32_t i = 0; i < clientNodes.GetN(); ++i) {
        ns3::Ptr<ns3::MobilityModel> mobility = clientNodes.Get(i)->GetObject<ns3::MobilityModel>();
        ASSERT_NE(mobility, nullptr);
        
        ns3::Vector position = mobility->GetPosition();
        double distance = std::sqrt(position.x * position.x + position.y * position.y);
        
        // Distance should be within radius (with small tolerance for floating point)
        EXPECT_LE(distance, radius + 1e-6) 
            << "Node " << i << " at distance " << distance << " exceeds radius " << radius;
    }
}

// Test radius calculation for different configurations
TEST_F(MobilityManagerTest, RadiusCalculationForConfigurations) {
    // Test config 20 (radius = 18m)
    {
        config::SimulationConfig config = config::SimulationConfig::createMacroscale();
        sim::MobilityManager mobilityMgr(config);
        EXPECT_DOUBLE_EQ(mobilityMgr.getRadius(), 18.0);
    }
    
    // Test config 29 (radius = 7.5m)
    {
        config::SimulationConfig config = config::SimulationConfig::createHighDensity();
        sim::MobilityManager mobilityMgr(config);
        EXPECT_DOUBLE_EQ(mobilityMgr.getRadius(), 7.5);
    }
    
    // Test config 1 (radius = 2.7m)
    {
        config::SimulationConfig config = config::SimulationConfig::createNanoscale();
        sim::MobilityManager mobilityMgr(config);
        EXPECT_DOUBLE_EQ(mobilityMgr.getRadius(), 2.7);
    }
}

// Test mobility with same random seed produces same positions
TEST_F(MobilityManagerTest, ReproducibilityWithSameSeed) {
    // Set random seed
    ns3::RngSeedManager::SetSeed(42);
    ns3::RngSeedManager::SetRun(1);
    
    // Create configuration
    config::SimulationConfig config = config::SimulationConfig::createMacroscale();
    
    // Create MobilityManager
    sim::MobilityManager mobilityMgr(config);
    
    // Create first set of client nodes
    ns3::NodeContainer clientNodes1;
    clientNodes1.Create(5);
    mobilityMgr.setupClientMobility(clientNodes1);
    
    // Store positions
    std::vector<ns3::Vector> positions1;
    for (uint32_t i = 0; i < clientNodes1.GetN(); ++i) {
        ns3::Ptr<ns3::MobilityModel> mobility = clientNodes1.Get(i)->GetObject<ns3::MobilityModel>();
        positions1.push_back(mobility->GetPosition());
    }
    
    // Reset random seed to same value
    ns3::RngSeedManager::SetSeed(42);
    ns3::RngSeedManager::SetRun(1);
    
    // Create second set of client nodes
    ns3::NodeContainer clientNodes2;
    clientNodes2.Create(5);
    
    // Create new MobilityManager with same config
    sim::MobilityManager mobilityMgr2(config);
    mobilityMgr2.setupClientMobility(clientNodes2);
    
    // Verify positions match
    for (uint32_t i = 0; i < clientNodes2.GetN(); ++i) {
        ns3::Ptr<ns3::MobilityModel> mobility = clientNodes2.Get(i)->GetObject<ns3::MobilityModel>();
        ns3::Vector position2 = mobility->GetPosition();
        
        EXPECT_NEAR(positions1[i].x, position2.x, 1e-6) << "Node " << i << " x position mismatch";
        EXPECT_NEAR(positions1[i].y, position2.y, 1e-6) << "Node " << i << " y position mismatch";
        EXPECT_NEAR(positions1[i].z, position2.z, 1e-6) << "Node " << i << " z position mismatch";
    }
}

// Test error handling for empty node containers
TEST_F(MobilityManagerTest, ErrorOnEmptyServerNodes) {
    config::SimulationConfig config = config::SimulationConfig::createMacroscale();
    sim::MobilityManager mobilityMgr(config);
    
    ns3::NodeContainer emptyNodes;
    
    EXPECT_THROW({
        mobilityMgr.setupServerMobility(emptyNodes);
    }, thz::util::SimulationError);
}

TEST_F(MobilityManagerTest, ErrorOnEmptyClientNodes) {
    config::SimulationConfig config = config::SimulationConfig::createMacroscale();
    sim::MobilityManager mobilityMgr(config);
    
    ns3::NodeContainer emptyNodes;
    
    EXPECT_THROW({
        mobilityMgr.setupClientMobility(emptyNodes);
    }, thz::util::SimulationError);
}

// Test that mobility models are ConstantPositionMobilityModel
TEST_F(MobilityManagerTest, UsesConstantPositionMobilityModel) {
    config::SimulationConfig config = config::SimulationConfig::createMacroscale();
    sim::MobilityManager mobilityMgr(config);
    
    // Test server
    ns3::NodeContainer serverNodes;
    serverNodes.Create(1);
    mobilityMgr.setupServerMobility(serverNodes);
    
    ns3::Ptr<ns3::MobilityModel> serverMobility = serverNodes.Get(0)->GetObject<ns3::MobilityModel>();
    ASSERT_NE(serverMobility, nullptr);
    
    // Verify it's a ConstantPositionMobilityModel
    ns3::Ptr<ns3::ConstantPositionMobilityModel> constantMobility = 
        ns3::DynamicCast<ns3::ConstantPositionMobilityModel>(serverMobility);
    EXPECT_NE(constantMobility, nullptr) << "Server should use ConstantPositionMobilityModel";
    
    // Test client
    ns3::NodeContainer clientNodes;
    clientNodes.Create(1);
    mobilityMgr.setupClientMobility(clientNodes);
    
    ns3::Ptr<ns3::MobilityModel> clientMobility = clientNodes.Get(0)->GetObject<ns3::MobilityModel>();
    ASSERT_NE(clientMobility, nullptr);
    
    constantMobility = ns3::DynamicCast<ns3::ConstantPositionMobilityModel>(clientMobility);
    EXPECT_NE(constantMobility, nullptr) << "Client should use ConstantPositionMobilityModel";
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
