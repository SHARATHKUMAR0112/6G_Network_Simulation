#include <gtest/gtest.h>
#include "thz/exec.h"
#include "thz/config.h"
#include "thz/types.h"
#include "thz/exceptions.h"

using namespace thz;
using namespace thz::exec;
using namespace thz::config;

// Test fixture for SimulationExecutor tests
class SimulationExecutorTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create a basic configuration for testing
        testConfig_ = SimulationConfig::createNanoscale();
        testConfig_.setRandomSeed(12345);
    }
    
    SimulationConfig testConfig_;
};

// Test ProgressMonitor construction and basic functionality
TEST_F(SimulationExecutorTest, ProgressMonitorConstruction) {
    ProgressMonitor monitor(10.0, 10.0);
    
    EXPECT_EQ(monitor.getProgress(), 0.0);
}

// Test ProgressMonitor update
TEST_F(SimulationExecutorTest, ProgressMonitorUpdate) {
    ProgressMonitor monitor(10.0, 10.0);
    
    // Update to 1 second (10% progress)
    monitor.update(1.0);
    EXPECT_GE(monitor.getProgress(), 10.0);
    
    // Update to 5 seconds (50% progress)
    monitor.update(5.0);
    EXPECT_GE(monitor.getProgress(), 50.0);
    
    // Update to 10 seconds (100% progress)
    monitor.update(10.0);
    EXPECT_GE(monitor.getProgress(), 100.0);
}

// Test ProgressMonitor callback
TEST_F(SimulationExecutorTest, ProgressMonitorCallback) {
    ProgressMonitor monitor(10.0, 10.0);
    
    bool callbackCalled = false;
    double lastTime = 0.0;
    double lastProgress = 0.0;
    
    monitor.setCallback([&](double time, double progress) {
        callbackCalled = true;
        lastTime = time;
        lastProgress = progress;
    });
    
    // Update to trigger callback
    monitor.update(1.0);
    
    EXPECT_TRUE(callbackCalled);
    EXPECT_EQ(lastTime, 1.0);
    EXPECT_GE(lastProgress, 10.0);
}

// Test ProgressMonitor reset
TEST_F(SimulationExecutorTest, ProgressMonitorReset) {
    ProgressMonitor monitor(10.0, 10.0);
    
    monitor.update(5.0);
    EXPECT_GE(monitor.getProgress(), 50.0);
    
    monitor.reset();
    EXPECT_EQ(monitor.getProgress(), 0.0);
}

// Test SimulationExecutor construction
TEST_F(SimulationExecutorTest, SimulationExecutorConstruction) {
    SimulationExecutor executor;
    
    // Check default output directory
    EXPECT_EQ(executor.getOutputDirectory(), "./results");
}

// Test SimulationExecutor set output directory
TEST_F(SimulationExecutorTest, SimulationExecutorSetOutputDirectory) {
    SimulationExecutor executor;
    
    executor.setOutputDirectory("/tmp/test_output");
    EXPECT_EQ(executor.getOutputDirectory(), "/tmp/test_output");
}

// Test SimulationExecutor with invalid configuration
TEST_F(SimulationExecutorTest, SimulationExecutorInvalidConfiguration) {
    SimulationExecutor executor;
    
    // Create invalid configuration (node count out of range)
    SimulationConfig invalidConfig = testConfig_;
    invalidConfig.setNodeCount(0);  // Invalid: must be >= 1
    
    // Execute should fail with ConfigurationError
    ExecutionResult result = executor.execute(invalidConfig);
    
    EXPECT_EQ(result.status, ExecutionStatus::FAILED);
    EXPECT_FALSE(result.errorMessage.empty());
    EXPECT_TRUE(result.errorMessage.find("Configuration error") != std::string::npos ||
                result.errorMessage.find("Node count") != std::string::npos);
}

// Test ExecutionResult structure
TEST_F(SimulationExecutorTest, ExecutionResultStructure) {
    ExecutionResult result;
    
    // Test default values
    EXPECT_EQ(result.status, ExecutionStatus::PENDING);
    EXPECT_TRUE(result.traceFilePath.empty());
    EXPECT_TRUE(result.errorMessage.empty());
    EXPECT_EQ(result.executionTime, 0.0);
    EXPECT_TRUE(result.configHash.empty());
    
    // Test parameterized constructor
    ExecutionResult result2(ExecutionStatus::COMPLETED, "/path/to/trace.txt", 
                           "", 1.5, "abc123");
    
    EXPECT_EQ(result2.status, ExecutionStatus::COMPLETED);
    EXPECT_EQ(result2.traceFilePath, "/path/to/trace.txt");
    EXPECT_TRUE(result2.errorMessage.empty());
    EXPECT_EQ(result2.executionTime, 1.5);
    EXPECT_EQ(result2.configHash, "abc123");
}

// Note: Full integration tests that actually run simulations would require
// ns-3 and the THz module to be properly installed and configured.
// These tests focus on the execution module's structure and error handling.

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
