#include "thz/exec.h"
#include "thz/logger.h"
#include "thz/exceptions.h"
#include <nlohmann/json.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>

using json = nlohmann::json;

namespace thz {
namespace exec {

// ============================================================================
// ResultCache Implementation
// ============================================================================

ResultCache::ResultCache(const std::string& cacheDirectory)
    : cacheDirectory_(cacheDirectory)
    , cacheIndexFile_(cacheDirectory + "/cache_index.json")
{
    // Create cache directory if it doesn't exist
    std::filesystem::create_directories(cacheDirectory_);
    
    // Load existing cache index
    loadCacheIndex();
    
    auto& logger = util::Logger::getInstance();
    logger.info("ResultCache", "ResultCache initialized with directory: " + cacheDirectory_);
    logger.info("ResultCache", "Cache entries loaded: " + std::to_string(cache_.size()));
}

std::optional<ExecutionResult> ResultCache::checkCache(const std::string& configHash) {
    auto& logger = util::Logger::getInstance();
    
    // Check if entry exists in cache
    auto it = cache_.find(configHash);
    if (it == cache_.end()) {
        logger.debug("ResultCache", "Cache miss for config hash: " + configHash);
        return std::nullopt;
    }
    
    // Verify cache validity
    if (!verifyCache(configHash)) {
        logger.warning("ResultCache", "Cache entry invalid for config hash: " + configHash);
        // Invalidate the corrupted entry
        invalidateCache(configHash, false);
        return std::nullopt;
    }
    
    logger.info("ResultCache", "Cache hit for config hash: " + configHash);
    
    // Return cached result with status updated to CACHED
    ExecutionResult result = it->second;
    result.status = ExecutionStatus::CACHED;
    
    return result;
}

void ResultCache::storeResult(const std::string& configHash, const ExecutionResult& result) {
    auto& logger = util::Logger::getInstance();
    
    // Only cache completed simulations
    if (result.status != ExecutionStatus::COMPLETED) {
        logger.warning("ResultCache", "Attempted to cache non-completed result for hash: " + configHash);
        return;
    }
    
    // Store in cache map
    cache_[configHash] = result;
    
    // Save cache index to file
    saveCacheIndex();
    
    logger.info("ResultCache", "Cached result for config hash: " + configHash);
    logger.info("ResultCache", "Trace file: " + result.traceFilePath);
}

bool ResultCache::verifyCache(const std::string& configHash) {
    // Check if entry exists
    auto it = cache_.find(configHash);
    if (it == cache_.end()) {
        return false;
    }
    
    // Verify trace file exists and is readable
    return verifyTraceFile(it->second.traceFilePath);
}

void ResultCache::invalidateCache(const std::string& configHash, bool deleteTraceFile) {
    auto& logger = util::Logger::getInstance();
    
    auto it = cache_.find(configHash);
    if (it == cache_.end()) {
        logger.warning("ResultCache", "Attempted to invalidate non-existent cache entry: " + configHash);
        return;
    }
    
    // Optionally delete trace file
    if (deleteTraceFile) {
        try {
            std::filesystem::remove(it->second.traceFilePath);
            logger.info("ResultCache", "Deleted trace file: " + it->second.traceFilePath);
        } catch (const std::exception& e) {
            logger.warning("ResultCache", "Failed to delete trace file: " + std::string(e.what()));
        }
    }
    
    // Remove from cache
    cache_.erase(it);
    
    // Save updated cache index
    saveCacheIndex();
    
    logger.info("ResultCache", "Invalidated cache entry for config hash: " + configHash);
}

void ResultCache::clearCache(bool deleteTraceFiles) {
    auto& logger = util::Logger::getInstance();
    
    logger.info("ResultCache", "Clearing cache (" + std::to_string(cache_.size()) + " entries)");
    
    // Optionally delete all trace files
    if (deleteTraceFiles) {
        for (const auto& [hash, result] : cache_) {
            try {
                std::filesystem::remove(result.traceFilePath);
                logger.debug("ResultCache", "Deleted trace file: " + result.traceFilePath);
            } catch (const std::exception& e) {
                logger.warning("ResultCache", "Failed to delete trace file: " + std::string(e.what()));
            }
        }
    }
    
    // Clear cache map
    cache_.clear();
    
    // Save empty cache index
    saveCacheIndex();
    
    logger.info("ResultCache", "Cache cleared");
}

void ResultCache::loadCacheIndex() {
    auto& logger = util::Logger::getInstance();
    
    // Check if cache index file exists
    if (!std::filesystem::exists(cacheIndexFile_)) {
        logger.info("ResultCache", "Cache index file not found, starting with empty cache");
        return;
    }
    
    try {
        // Read JSON file
        std::ifstream file(cacheIndexFile_);
        if (!file.is_open()) {
            logger.warning("ResultCache", "Failed to open cache index file: " + cacheIndexFile_);
            return;
        }
        
        json cacheJson;
        file >> cacheJson;
        file.close();
        
        // Parse cache entries
        for (const auto& [hash, entryJson] : cacheJson.items()) {
            ExecutionResult result;
            
            // Parse status
            std::string statusStr = entryJson.value("status", "PENDING");
            result.status = executionStatusFromString(statusStr);
            
            // Parse other fields
            result.traceFilePath = entryJson.value("traceFilePath", "");
            result.errorMessage = entryJson.value("errorMessage", "");
            result.executionTime = entryJson.value("executionTime", 0.0);
            result.configHash = hash;
            
            // Add to cache
            cache_[hash] = result;
        }
        
        logger.info("ResultCache", "Loaded " + std::to_string(cache_.size()) + " cache entries from index");
        
    } catch (const std::exception& e) {
        logger.error("ResultCache", "Failed to load cache index: " + std::string(e.what()));
        logger.info("ResultCache", "Starting with empty cache");
        cache_.clear();
    }
}

void ResultCache::saveCacheIndex() {
    auto& logger = util::Logger::getInstance();
    
    try {
        // Create JSON object
        json cacheJson;
        
        for (const auto& [hash, result] : cache_) {
            json entryJson;
            entryJson["status"] = toString(result.status);
            entryJson["traceFilePath"] = result.traceFilePath;
            entryJson["errorMessage"] = result.errorMessage;
            entryJson["executionTime"] = result.executionTime;
            
            cacheJson[hash] = entryJson;
        }
        
        // Write to file
        std::ofstream file(cacheIndexFile_);
        if (!file.is_open()) {
            throw util::IOError(cacheIndexFile_, "Failed to open file for writing");
        }
        
        file << cacheJson.dump(2);  // Pretty print with 2-space indent
        file.close();
        
        logger.debug("ResultCache", "Saved cache index with " + std::to_string(cache_.size()) + " entries");
        
    } catch (const std::exception& e) {
        logger.error("ResultCache", "Failed to save cache index: " + std::string(e.what()));
    }
}

bool ResultCache::verifyTraceFile(const std::string& traceFilePath) {
    // Check if file exists
    if (!std::filesystem::exists(traceFilePath)) {
        return false;
    }
    
    // Check if file is readable and non-empty
    try {
        std::ifstream file(traceFilePath);
        if (!file.is_open()) {
            return false;
        }
        
        // Check if file has content
        file.seekg(0, std::ios::end);
        std::streamsize size = file.tellg();
        file.close();
        
        return size > 0;
        
    } catch (const std::exception&) {
        return false;
    }
}

} // namespace exec
} // namespace thz
