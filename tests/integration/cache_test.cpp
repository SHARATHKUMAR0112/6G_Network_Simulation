/**
 * @file cache_test.cpp
 * @brief Integration test for ResultCache functionality
 * 
 * Tests cache operations:
 * - Cache hit scenario: run simulation, cache result, run again, verify cached result used
 * - Cache miss scenario: query non-existent config hash
 * - Cache invalidation: store result, invalidate, verify cache miss on next query
 * - Cache persistence: store results, restart application, verify cache still accessible
 * - Cache verification: corrupt cached file, verify cache detects and invalidates
 * 
 * Requirements: 7.1-7.6
 */

#include <gtest/gtest.h>
#include "thz/config.h"
#include "thz/exec.h"
#include "thz/types.h"
#include "thz/exceptions.h"
#include "thz/logger.h"
#include <filesystem>
#include <fstream>
#include <thread>
#include <chrono>

namespace fs = std::filesystem;

class CacheIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create temporary directories
        outputDir_ = "test_output_cache";
        cacheDir_ = "test_cache";
        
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
    
    /**
     * Helper: Create a simple test configuration
     */
    thz::config::SimulationConfig createTestConfig(int seed = 12345) {
        auto config = thz::config::SimulationConfig::createNanoscale();
        config.setRandomSeed(seed);
        config.setSimulationDuration(0.5);  // Short duration for fast test
        return config;
    }
    
    /**
     * Helper: Execute simulation and return result
     */
    thz::ExecutionResult executeSimulation(const thz::config::SimulationConfig& config) {
        thz::exec::SimulationExecutor executor;
        executor.setOutputDirectory(outputDir_);
        return executor.execute(config);
    }
    
    std::string outputDir_;
    std::string cacheDir_;
};

/**
 * Test cache miss scenario: query non-existent config hash
 * 
 * Validates:
 * - Requirement 7.3: When simulation is requested, cache checks for existing results
 * - Cache returns empty optional for non-existent hash
 */
TEST_F(CacheIntegrationTest, CacheMissScenario) {
    thz::exec::ResultCache cache(cacheDir_);
    
    // Query non-existent hash
    std::string nonExistentHash = "nonexistent_hash_12345";
    auto result = cache.checkCache(nonExistentHash);
    
    // Verify cache miss
    EXPECT_FALSE(result.has_value()) << "Cache should return empty for non-existent hash";
    
    // Verify cache is empty
    EXPECT_EQ(cache.size(), 0) << "Cache should be empty";
    EXPECT_TRUE(cache.empty()) << "Cache should report as empty";
}

/**
 * Test cache hit scenario: run simulation, cache result, run again, verify cached result used
 * 
 * Validates:
 * - Requirement 7.2: When simulation completes, cache stores results indexed by config hash
 * - Requirement 7.3: When simulation is requested, cache checks for existing results
 * - Requirement 7.4: When cached results exist, cache offers to use cached data
 */
TEST_F(CacheIntegrationTest, CacheHitScenario) {
    // Step 1: Create configuration and execute simulation
    auto config = createTestConfig();
    auto result1 = executeSimulation(config);
    
    ASSERT_EQ(result1.status, thz::ExecutionStatus::COMPLETED);
    ASSERT_FALSE(result1.traceFilePath.empty());
    
    std::string configHash = config.computeHash();
    
    // Step 2: Store result in cache
    thz::exec::ResultCache cache(cacheDir_);
    ASSERT_NO_THROW(cache.storeResult(configHash, result1));
    
    // Verify cache has one entry
    EXPECT_EQ(cache.size(), 1) << "Cache should have one entry";
    EXPECT_FALSE(cache.empty()) << "Cache should not be empty";
    
    // Step 3: Query cache for same configuration
    auto cachedResult = cache.checkCache(configHash);
    
    // Verify cache hit
    ASSERT_TRUE(cachedResult.has_value()) << "Cache should return result for stored hash";
    
    // Verify cached result matches original
    EXPECT_EQ(cachedResult->status, thz::ExecutionStatus::CACHED) 
        << "Cached result should have CACHED status";
    EXPECT_EQ(cachedResult->traceFilePath, result1.traceFilePath) 
        << "Cached trace file path should match original";
    EXPECT_EQ(cachedResult->configHash, result1.configHash) 
        << "Cached config hash should match original";
    EXPECT_DOUBLE_EQ(cachedResult->executionTime, result1.executionTime) 
        << "Cached execution time should match original";
    
    // Step 4: Verify trace file still exists
    EXPECT_TRUE(fs::exists(cachedResult->traceFilePath)) 
        << "Cached trace file should exist";
}

/**
 * Test cache invalidation: store result, invalidate, verify cache miss on next query
 * 
 * Validates:
 * - Requirement 7.6: Cache supports cache invalidation and forced re-execution
 */
TEST_F(CacheIntegrationTest, CacheInvalidationScenario) {
    // Step 1: Execute simulation and cache result
    auto config = createTestConfig();
    auto result = executeSimulation(config);
    
    ASSERT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
    
    std::string configHash = config.computeHash();
    std::string traceFilePath = result.traceFilePath;
    
    thz::exec::ResultCache cache(cacheDir_);
    cache.storeResult(configHash, result);
    
    // Verify cache hit before invalidation
    auto cachedResult = cache.checkCache(configHash);
    ASSERT_TRUE(cachedResult.has_value()) << "Cache should have entry before invalidation";
    
    // Step 2: Invalidate cache entry (without deleting trace file)
    ASSERT_NO_THROW(cache.invalidateCache(configHash, false));
    
    // Step 3: Verify cache miss after invalidation
    auto resultAfterInvalidation = cache.checkCache(configHash);
    EXPECT_FALSE(resultAfterInvalidation.has_value()) 
        << "Cache should return empty after invalidation";
    
    // Verify cache is empty
    EXPECT_EQ(cache.size(), 0) << "Cache should be empty after invalidation";
    
    // Verify trace file still exists (we didn't delete it)
    EXPECT_TRUE(fs::exists(traceFilePath)) 
        << "Trace file should still exist after invalidation without deletion";
    
    // Step 4: Test invalidation with trace file deletion
    cache.storeResult(configHash, result);
    ASSERT_TRUE(cache.checkCache(configHash).has_value()) 
        << "Cache should have entry after re-storing";
    
    ASSERT_NO_THROW(cache.invalidateCache(configHash, true));
    
    // Verify cache miss
    EXPECT_FALSE(cache.checkCache(configHash).has_value()) 
        << "Cache should return empty after invalidation with deletion";
    
    // Verify trace file was deleted
    EXPECT_FALSE(fs::exists(traceFilePath)) 
        << "Trace file should be deleted after invalidation with deletion flag";
}

/**
 * Test cache persistence: store results, restart application, verify cache still accessible
 * 
 * Validates:
 * - Requirement 7.1: Cache implements storage using map indexed by configuration hash
 * - Cache persists to JSON file for persistence across runs
 */
TEST_F(CacheIntegrationTest, CachePersistenceScenario) {
    std::string configHash;
    std::string traceFilePath;
    double executionTime;
    
    // Step 1: Execute simulation and cache result in first cache instance
    {
        auto config = createTestConfig();
        auto result = executeSimulation(config);
        
        ASSERT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
        
        configHash = config.computeHash();
        traceFilePath = result.traceFilePath;
        executionTime = result.executionTime;
        
        thz::exec::ResultCache cache1(cacheDir_);
        cache1.storeResult(configHash, result);
        
        // Verify cache has entry
        EXPECT_EQ(cache1.size(), 1) << "First cache instance should have one entry";
        
        // Cache1 goes out of scope, should save to disk
    }
    
    // Step 2: Create new cache instance (simulates application restart)
    {
        thz::exec::ResultCache cache2(cacheDir_);
        
        // Verify cache loaded from disk
        EXPECT_EQ(cache2.size(), 1) << "Second cache instance should load one entry from disk";
        
        // Step 3: Query cache for stored configuration
        auto cachedResult = cache2.checkCache(configHash);
        
        // Verify cache hit
        ASSERT_TRUE(cachedResult.has_value()) 
            << "Cache should return result after restart";
        
        // Verify cached result matches original
        EXPECT_EQ(cachedResult->status, thz::ExecutionStatus::CACHED) 
            << "Cached result should have CACHED status";
        EXPECT_EQ(cachedResult->traceFilePath, traceFilePath) 
            << "Cached trace file path should match original";
        EXPECT_EQ(cachedResult->configHash, configHash) 
            << "Cached config hash should match original";
        EXPECT_DOUBLE_EQ(cachedResult->executionTime, executionTime) 
            << "Cached execution time should match original";
    }
    
    // Step 4: Verify cache index file exists
    std::string cacheIndexFile = cacheDir_ + "/cache_index.json";
    EXPECT_TRUE(fs::exists(cacheIndexFile)) 
        << "Cache index file should exist";
    
    // Verify cache index file is valid JSON
    std::ifstream indexFile(cacheIndexFile);
    ASSERT_TRUE(indexFile.is_open()) << "Should be able to open cache index file";
    
    std::string indexContent((std::istreambuf_iterator<char>(indexFile)),
                             std::istreambuf_iterator<char>());
    EXPECT_FALSE(indexContent.empty()) << "Cache index file should not be empty";
    EXPECT_NE(indexContent.find(configHash), std::string::npos) 
        << "Cache index should contain config hash";
}

/**
 * Test cache verification: corrupt cached file, verify cache detects and invalidates
 * 
 * Validates:
 * - Requirement 7.5: Cache verifies cache validity before returning cached results
 * - Cache detects corrupted trace files and invalidates them
 */
TEST_F(CacheIntegrationTest, CacheVerificationScenario) {
    // Step 1: Execute simulation and cache result
    auto config = createTestConfig();
    auto result = executeSimulation(config);
    
    ASSERT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
    
    std::string configHash = config.computeHash();
    std::string traceFilePath = result.traceFilePath;
    
    thz::exec::ResultCache cache(cacheDir_);
    cache.storeResult(configHash, result);
    
    // Verify cache hit before corruption
    auto cachedResult = cache.checkCache(configHash);
    ASSERT_TRUE(cachedResult.has_value()) << "Cache should have entry before corruption";
    
    // Step 2: Verify cache entry is valid
    EXPECT_TRUE(cache.verifyCache(configHash)) 
        << "Cache should verify as valid before corruption";
    
    // Step 3: Corrupt the trace file (make it empty)
    {
        std::ofstream corruptFile(traceFilePath, std::ios::trunc);
        corruptFile.close();
    }
    
    // Verify file is now empty
    ASSERT_EQ(fs::file_size(traceFilePath), 0) << "Trace file should be empty after corruption";
    
    // Step 4: Verify cache detects corruption
    EXPECT_FALSE(cache.verifyCache(configHash)) 
        << "Cache should detect corrupted trace file";
    
    // Step 5: Query cache - should detect corruption and return cache miss
    auto resultAfterCorruption = cache.checkCache(configHash);
    EXPECT_FALSE(resultAfterCorruption.has_value()) 
        << "Cache should return empty for corrupted entry";
    
    // Verify cache automatically invalidated the corrupted entry
    EXPECT_EQ(cache.size(), 0) 
        << "Cache should automatically invalidate corrupted entry";
}

/**
 * Test cache verification: missing trace file
 * 
 * Validates:
 * - Requirement 7.5: Cache verifies cache validity before returning cached results
 * - Cache detects missing trace files and invalidates them
 */
TEST_F(CacheIntegrationTest, CacheVerificationMissingFile) {
    // Step 1: Execute simulation and cache result
    auto config = createTestConfig();
    auto result = executeSimulation(config);
    
    ASSERT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
    
    std::string configHash = config.computeHash();
    std::string traceFilePath = result.traceFilePath;
    
    thz::exec::ResultCache cache(cacheDir_);
    cache.storeResult(configHash, result);
    
    // Verify cache hit before deletion
    ASSERT_TRUE(cache.checkCache(configHash).has_value());
    
    // Step 2: Delete the trace file
    fs::remove(traceFilePath);
    ASSERT_FALSE(fs::exists(traceFilePath)) << "Trace file should be deleted";
    
    // Step 3: Verify cache detects missing file
    EXPECT_FALSE(cache.verifyCache(configHash)) 
        << "Cache should detect missing trace file";
    
    // Step 4: Query cache - should detect missing file and return cache miss
    auto resultAfterDeletion = cache.checkCache(configHash);
    EXPECT_FALSE(resultAfterDeletion.has_value()) 
        << "Cache should return empty for missing trace file";
    
    // Verify cache automatically invalidated the entry
    EXPECT_EQ(cache.size(), 0) 
        << "Cache should automatically invalidate entry with missing file";
}

/**
 * Test cache clear: clear all cache entries
 * 
 * Validates:
 * - Cache supports clearing all entries
 * - Optional deletion of trace files
 */
TEST_F(CacheIntegrationTest, CacheClearScenario) {
    // Step 1: Execute multiple simulations and cache results
    std::vector<std::string> configHashes;
    std::vector<std::string> traceFilePaths;
    
    for (int seed = 100; seed < 105; ++seed) {
        auto config = createTestConfig(seed);
        auto result = executeSimulation(config);
        
        ASSERT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
        
        configHashes.push_back(config.computeHash());
        traceFilePaths.push_back(result.traceFilePath);
    }
    
    thz::exec::ResultCache cache(cacheDir_);
    
    // Store all results
    for (size_t i = 0; i < configHashes.size(); ++i) {
        auto config = createTestConfig(100 + i);
        auto result = executeSimulation(config);
        cache.storeResult(configHashes[i], result);
    }
    
    // Verify cache has all entries
    EXPECT_EQ(cache.size(), configHashes.size()) 
        << "Cache should have all entries";
    
    // Step 2: Clear cache without deleting trace files
    ASSERT_NO_THROW(cache.clearCache(false));
    
    // Verify cache is empty
    EXPECT_EQ(cache.size(), 0) << "Cache should be empty after clear";
    EXPECT_TRUE(cache.empty()) << "Cache should report as empty";
    
    // Verify trace files still exist
    for (const auto& path : traceFilePaths) {
        EXPECT_TRUE(fs::exists(path)) 
            << "Trace file should still exist after clear without deletion: " << path;
    }
    
    // Step 3: Re-populate cache and clear with trace file deletion
    for (size_t i = 0; i < configHashes.size(); ++i) {
        auto config = createTestConfig(100 + i);
        auto result = executeSimulation(config);
        cache.storeResult(configHashes[i], result);
    }
    
    EXPECT_EQ(cache.size(), configHashes.size()) 
        << "Cache should be re-populated";
    
    ASSERT_NO_THROW(cache.clearCache(true));
    
    // Verify cache is empty
    EXPECT_EQ(cache.size(), 0) << "Cache should be empty after clear with deletion";
    
    // Verify trace files were deleted
    for (const auto& path : traceFilePaths) {
        EXPECT_FALSE(fs::exists(path)) 
            << "Trace file should be deleted after clear with deletion: " << path;
    }
}

/**
 * Test multiple cache entries with different configurations
 * 
 * Validates:
 * - Cache can store multiple entries
 * - Each entry is correctly indexed by config hash
 * - Cache hits and misses work correctly with multiple entries
 */
TEST_F(CacheIntegrationTest, MultipleCacheEntries) {
    thz::exec::ResultCache cache(cacheDir_);
    
    // Create and cache multiple configurations
    std::map<std::string, thz::ExecutionResult> expectedResults;
    
    for (int seed = 200; seed < 205; ++seed) {
        auto config = createTestConfig(seed);
        auto result = executeSimulation(config);
        
        ASSERT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
        
        std::string configHash = config.computeHash();
        cache.storeResult(configHash, result);
        expectedResults[configHash] = result;
    }
    
    // Verify cache has all entries
    EXPECT_EQ(cache.size(), expectedResults.size()) 
        << "Cache should have all entries";
    
    // Verify each entry can be retrieved correctly
    for (const auto& [hash, expectedResult] : expectedResults) {
        auto cachedResult = cache.checkCache(hash);
        
        ASSERT_TRUE(cachedResult.has_value()) 
            << "Cache should return result for hash: " << hash;
        
        EXPECT_EQ(cachedResult->status, thz::ExecutionStatus::CACHED);
        EXPECT_EQ(cachedResult->traceFilePath, expectedResult.traceFilePath);
        EXPECT_EQ(cachedResult->configHash, expectedResult.configHash);
    }
    
    // Verify cache miss for non-existent hash
    auto missResult = cache.checkCache("non_existent_hash");
    EXPECT_FALSE(missResult.has_value()) 
        << "Cache should return empty for non-existent hash";
}

/**
 * Test cache with batch execution
 * 
 * Validates:
 * - Cache integrates correctly with BatchExecutor
 * - Cached results are used when available
 * - Cache reduces execution time for repeated configurations
 */
TEST_F(CacheIntegrationTest, CacheWithBatchExecution) {
    // Step 1: Create multiple configurations
    std::vector<thz::config::SimulationConfig> configs;
    for (int seed = 300; seed < 303; ++seed) {
        configs.push_back(createTestConfig(seed));
    }
    
    // Step 2: Execute batch with caching enabled
    thz::exec::BatchExecutor batchExecutor(true);  // Enable caching
    batchExecutor.setOutputDirectory(outputDir_);
    batchExecutor.setCacheDirectory(cacheDir_);
    
    auto results1 = batchExecutor.executeSequential(configs);
    
    // Verify all simulations completed
    EXPECT_EQ(results1.size(), configs.size());
    for (const auto& [hash, result] : results1) {
        EXPECT_EQ(result.status, thz::ExecutionStatus::COMPLETED) 
            << "First run should complete for hash: " << hash;
    }
    
    auto summary1 = batchExecutor.getSummary();
    EXPECT_EQ(summary1.successful, configs.size());
    EXPECT_EQ(summary1.cached, 0) << "First run should have no cached results";
    
    double firstRunTime = summary1.totalTime;
    
    // Step 3: Execute same batch again - should use cache
    auto results2 = batchExecutor.executeSequential(configs);
    
    // Verify all results are cached
    EXPECT_EQ(results2.size(), configs.size());
    for (const auto& [hash, result] : results2) {
        EXPECT_EQ(result.status, thz::ExecutionStatus::CACHED) 
            << "Second run should use cache for hash: " << hash;
    }
    
    auto summary2 = batchExecutor.getSummary();
    EXPECT_EQ(summary2.cached, configs.size()) 
        << "Second run should have all results cached";
    
    double secondRunTime = summary2.totalTime;
    
    // Verify second run is faster (cache should be much faster than simulation)
    EXPECT_LT(secondRunTime, firstRunTime) 
        << "Cached execution should be faster than first run";
    
    std::cout << "First run time: " << firstRunTime << "s" << std::endl;
    std::cout << "Second run time (cached): " << secondRunTime << "s" << std::endl;
    std::cout << "Speedup: " << (firstRunTime / secondRunTime) << "x" << std::endl;
}

/**
 * Test cache behavior with failed simulations
 * 
 * Validates:
 * - Cache does not store failed simulation results
 * - Failed simulations can be re-run without cache interference
 */
TEST_F(CacheIntegrationTest, CacheWithFailedSimulation) {
    thz::exec::ResultCache cache(cacheDir_);
    
    // Create invalid configuration that will fail
    auto config = createTestConfig();
    config.setNodeCount(-5);  // Invalid node count
    
    std::string configHash = config.computeHash();
    
    // Execute simulation (will fail)
    thz::exec::SimulationExecutor executor;
    executor.setOutputDirectory(outputDir_);
    auto result = executor.execute(config);
    
    // Verify execution failed
    EXPECT_EQ(result.status, thz::ExecutionStatus::FAILED);
    
    // Attempt to cache failed result
    ASSERT_NO_THROW(cache.storeResult(configHash, result));
    
    // Verify cache did not store failed result
    EXPECT_EQ(cache.size(), 0) 
        << "Cache should not store failed simulation results";
    
    // Verify cache miss for failed configuration
    auto cachedResult = cache.checkCache(configHash);
    EXPECT_FALSE(cachedResult.has_value()) 
        << "Cache should not return result for failed simulation";
}

/**
 * Test cache directory creation
 * 
 * Validates:
 * - Cache creates directory if it doesn't exist
 * - Cache works correctly with newly created directory
 */
TEST_F(CacheIntegrationTest, CacheDirectoryCreation) {
    std::string newCacheDir = "test_cache_new";
    
    // Ensure directory doesn't exist
    if (fs::exists(newCacheDir)) {
        fs::remove_all(newCacheDir);
    }
    
    ASSERT_FALSE(fs::exists(newCacheDir)) 
        << "Cache directory should not exist initially";
    
    // Create cache with non-existent directory
    thz::exec::ResultCache cache(newCacheDir);
    
    // Verify directory was created
    EXPECT_TRUE(fs::exists(newCacheDir)) 
        << "Cache should create directory if it doesn't exist";
    
    // Verify cache works correctly
    auto config = createTestConfig();
    auto result = executeSimulation(config);
    
    ASSERT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
    
    std::string configHash = config.computeHash();
    ASSERT_NO_THROW(cache.storeResult(configHash, result));
    
    auto cachedResult = cache.checkCache(configHash);
    EXPECT_TRUE(cachedResult.has_value()) 
        << "Cache should work correctly with newly created directory";
    
    // Clean up
    fs::remove_all(newCacheDir);
}

