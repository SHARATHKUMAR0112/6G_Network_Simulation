/**
 * @file batch_execution_test.cpp
 * @brief Integration test for batch execution functionality
 * 
 * Tests batch execution with multiple configurations:
 * - Sequential vs parallel execution
 * - Graceful failure handling
 * - Summary report generation
 * - Thread pool limits
 * 
 * Requirements: 6.1-6.8, 27.3, 27.4
 */

#include <gtest/gtest.h>
#include "thz/config.h"
#include "thz/exec.h"
#include "thz/types.h"
#include "thz/exceptions.h"
#include "thz/logger.h"
#include "src/metrics/trace_parser.h"
#include "src/metrics/metrics_calculator.h"
#include <filesystem>
#include <thread>
#include <chrono>
#include <algorithm>
#include <set>

namespace fs = std::filesystem;

class BatchExecutionIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create temporary output directory
        outputDir_ = "test_output_batch";
        cacheDir_ = "test_cache_batch";
        fs::create_directories(outputDir_);
        fs::create_directories(cacheDir_);
        
        // Initialize logger
        thz::util::Logger::getInstance().setLogLevel(thz::util::LogLevel::INFO);
    }
    
    void TearDown() override {
        // Clean up directories
        if (fs::exists(outputDir_)) {
            fs::remove_all(outputDir_);
        }
        if (fs::exists(cacheDir_)) {
            fs::remove_all(cacheDir_);
        }
    }
    
    std::string outputDir_;
    std::string cacheDir_;
    
    /**
     * @brief Create a set of diverse test configurations
     * @param count Number of configurations to create
     * @return Vector of simulation configurations
     */
    std::vector<thz::config::SimulationConfig> createTestConfigurations(int count) {
        std::vector<thz::config::SimulationConfig> configs;
        
        // Use different templates and parameters for diversity
        for (int i = 0; i < count; ++i) {
            thz::config::SimulationConfig config;
            
            // Alternate between templates
            if (i % 3 == 0) {
                config = thz::config::SimulationConfig::createNanoscale();
            } else if (i % 3 == 1) {
                config = thz::config::SimulationConfig::createMacroscale();
            } else {
                config = thz::config::SimulationConfig::createHighDensity();
            }
            
            // Set unique seed for each config
            config.setRandomSeed(1000 + i);
            
            // Use short duration for fast tests
            config.setSimulationDuration(0.5);
            
            // Vary node count slightly
            int baseNodes = config.getNodeCount();
            config.setNodeCount(std::max(2, std::min(20, baseNodes + (i % 3) - 1)));
            
            configs.push_back(config);
        }
        
        return configs;
    }
};

/**
 * Test: Sequential batch execution with 5 configurations
 * Validates: Requirements 6.1, 6.2, 6.3
 */
TEST_F(BatchExecutionIntegrationTest, SequentialExecution) {
    // Create 5 test configurations
    auto configs = createTestConfigurations(5);
    
    // Execute sequentially
    thz::exec::BatchExecutor executor(false);  // Disable cache for clean test
    executor.setOutputDirectory(outputDir_);
    
    auto results = executor.executeSequential(configs);
    
    // Verify all simulations completed
    ASSERT_EQ(results.size(), configs.size()) 
        << "Not all simulations returned results";
    
    // Verify each simulation succeeded
    for (size_t i = 0; i < configs.size(); ++i) {
        std::string configHash = configs[i].computeHash();
        ASSERT_TRUE(results.count(configHash) > 0) 
            << "Missing result for config " << i;
        
        const auto& result = results.at(configHash);
        EXPECT_EQ(result.status, thz::ExecutionStatus::COMPLETED)
            << "Config " << i << " failed: " << result.errorMessage;
        EXPECT_FALSE(result.traceFilePath.empty())
            << "Config " << i << " has no trace file path";
        EXPECT_TRUE(fs::exists(result.traceFilePath))
            << "Config " << i << " trace file does not exist: " << result.traceFilePath;
        EXPECT_GT(result.executionTime, 0.0)
            << "Config " << i << " has zero execution time";
    }
    
    // Verify summary statistics
    auto summary = executor.getSummary();
    EXPECT_EQ(summary.totalRuns, 5);
    EXPECT_EQ(summary.successful, 5);
    EXPECT_EQ(summary.failed, 0);
    EXPECT_GT(summary.totalTime, 0.0);
    EXPECT_GT(summary.averageTime, 0.0);
}

/**
 * Test: Parallel batch execution with 8 configurations
 * Validates: Requirements 6.1, 6.2, 6.3, 6.4
 */
TEST_F(BatchExecutionIntegrationTest, ParallelExecution) {
    // Create 8 test configurations
    auto configs = createTestConfigurations(8);
    
    // Execute in parallel
    thz::exec::BatchExecutor executor(false);  // Disable cache
    executor.setOutputDirectory(outputDir_);
    
    unsigned int numThreads = std::min(4u, std::thread::hardware_concurrency());
    auto results = executor.executeParallel(configs, numThreads);
    
    // Verify all simulations completed
    ASSERT_EQ(results.size(), configs.size())
        << "Not all simulations returned results";
    
    // Verify each simulation succeeded
    for (size_t i = 0; i < configs.size(); ++i) {
        std::string configHash = configs[i].computeHash();
        ASSERT_TRUE(results.count(configHash) > 0)
            << "Missing result for config " << i;
        
        const auto& result = results.at(configHash);
        EXPECT_EQ(result.status, thz::ExecutionStatus::COMPLETED)
            << "Config " << i << " failed: " << result.errorMessage;
        EXPECT_FALSE(result.traceFilePath.empty());
        EXPECT_TRUE(fs::exists(result.traceFilePath));
        EXPECT_GT(result.executionTime, 0.0);
    }
    
    // Verify summary statistics
    auto summary = executor.getSummary();
    EXPECT_EQ(summary.totalRuns, 8);
    EXPECT_EQ(summary.successful, 8);
    EXPECT_EQ(summary.failed, 0);
    EXPECT_GT(summary.totalTime, 0.0);
}

/**
 * Test: Sequential vs Parallel produces identical results
 * Validates: Requirements 6.1, 6.2, 6.3
 * Property 18: Batch Execution Preserves Individual Results
 */
TEST_F(BatchExecutionIntegrationTest, SequentialVsParallelConsistency) {
    // Create 6 test configurations with fixed seeds
    auto configs = createTestConfigurations(6);
    
    // Execute sequentially
    thz::exec::BatchExecutor seqExecutor(false);
    seqExecutor.setOutputDirectory(outputDir_ + "/sequential");
    auto seqResults = seqExecutor.executeSequential(configs);
    
    // Execute in parallel
    thz::exec::BatchExecutor parExecutor(false);
    parExecutor.setOutputDirectory(outputDir_ + "/parallel");
    auto parResults = parExecutor.executeParallel(configs, 4);
    
    // Verify same number of results
    ASSERT_EQ(seqResults.size(), parResults.size());
    
    // Parse trace files and compare
    thz::metrics::TraceParser parser;
    thz::metrics::MetricsCalculator calculator;
    
    for (const auto& config : configs) {
        std::string configHash = config.computeHash();
        
        ASSERT_TRUE(seqResults.count(configHash) > 0);
        ASSERT_TRUE(parResults.count(configHash) > 0);
        
        const auto& seqResult = seqResults.at(configHash);
        const auto& parResult = parResults.at(configHash);
        
        // Both should succeed
        ASSERT_EQ(seqResult.status, thz::ExecutionStatus::COMPLETED);
        ASSERT_EQ(parResult.status, thz::ExecutionStatus::COMPLETED);
        
        // Parse trace files
        auto seqTrace = parser.parseTraceFile(seqResult.traceFilePath);
        auto parTrace = parser.parseTraceFile(parResult.traceFilePath);
        
        // Verify same number of packets
        ASSERT_EQ(seqTrace.size(), parTrace.size())
            << "Config " << configHash << " has different trace sizes";
        
        // Verify trace files match exactly
        for (size_t i = 0; i < seqTrace.size(); ++i) {
            EXPECT_EQ(seqTrace[i].clientId, parTrace[i].clientId)
                << "Config " << configHash << " entry " << i << " clientId mismatch";
            EXPECT_EQ(seqTrace[i].packetSize, parTrace[i].packetSize)
                << "Config " << configHash << " entry " << i << " packetSize mismatch";
            EXPECT_DOUBLE_EQ(seqTrace[i].packetDelay, parTrace[i].packetDelay)
                << "Config " << configHash << " entry " << i << " packetDelay mismatch";
            EXPECT_EQ(seqTrace[i].success, parTrace[i].success)
                << "Config " << configHash << " entry " << i << " success mismatch";
            EXPECT_EQ(seqTrace[i].discard, parTrace[i].discard)
                << "Config " << configHash << " entry " << i << " discard mismatch";
        }
        
        // Calculate and compare metrics
        auto seqMetrics = calculator.calculateMetrics(seqTrace, config.getSimulationDuration());
        auto parMetrics = calculator.calculateMetrics(parTrace, config.getSimulationDuration());
        
        // Metrics should be identical since traces are identical
        EXPECT_DOUBLE_EQ(seqMetrics.throughput, parMetrics.throughput)
            << "Config " << configHash << " throughput mismatch";
        EXPECT_DOUBLE_EQ(seqMetrics.pdr, parMetrics.pdr)
            << "Config " << configHash << " PDR mismatch";
        EXPECT_DOUBLE_EQ(seqMetrics.latency.mean, parMetrics.latency.mean)
            << "Config " << configHash << " mean latency mismatch";
    }
}

/**
 * Test: Graceful failure handling with mixed valid/invalid configurations
 * Validates: Requirements 6.7, 6.8
 */
TEST_F(BatchExecutionIntegrationTest, GracefulFailureHandling) {
    std::vector<thz::config::SimulationConfig> configs;
    
    // Add 3 valid configurations
    for (int i = 0; i < 3; ++i) {
        auto config = thz::config::SimulationConfig::createNanoscale();
        config.setRandomSeed(2000 + i);
        config.setSimulationDuration(0.5);
        configs.push_back(config);
    }
    
    // Add 2 invalid configurations (will fail validation)
    auto invalidConfig1 = thz::config::SimulationConfig::createNanoscale();
    invalidConfig1.setNodeCount(-5);  // Invalid
    invalidConfig1.setRandomSeed(3000);
    configs.push_back(invalidConfig1);
    
    auto invalidConfig2 = thz::config::SimulationConfig::createNanoscale();
    invalidConfig2.setPacketSize(5000);  // Invalid (too large)
    invalidConfig2.setRandomSeed(3001);
    configs.push_back(invalidConfig2);
    
    // Execute batch
    thz::exec::BatchExecutor executor(false);
    executor.setOutputDirectory(outputDir_);
    
    auto results = executor.executeSequential(configs);
    
    // Verify all configs have results (even failed ones)
    ASSERT_EQ(results.size(), configs.size());
    
    // Verify first 3 succeeded
    for (int i = 0; i < 3; ++i) {
        std::string configHash = configs[i].computeHash();
        ASSERT_TRUE(results.count(configHash) > 0);
        EXPECT_EQ(results.at(configHash).status, thz::ExecutionStatus::COMPLETED)
            << "Valid config " << i << " should succeed";
    }
    
    // Verify last 2 failed
    for (int i = 3; i < 5; ++i) {
        std::string configHash = configs[i].computeHash();
        ASSERT_TRUE(results.count(configHash) > 0);
        EXPECT_EQ(results.at(configHash).status, thz::ExecutionStatus::FAILED)
            << "Invalid config " << i << " should fail";
        EXPECT_FALSE(results.at(configHash).errorMessage.empty())
            << "Failed config " << i << " should have error message";
    }
    
    // Verify summary reflects mixed results
    auto summary = executor.getSummary();
    EXPECT_EQ(summary.totalRuns, 5);
    EXPECT_EQ(summary.successful, 3);
    EXPECT_EQ(summary.failed, 2);
}

/**
 * Test: Summary report contains correct statistics
 * Validates: Requirements 6.8, 27.3, 27.4
 */
TEST_F(BatchExecutionIntegrationTest, SummaryReportStatistics) {
    // Create 10 configurations
    auto configs = createTestConfigurations(10);
    
    thz::exec::BatchExecutor executor(false);
    executor.setOutputDirectory(outputDir_);
    
    auto startTime = std::chrono::high_resolution_clock::now();
    auto results = executor.executeSequential(configs);
    auto endTime = std::chrono::high_resolution_clock::now();
    
    double measuredTime = std::chrono::duration<double>(endTime - startTime).count();
    
    // Get summary
    auto summary = executor.getSummary();
    
    // Verify counts
    EXPECT_EQ(summary.totalRuns, 10);
    EXPECT_EQ(summary.successful, 10);
    EXPECT_EQ(summary.failed, 0);
    EXPECT_EQ(summary.cached, 0);  // Cache disabled
    
    // Verify timing
    EXPECT_GT(summary.totalTime, 0.0);
    EXPECT_GT(summary.averageTime, 0.0);
    EXPECT_DOUBLE_EQ(summary.averageTime, summary.totalTime / summary.totalRuns);
    
    // Verify total time is reasonable (within 20% of measured time)
    EXPECT_NEAR(summary.totalTime, measuredTime, measuredTime * 0.2)
        << "Summary total time should be close to measured time";
    
    // Verify execution status map
    auto statusMap = executor.getExecutionStatus();
    EXPECT_EQ(statusMap.size(), configs.size());
    
    for (const auto& config : configs) {
        std::string configHash = config.computeHash();
        ASSERT_TRUE(statusMap.count(configHash) > 0);
        EXPECT_EQ(statusMap.at(configHash), thz::ExecutionStatus::COMPLETED);
    }
}

/**
 * Test: Thread pool limits concurrent execution to CPU cores
 * Validates: Requirements 6.5
 */
TEST_F(BatchExecutionIntegrationTest, ThreadPoolLimits) {
    // Create many configurations to ensure parallelism
    auto configs = createTestConfigurations(12);
    
    // Test with maxThreads = 0 (should use hardware_concurrency)
    thz::exec::BatchExecutor executor1(false);
    executor1.setOutputDirectory(outputDir_ + "/auto_threads");
    
    auto results1 = executor1.executeParallel(configs, 0);
    EXPECT_EQ(results1.size(), configs.size());
    
    // Test with explicit thread limit
    unsigned int explicitThreads = 2;
    thz::exec::BatchExecutor executor2(false);
    executor2.setOutputDirectory(outputDir_ + "/limited_threads");
    
    auto results2 = executor2.executeParallel(configs, explicitThreads);
    EXPECT_EQ(results2.size(), configs.size());
    
    // Both should produce valid results
    for (const auto& config : configs) {
        std::string configHash = config.computeHash();
        EXPECT_TRUE(results1.count(configHash) > 0);
        EXPECT_TRUE(results2.count(configHash) > 0);
        EXPECT_EQ(results1.at(configHash).status, thz::ExecutionStatus::COMPLETED);
        EXPECT_EQ(results2.at(configHash).status, thz::ExecutionStatus::COMPLETED);
    }
    
    // Verify hardware_concurrency is respected
    unsigned int hwThreads = std::thread::hardware_concurrency();
    EXPECT_GT(hwThreads, 0) << "hardware_concurrency should return positive value";
    
    // Note: We can't directly verify thread pool size, but we verify all results are correct
    // The implementation should limit concurrent threads appropriately
}

/**
 * Test: Progress monitoring during batch execution
 * Validates: Requirements 27.3, 27.4
 */
TEST_F(BatchExecutionIntegrationTest, ProgressMonitoring) {
    auto configs = createTestConfigurations(5);
    
    // Track progress callbacks
    std::vector<int> progressIndices;
    std::vector<std::string> progressHashes;
    std::set<thz::ExecutionStatus> progressStatuses;
    
    thz::exec::BatchExecutor executor(false);
    executor.setOutputDirectory(outputDir_);
    
    // Set progress callback
    executor.setProgressCallback(
        [&](int current, int total, const std::string& hash, const thz::ExecutionResult& result) {
            progressIndices.push_back(current);
            progressHashes.push_back(hash);
            progressStatuses.insert(result.status);
            
            // Verify progress parameters
            EXPECT_GT(current, 0) << "Current index should be positive";
            EXPECT_LE(current, total) << "Current should not exceed total";
            EXPECT_EQ(total, 5) << "Total should match config count";
            EXPECT_FALSE(hash.empty()) << "Config hash should not be empty";
        }
    );
    
    auto results = executor.executeSequential(configs);
    
    // Verify progress was reported for all simulations
    EXPECT_EQ(progressIndices.size(), 5) << "Should have 5 progress reports";
    
    // Verify progress indices are sequential
    for (size_t i = 0; i < progressIndices.size(); ++i) {
        EXPECT_EQ(progressIndices[i], static_cast<int>(i + 1))
            << "Progress index " << i << " should be " << (i + 1);
    }
    
    // Verify all config hashes were reported
    EXPECT_EQ(progressHashes.size(), 5);
    for (const auto& config : configs) {
        std::string configHash = config.computeHash();
        EXPECT_TRUE(std::find(progressHashes.begin(), progressHashes.end(), configHash) 
                    != progressHashes.end())
            << "Config hash " << configHash << " not reported in progress";
    }
    
    // Verify all statuses were COMPLETED
    EXPECT_EQ(progressStatuses.size(), 1);
    EXPECT_TRUE(progressStatuses.count(thz::ExecutionStatus::COMPLETED) > 0);
}

/**
 * Test: Cache integration with batch execution
 * Validates: Requirements 6.1, 6.2, 7.1, 7.2, 7.3
 */
TEST_F(BatchExecutionIntegrationTest, CacheIntegration) {
    auto configs = createTestConfigurations(5);
    
    // First run: populate cache
    thz::exec::BatchExecutor executor1(true);  // Enable cache
    executor1.setOutputDirectory(outputDir_);
    executor1.setCacheDirectory(cacheDir_);
    
    auto results1 = executor1.executeSequential(configs);
    auto summary1 = executor1.getSummary();
    
    EXPECT_EQ(summary1.totalRuns, 5);
    EXPECT_EQ(summary1.successful, 5);
    EXPECT_EQ(summary1.cached, 0);  // First run, nothing cached
    
    // Second run: should use cache
    thz::exec::BatchExecutor executor2(true);  // Enable cache
    executor2.setOutputDirectory(outputDir_);
    executor2.setCacheDirectory(cacheDir_);
    
    auto results2 = executor2.executeSequential(configs);
    auto summary2 = executor2.getSummary();
    
    EXPECT_EQ(summary2.totalRuns, 5);
    EXPECT_EQ(summary2.successful, 5);
    EXPECT_EQ(summary2.cached, 5);  // All should be cached
    
    // Verify cached results match original results
    for (const auto& config : configs) {
        std::string configHash = config.computeHash();
        ASSERT_TRUE(results1.count(configHash) > 0);
        ASSERT_TRUE(results2.count(configHash) > 0);
        
        const auto& result1 = results1.at(configHash);
        const auto& result2 = results2.at(configHash);
        
        // Status should be CACHED for second run
        EXPECT_EQ(result2.status, thz::ExecutionStatus::CACHED);
        
        // Trace file paths should match
        EXPECT_EQ(result1.traceFilePath, result2.traceFilePath);
        
        // Config hashes should match
        EXPECT_EQ(result1.configHash, result2.configHash);
    }
    
    // Verify second run was much faster (cached results)
    EXPECT_LT(summary2.totalTime, summary1.totalTime * 0.5)
        << "Cached run should be significantly faster";
}

/**
 * Test: Parallel execution with different thread counts
 * Validates: Requirements 6.4, 6.5
 */
TEST_F(BatchExecutionIntegrationTest, ParallelExecutionThreadCounts) {
    auto configs = createTestConfigurations(8);
    
    // Test with 1 thread (essentially sequential)
    thz::exec::BatchExecutor executor1(false);
    executor1.setOutputDirectory(outputDir_ + "/threads_1");
    auto results1 = executor1.executeParallel(configs, 1);
    
    // Test with 2 threads
    thz::exec::BatchExecutor executor2(false);
    executor2.setOutputDirectory(outputDir_ + "/threads_2");
    auto results2 = executor2.executeParallel(configs, 2);
    
    // Test with 4 threads
    thz::exec::BatchExecutor executor4(false);
    executor4.setOutputDirectory(outputDir_ + "/threads_4");
    auto results4 = executor4.executeParallel(configs, 4);
    
    // All should produce same number of results
    EXPECT_EQ(results1.size(), configs.size());
    EXPECT_EQ(results2.size(), configs.size());
    EXPECT_EQ(results4.size(), configs.size());
    
    // All should succeed
    for (const auto& config : configs) {
        std::string configHash = config.computeHash();
        EXPECT_EQ(results1.at(configHash).status, thz::ExecutionStatus::COMPLETED);
        EXPECT_EQ(results2.at(configHash).status, thz::ExecutionStatus::COMPLETED);
        EXPECT_EQ(results4.at(configHash).status, thz::ExecutionStatus::COMPLETED);
    }
    
    // Verify results are consistent across thread counts
    thz::metrics::TraceParser parser;
    for (const auto& config : configs) {
        std::string configHash = config.computeHash();
        
        auto trace1 = parser.parseTraceFile(results1.at(configHash).traceFilePath);
        auto trace2 = parser.parseTraceFile(results2.at(configHash).traceFilePath);
        auto trace4 = parser.parseTraceFile(results4.at(configHash).traceFilePath);
        
        // All should have same number of packets
        EXPECT_EQ(trace1.size(), trace2.size()) << "Config " << configHash;
        EXPECT_EQ(trace1.size(), trace4.size()) << "Config " << configHash;
    }
}

/**
 * Test: Large batch execution (stress test)
 * Validates: Requirements 6.1-6.8
 */
TEST_F(BatchExecutionIntegrationTest, LargeBatchExecution) {
    // Create 20 configurations for stress test
    auto configs = createTestConfigurations(20);
    
    thz::exec::BatchExecutor executor(false);
    executor.setOutputDirectory(outputDir_);
    
    // Execute in parallel with limited threads
    unsigned int maxThreads = std::min(4u, std::thread::hardware_concurrency());
    auto results = executor.executeParallel(configs, maxThreads);
    
    // Verify all completed
    EXPECT_EQ(results.size(), configs.size());
    
    int successCount = 0;
    for (const auto& [hash, result] : results) {
        if (result.status == thz::ExecutionStatus::COMPLETED) {
            successCount++;
            EXPECT_TRUE(fs::exists(result.traceFilePath));
            EXPECT_GT(result.executionTime, 0.0);
        }
    }
    
    EXPECT_EQ(successCount, 20) << "All simulations should succeed";
    
    // Verify summary
    auto summary = executor.getSummary();
    EXPECT_EQ(summary.totalRuns, 20);
    EXPECT_EQ(summary.successful, 20);
    EXPECT_EQ(summary.failed, 0);
    EXPECT_GT(summary.totalTime, 0.0);
    EXPECT_GT(summary.averageTime, 0.0);
}

/**
 * Test: Execution status tracking
 * Validates: Requirements 6.6
 */
TEST_F(BatchExecutionIntegrationTest, ExecutionStatusTracking) {
    auto configs = createTestConfigurations(5);
    
    thz::exec::BatchExecutor executor(false);
    executor.setOutputDirectory(outputDir_);
    
    // Before execution, status map should be empty
    EXPECT_TRUE(executor.getExecutionStatus().empty());
    
    // Execute
    auto results = executor.executeSequential(configs);
    
    // After execution, status map should have all configs
    auto statusMap = executor.getExecutionStatus();
    EXPECT_EQ(statusMap.size(), configs.size());
    
    // Verify each config has correct status
    for (const auto& config : configs) {
        std::string configHash = config.computeHash();
        ASSERT_TRUE(statusMap.count(configHash) > 0)
            << "Status map missing config " << configHash;
        EXPECT_EQ(statusMap.at(configHash), thz::ExecutionStatus::COMPLETED)
            << "Config " << configHash << " should be COMPLETED";
    }
    
    // Verify status matches result status
    for (const auto& [hash, status] : statusMap) {
        ASSERT_TRUE(results.count(hash) > 0);
        EXPECT_EQ(status, results.at(hash).status);
    }
}
