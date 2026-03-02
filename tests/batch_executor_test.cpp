#include <gtest/gtest.h>
#include "thz/exec.h"
#include "thz/config.h"
#include "thz/types.h"
#include <vector>

using namespace thz;
using namespace thz::exec;
using namespace thz::config;

// Test fixture for BatchExecutor tests
class BatchExecutorTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test output directory
        std::filesystem::create_directories("./test_batch_output");
    }
    
    void TearDown() override {
        // Clean up test output directory
        std::filesystem::remove_all("./test_batch_output");
    }
    
    // Helper to create a simple test configuration
    SimulationConfig createTestConfig(int nodeCount, int seed) {
        SimulationConfig config;
        config.setNodeCount(nodeCount);
        config.setPacketSize(512);
        config.setInterArrivalTime(0.1);
        config.setProtocol(MACProtocol::CSMA);
        config.setModulation(ModulationScheme::BPSK);
        config.setAntennaType(AntennaType::OMNIDIRECTIONAL);
        config.setRandomSeed(seed);
        config.setSimulationDuration(1.0);
        config.setConfiguration(1);
        return config;
    }
};

// Test BatchExecutor construction
TEST_F(BatchExecutorTest, Construction) {
    EXPECT_NO_THROW({
        BatchExecutor executor(false);  // Disable cache for testing
    });
}

// Test BatchExecutor with cache enabled
TEST_F(BatchExecutorTest, ConstructionWithCache) {
    EXPECT_NO_THROW({
        BatchExecutor executor(true);
    });
}

// Test setting output directory
TEST_F(BatchExecutorTest, SetOutputDirectory) {
    BatchExecutor executor(false);
    EXPECT_NO_THROW({
        executor.setOutputDirectory("./test_batch_output");
    });
}

// Test setting cache directory
TEST_F(BatchExecutorTest, SetCacheDirectory) {
    BatchExecutor executor(true);
    EXPECT_NO_THROW({
        executor.setCacheDirectory("./test_batch_cache");
    });
}

// Test enabling/disabling cache
TEST_F(BatchExecutorTest, SetCacheEnabled) {
    BatchExecutor executor(false);
    EXPECT_NO_THROW({
        executor.setCacheEnabled(true);
        executor.setCacheEnabled(false);
    });
}

// Test progress callback setting
TEST_F(BatchExecutorTest, SetProgressCallback) {
    BatchExecutor executor(false);
    
    int callbackCount = 0;
    auto callback = [&callbackCount](int current, int total, 
                                     const std::string& hash, 
                                     const ExecutionResult& result) {
        callbackCount++;
    };
    
    EXPECT_NO_THROW({
        executor.setProgressCallback(callback);
    });
}

// Test empty batch execution (sequential)
TEST_F(BatchExecutorTest, ExecuteSequentialEmpty) {
    BatchExecutor executor(false);
    executor.setOutputDirectory("./test_batch_output");
    
    std::vector<SimulationConfig> configs;
    
    auto results = executor.executeSequential(configs);
    
    EXPECT_TRUE(results.empty());
    
    auto summary = executor.getSummary();
    EXPECT_EQ(summary.totalRuns, 0);
    EXPECT_EQ(summary.successful, 0);
    EXPECT_EQ(summary.failed, 0);
}

// Test empty batch execution (parallel)
TEST_F(BatchExecutorTest, ExecuteParallelEmpty) {
    BatchExecutor executor(false);
    executor.setOutputDirectory("./test_batch_output");
    
    std::vector<SimulationConfig> configs;
    
    auto results = executor.executeParallel(configs, 2);
    
    EXPECT_TRUE(results.empty());
    
    auto summary = executor.getSummary();
    EXPECT_EQ(summary.totalRuns, 0);
    EXPECT_EQ(summary.successful, 0);
    EXPECT_EQ(summary.failed, 0);
}

// Test batch execution status tracking
TEST_F(BatchExecutorTest, ExecutionStatusTracking) {
    BatchExecutor executor(false);
    executor.setOutputDirectory("./test_batch_output");
    
    // Note: This test would require actual simulation execution
    // For now, we just verify the status map is accessible
    auto statusMap = executor.getExecutionStatus();
    EXPECT_TRUE(statusMap.empty());
}

// Test summary structure
TEST_F(BatchExecutorTest, SummaryStructure) {
    BatchExecutor executor(false);
    
    auto summary = executor.getSummary();
    
    // Verify initial summary values
    EXPECT_EQ(summary.totalRuns, 0);
    EXPECT_EQ(summary.successful, 0);
    EXPECT_EQ(summary.failed, 0);
    EXPECT_EQ(summary.cached, 0);
    EXPECT_EQ(summary.totalTime, 0.0);
    EXPECT_EQ(summary.averageTime, 0.0);
}

// Test BatchExecutionSummary default construction
TEST_F(BatchExecutorTest, BatchExecutionSummaryConstruction) {
    BatchExecutionSummary summary;
    
    EXPECT_EQ(summary.totalRuns, 0);
    EXPECT_EQ(summary.successful, 0);
    EXPECT_EQ(summary.failed, 0);
    EXPECT_EQ(summary.cached, 0);
    EXPECT_EQ(summary.totalTime, 0.0);
    EXPECT_EQ(summary.averageTime, 0.0);
}

// Test parallel execution with thread count
TEST_F(BatchExecutorTest, ParallelExecutionThreadCount) {
    BatchExecutor executor(false);
    executor.setOutputDirectory("./test_batch_output");
    
    std::vector<SimulationConfig> configs;
    
    // Test with explicit thread count
    EXPECT_NO_THROW({
        auto results = executor.executeParallel(configs, 4);
    });
    
    // Test with auto thread count (0 = hardware_concurrency)
    EXPECT_NO_THROW({
        auto results = executor.executeParallel(configs, 0);
    });
}

// Test progress callback invocation count
TEST_F(BatchExecutorTest, ProgressCallbackInvocationCount) {
    BatchExecutor executor(false);
    executor.setOutputDirectory("./test_batch_output");
    
    int callbackCount = 0;
    std::vector<std::string> reportedHashes;
    
    auto callback = [&](int current, int total, 
                       const std::string& hash, 
                       const ExecutionResult& result) {
        callbackCount++;
        reportedHashes.push_back(hash);
        
        // Verify progress values are reasonable
        EXPECT_GT(current, 0);
        EXPECT_LE(current, total);
        EXPECT_GT(total, 0);
    };
    
    executor.setProgressCallback(callback);
    
    // Note: Would need actual simulations to test callback invocation
    // This test verifies the callback can be set without errors
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
