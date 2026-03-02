#include <gtest/gtest.h>
#include "thz/exec.h"
#include "thz/types.h"
#include <filesystem>
#include <fstream>

using namespace thz;
using namespace thz::exec;

class ResultCacheTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test cache directory
        testCacheDir_ = "./test_cache";
        std::filesystem::create_directories(testCacheDir_);
        
        // Create test trace file
        testTraceFile_ = testCacheDir_ + "/test_trace.txt";
        std::ofstream file(testTraceFile_);
        file << "1 1024 1500.5 1 0\n";
        file << "2 512 2000.3 1 0\n";
        file.close();
    }
    
    void TearDown() override {
        // Clean up test cache directory
        if (std::filesystem::exists(testCacheDir_)) {
            std::filesystem::remove_all(testCacheDir_);
        }
    }
    
    std::string testCacheDir_;
    std::string testTraceFile_;
};

TEST_F(ResultCacheTest, ConstructorCreatesDirectory) {
    std::string cacheDir = "./test_cache_new";
    
    // Remove directory if it exists
    if (std::filesystem::exists(cacheDir)) {
        std::filesystem::remove_all(cacheDir);
    }
    
    // Create cache
    ResultCache cache(cacheDir);
    
    // Verify directory was created
    EXPECT_TRUE(std::filesystem::exists(cacheDir));
    
    // Clean up
    std::filesystem::remove_all(cacheDir);
}

TEST_F(ResultCacheTest, CheckCacheMissReturnsEmpty) {
    ResultCache cache(testCacheDir_);
    
    auto result = cache.checkCache("nonexistent_hash");
    
    EXPECT_FALSE(result.has_value());
}

TEST_F(ResultCacheTest, StoreAndRetrieveResult) {
    ResultCache cache(testCacheDir_);
    
    // Create execution result
    ExecutionResult result;
    result.status = ExecutionStatus::COMPLETED;
    result.traceFilePath = testTraceFile_;
    result.errorMessage = "";
    result.executionTime = 10.5;
    result.configHash = "test_hash_123";
    
    // Store result
    cache.storeResult("test_hash_123", result);
    
    // Retrieve result
    auto retrieved = cache.checkCache("test_hash_123");
    
    ASSERT_TRUE(retrieved.has_value());
    EXPECT_EQ(retrieved->status, ExecutionStatus::CACHED);
    EXPECT_EQ(retrieved->traceFilePath, testTraceFile_);
    EXPECT_EQ(retrieved->executionTime, 10.5);
    EXPECT_EQ(retrieved->configHash, "test_hash_123");
}

TEST_F(ResultCacheTest, DoesNotCacheFailedResults) {
    ResultCache cache(testCacheDir_);
    
    // Create failed execution result
    ExecutionResult result;
    result.status = ExecutionStatus::FAILED;
    result.traceFilePath = "";
    result.errorMessage = "Simulation failed";
    result.executionTime = 5.0;
    result.configHash = "failed_hash";
    
    // Attempt to store failed result
    cache.storeResult("failed_hash", result);
    
    // Verify it was not cached
    auto retrieved = cache.checkCache("failed_hash");
    EXPECT_FALSE(retrieved.has_value());
}

TEST_F(ResultCacheTest, VerifyCacheValidatesTraceFile) {
    ResultCache cache(testCacheDir_);
    
    // Store result with valid trace file
    ExecutionResult result;
    result.status = ExecutionStatus::COMPLETED;
    result.traceFilePath = testTraceFile_;
    result.configHash = "valid_hash";
    
    cache.storeResult("valid_hash", result);
    
    // Verify cache is valid
    EXPECT_TRUE(cache.verifyCache("valid_hash"));
    
    // Delete trace file
    std::filesystem::remove(testTraceFile_);
    
    // Verify cache is now invalid
    EXPECT_FALSE(cache.verifyCache("valid_hash"));
}

TEST_F(ResultCacheTest, InvalidateCacheRemovesEntry) {
    ResultCache cache(testCacheDir_);
    
    // Store result
    ExecutionResult result;
    result.status = ExecutionStatus::COMPLETED;
    result.traceFilePath = testTraceFile_;
    result.configHash = "hash_to_invalidate";
    
    cache.storeResult("hash_to_invalidate", result);
    
    // Verify it's cached
    EXPECT_TRUE(cache.checkCache("hash_to_invalidate").has_value());
    
    // Invalidate cache
    cache.invalidateCache("hash_to_invalidate", false);
    
    // Verify it's no longer cached
    EXPECT_FALSE(cache.checkCache("hash_to_invalidate").has_value());
    
    // Verify trace file still exists
    EXPECT_TRUE(std::filesystem::exists(testTraceFile_));
}

TEST_F(ResultCacheTest, InvalidateCacheWithDeleteTraceFile) {
    ResultCache cache(testCacheDir_);
    
    // Create a separate trace file for this test
    std::string traceFile = testCacheDir_ + "/trace_to_delete.txt";
    std::ofstream file(traceFile);
    file << "1 1024 1500.5 1 0\n";
    file.close();
    
    // Store result
    ExecutionResult result;
    result.status = ExecutionStatus::COMPLETED;
    result.traceFilePath = traceFile;
    result.configHash = "hash_with_delete";
    
    cache.storeResult("hash_with_delete", result);
    
    // Invalidate cache with delete
    cache.invalidateCache("hash_with_delete", true);
    
    // Verify trace file was deleted
    EXPECT_FALSE(std::filesystem::exists(traceFile));
}

TEST_F(ResultCacheTest, ClearCacheRemovesAllEntries) {
    ResultCache cache(testCacheDir_);
    
    // Store multiple results
    for (int i = 0; i < 5; i++) {
        ExecutionResult result;
        result.status = ExecutionStatus::COMPLETED;
        result.traceFilePath = testTraceFile_;
        result.configHash = "hash_" + std::to_string(i);
        
        cache.storeResult("hash_" + std::to_string(i), result);
    }
    
    // Verify cache has entries
    EXPECT_EQ(cache.size(), 5);
    
    // Clear cache
    cache.clearCache(false);
    
    // Verify cache is empty
    EXPECT_EQ(cache.size(), 0);
    EXPECT_TRUE(cache.empty());
}

TEST_F(ResultCacheTest, CachePersistsAcrossInstances) {
    // Create cache and store result
    {
        ResultCache cache(testCacheDir_);
        
        ExecutionResult result;
        result.status = ExecutionStatus::COMPLETED;
        result.traceFilePath = testTraceFile_;
        result.executionTime = 15.0;
        result.configHash = "persistent_hash";
        
        cache.storeResult("persistent_hash", result);
    }
    
    // Create new cache instance with same directory
    {
        ResultCache cache(testCacheDir_);
        
        // Verify result is still cached
        auto retrieved = cache.checkCache("persistent_hash");
        
        ASSERT_TRUE(retrieved.has_value());
        EXPECT_EQ(retrieved->traceFilePath, testTraceFile_);
        EXPECT_EQ(retrieved->executionTime, 15.0);
    }
}

TEST_F(ResultCacheTest, CheckCacheInvalidatesCorruptedEntries) {
    ResultCache cache(testCacheDir_);
    
    // Store result
    ExecutionResult result;
    result.status = ExecutionStatus::COMPLETED;
    result.traceFilePath = testTraceFile_;
    result.configHash = "corrupted_hash";
    
    cache.storeResult("corrupted_hash", result);
    
    // Verify it's cached
    EXPECT_TRUE(cache.checkCache("corrupted_hash").has_value());
    
    // Delete trace file to simulate corruption
    std::filesystem::remove(testTraceFile_);
    
    // Check cache - should detect corruption and invalidate
    auto retrieved = cache.checkCache("corrupted_hash");
    
    EXPECT_FALSE(retrieved.has_value());
    
    // Verify entry was removed from cache
    EXPECT_FALSE(cache.verifyCache("corrupted_hash"));
}

TEST_F(ResultCacheTest, SizeAndEmptyMethods) {
    ResultCache cache(testCacheDir_);
    
    // Initially empty
    EXPECT_TRUE(cache.empty());
    EXPECT_EQ(cache.size(), 0);
    
    // Add one entry
    ExecutionResult result;
    result.status = ExecutionStatus::COMPLETED;
    result.traceFilePath = testTraceFile_;
    result.configHash = "hash_1";
    
    cache.storeResult("hash_1", result);
    
    EXPECT_FALSE(cache.empty());
    EXPECT_EQ(cache.size(), 1);
    
    // Add another entry
    result.configHash = "hash_2";
    cache.storeResult("hash_2", result);
    
    EXPECT_EQ(cache.size(), 2);
}

TEST_F(ResultCacheTest, GetCacheDirectory) {
    ResultCache cache(testCacheDir_);
    
    EXPECT_EQ(cache.getCacheDirectory(), testCacheDir_);
}
