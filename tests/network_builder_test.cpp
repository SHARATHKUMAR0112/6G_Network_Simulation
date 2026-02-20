#include <gtest/gtest.h>
#include "thz/sim.h"
#include "thz/config.h"
#include "thz/exceptions.h"

using namespace thz;

/**
 * @brief Test fixture for NetworkBuilder tests
 */
class NetworkBuilderTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create a basic configuration for testing
        config_ = config::SimulationConfig::createNanoscale();
        config_.setNodeCount(5);  // Use small number for testing
        config_.setConfiguration(20);  // Use configuration 20
    }
    
    config::SimulationConfig config_;
};

/**
 * @brief Test that NetworkBuilder can be constructed with a valid configuration
 */
TEST_F(NetworkBuilderTest, ConstructorWithValidConfig) {
    EXPECT_NO_THROW({
        sim::NetworkBuilder builder(config_);
    });
}

/**
 * @brief Test node creation
 */
TEST_F(NetworkBuilderTest, CreateNodes) {
    sim::NetworkBuilder builder(config_);
    
    // Create nodes
    builder.createNodes();
    
    // Verify server nodes (should be 1)
    EXPECT_EQ(builder.getServerNodes().GetN(), 1);
    
    // Verify client nodes (should match configuration)
    EXPECT_EQ(builder.getClientNodes().GetN(), config_.getNodeCount());
    
    // Verify all nodes container
    EXPECT_EQ(builder.getAllNodes().GetN(), 1 + config_.getNodeCount());
}

/**
 * @brief Test channel setup
 */
TEST_F(NetworkBuilderTest, SetupChannel) {
    sim::NetworkBuilder builder(config_);
    
    // Setup channel
    EXPECT_NO_THROW({
        builder.setupChannel();
    });
    
    // Verify channel was created
    EXPECT_NE(builder.getChannel(), nullptr);
}

/**
 * @brief Test internet stack installation
 */
TEST_F(NetworkBuilderTest, InstallInternetStack) {
    sim::NetworkBuilder builder(config_);
    
    // Create nodes first
    builder.createNodes();
    
    // Install internet stack
    EXPECT_NO_THROW({
        builder.installInternetStack();
    });
}

/**
 * @brief Test that assignAddresses throws when no devices exist
 */
TEST_F(NetworkBuilderTest, AssignAddressesWithoutDevices) {
    sim::NetworkBuilder builder(config_);
    
    // Create nodes and install internet stack
    builder.createNodes();
    builder.installInternetStack();
    
    // Attempting to assign addresses without devices should throw
    EXPECT_THROW({
        builder.assignAddresses();
    }, util::SimulationError);
}

/**
 * @brief Test node count variations
 */
TEST_F(NetworkBuilderTest, VariousNodeCounts) {
    std::vector<int> nodeCounts = {1, 10, 25, 50};
    
    for (int count : nodeCounts) {
        config_.setNodeCount(count);
        sim::NetworkBuilder builder(config_);
        
        builder.createNodes();
        
        EXPECT_EQ(builder.getServerNodes().GetN(), 1);
        EXPECT_EQ(builder.getClientNodes().GetN(), count);
        EXPECT_EQ(builder.getAllNodes().GetN(), 1 + count);
    }
}

/**
 * @brief Test configuration 1 vs configuration 20 (different bandwidths)
 */
TEST_F(NetworkBuilderTest, DifferentConfigurations) {
    // Test configuration 1 (90 GHz bandwidth)
    config_.setConfiguration(1);
    sim::NetworkBuilder builder1(config_);
    EXPECT_NO_THROW({
        builder1.setupChannel();
    });
    EXPECT_NE(builder1.getChannel(), nullptr);
    
    // Test configuration 20 (69.12 GHz bandwidth)
    config_.setConfiguration(20);
    sim::NetworkBuilder builder2(config_);
    EXPECT_NO_THROW({
        builder2.setupChannel();
    });
    EXPECT_NE(builder2.getChannel(), nullptr);
}

/**
 * @brief Test complete network setup sequence (without PHY/MAC)
 * 
 * This test verifies the basic network setup steps that don't require
 * PHY/MAC configuration (which will be added in later tasks).
 */
TEST_F(NetworkBuilderTest, CompleteBasicSetup) {
    sim::NetworkBuilder builder(config_);
    
    // Step 1: Create nodes
    EXPECT_NO_THROW({
        builder.createNodes();
    });
    EXPECT_EQ(builder.getServerNodes().GetN(), 1);
    EXPECT_EQ(builder.getClientNodes().GetN(), config_.getNodeCount());
    
    // Step 2: Setup channel
    EXPECT_NO_THROW({
        builder.setupChannel();
    });
    EXPECT_NE(builder.getChannel(), nullptr);
    
    // Step 3: Install internet stack
    EXPECT_NO_THROW({
        builder.installInternetStack();
    });
    
    // Note: assignAddresses() and populateARPCache() require devices to be created,
    // which happens in NodeConfigurator (Task 7). These will be tested in integration tests.
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
