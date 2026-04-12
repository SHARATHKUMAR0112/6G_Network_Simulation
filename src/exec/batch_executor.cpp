#include "thz/exec.h"
#include "thz/logger.h"
#include "thz/exceptions.h"
#include <thread>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <ctime>

namespace thz {
namespace exec {

// ============================================================================
// BatchExecutor Implementation
// ============================================================================

BatchExecutor::BatchExecutor(bool useCache)
    : useCache_(useCache)
    , outputDirectory_("./results")
    , cacheDirectory_("./cache")
    , progressCallback_(nullptr)
{
}

std::map<std::string, ExecutionResult> BatchExecutor::executeSequential(
    const std::vector<config::SimulationConfig>& configs) {
    
    auto& logger = util::Logger::getInstance();
    logger.info("BatchExecutor", "Starting sequential batch execution");
    logger.info("BatchExecutor", "Total simulations: " + std::to_string(configs.size()));
    
    // Reset summary
    summary_ = BatchExecutionSummary();
    summary_.totalRuns = configs.size();
    executionStatus_.clear();
    
    // Create executor and cache
    SimulationExecutor executor;
    executor.setOutputDirectory(outputDirectory_);
    
    ResultCache* cache = nullptr;
    std::unique_ptr<ResultCache> cachePtr;
    if (useCache_) {
        cachePtr = std::make_unique<ResultCache>(cacheDirectory_);
        cache = cachePtr.get();
        logger.info("BatchExecutor", "Cache enabled with directory: " + cacheDirectory_);
    } else {
        logger.info("BatchExecutor", "Cache disabled");
    }
    
    // Results map
    std::map<std::string, ExecutionResult> results;
    
    // Start timing
    auto batchStartTime = std::chrono::high_resolution_clock::now();
    
    // Execute each simulation
    for (size_t i = 0; i < configs.size(); ++i) {
        const auto& config = configs[i];
        std::string configHash = config.computeHash();
        
        logger.info("BatchExecutor", "=== Simulation " + std::to_string(i + 1) + "/" + 
                   std::to_string(configs.size()) + " ===");
        logger.info("BatchExecutor", "Config hash: " + configHash);
        
        // Execute simulation
        ExecutionResult result = executeSingle(config, executor, cache);
        
        // Store result
        results[configHash] = result;
        
        // Update summary
        updateSummary(result);
        
        // Report progress
        reportProgress(i + 1, configs.size(), configHash, result);
    }
    
    // Stop timing
    auto batchEndTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = batchEndTime - batchStartTime;
    summary_.totalTime = elapsed.count();
    summary_.averageTime = summary_.totalTime / summary_.totalRuns;
    
    // Log summary
    logSummary();
    
    return results;
}

std::map<std::string, ExecutionResult> BatchExecutor::executeParallel(
    const std::vector<config::SimulationConfig>& configs,
    unsigned int maxThreads) {
    
    auto& logger = util::Logger::getInstance();
    logger.info("BatchExecutor", "Starting parallel batch execution");
    logger.info("BatchExecutor", "Total simulations: " + std::to_string(configs.size()));
    
    // Determine thread count
    unsigned int threadCount = maxThreads;
    if (threadCount == 0) {
        threadCount = std::thread::hardware_concurrency();
        if (threadCount == 0) {
            threadCount = 4;  // Fallback if hardware_concurrency fails
        }
    }
    
    // Limit to number of simulations
    threadCount = std::min(threadCount, static_cast<unsigned int>(configs.size()));
    
    logger.info("BatchExecutor", "Using " + std::to_string(threadCount) + " threads");
    logger.info("BatchExecutor", "Hardware concurrency: " + std::to_string(std::thread::hardware_concurrency()));
    
    // Reset summary
    summary_ = BatchExecutionSummary();
    summary_.totalRuns = configs.size();
    executionStatus_.clear();
    
    // Results map (thread-safe access)
    std::map<std::string, ExecutionResult> results;
    std::mutex resultsMutex;
    
    // Completion counter (thread-safe)
    int completedCount = 0;
    std::mutex counterMutex;
    
    // Start timing
    auto batchStartTime = std::chrono::high_resolution_clock::now();
    
    // Worker function
    auto worker = [&](int startIdx, int endIdx) {
        // Each thread gets its own executor and cache
        SimulationExecutor executor;
        executor.setOutputDirectory(outputDirectory_);
        
        ResultCache* cache = nullptr;
        std::unique_ptr<ResultCache> cachePtr;
        if (useCache_) {
            cachePtr = std::make_unique<ResultCache>(cacheDirectory_);
            cache = cachePtr.get();
        }
        
        // Execute assigned simulations
        for (int i = startIdx; i < endIdx && i < static_cast<int>(configs.size()); ++i) {
            const auto& config = configs[i];
            std::string configHash = config.computeHash();
            
            auto& logger = util::Logger::getInstance();
            logger.info("BatchExecutor", "Thread executing simulation " + std::to_string(i + 1) + "/" + 
                       std::to_string(configs.size()));
            logger.info("BatchExecutor", "Config hash: " + configHash);
            
            // Execute simulation
            ExecutionResult result = executeSingle(config, executor, cache);
            
            // Store result (thread-safe)
            {
                std::lock_guard<std::mutex> lock(resultsMutex);
                results[configHash] = result;
                updateSummary(result);
            }
            
            // Update completion counter and report progress (thread-safe)
            {
                std::lock_guard<std::mutex> lock(counterMutex);
                completedCount++;
                reportProgress(completedCount, configs.size(), configHash, result);
            }
        }
    };
    
    // Create and launch threads
    std::vector<std::thread> threads;
    int simulationsPerThread = (configs.size() + threadCount - 1) / threadCount;
    
    for (unsigned int t = 0; t < threadCount; ++t) {
        int startIdx = t * simulationsPerThread;
        int endIdx = startIdx + simulationsPerThread;
        threads.emplace_back(worker, startIdx, endIdx);
    }
    
    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }
    
    // Stop timing
    auto batchEndTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = batchEndTime - batchStartTime;
    summary_.totalTime = elapsed.count();
    summary_.averageTime = summary_.totalTime / summary_.totalRuns;
    
    // Log summary
    logSummary();
    
    return results;
}

void BatchExecutor::setProgressCallback(
    std::function<void(int, int, const std::string&, const ExecutionResult&)> callback) {
    progressCallback_ = callback;
}

void BatchExecutor::setOutputDirectory(const std::string& directory) {
    outputDirectory_ = directory;
}

void BatchExecutor::setCacheDirectory(const std::string& directory) {
    cacheDirectory_ = directory;
}

ExecutionResult BatchExecutor::executeSingle(
    const config::SimulationConfig& config,
    SimulationExecutor& executor,
    ResultCache* cache) {
    
    auto& logger = util::Logger::getInstance();
    std::string configHash = config.computeHash();
    
    // Update status to RUNNING
    executionStatus_[configHash] = ExecutionStatus::RUNNING;
    
    try {
        // Check cache if enabled
        if (cache != nullptr) {
            auto cachedResult = cache->checkCache(configHash);
            if (cachedResult.has_value()) {
                logger.info("BatchExecutor", "Using cached result for config hash: " + configHash);
                executionStatus_[configHash] = ExecutionStatus::CACHED;
                return cachedResult.value();
            }
        }
        
        // Execute simulation
        ExecutionResult result = executor.execute(config);
        
        // Update status
        executionStatus_[configHash] = result.status;
        
        // Cache result if successful and caching enabled
        if (cache != nullptr && result.status == ExecutionStatus::COMPLETED) {
            cache->storeResult(configHash, result);
        }
        
        return result;
        
    } catch (const util::ConfigurationError& e) {
        logger.error("BatchExecutor", "Configuration error for config " + configHash + ": " + std::string(e.what()));
        executionStatus_[configHash] = ExecutionStatus::FAILED;
        
        ExecutionResult result;
        result.status = ExecutionStatus::FAILED;
        result.configHash = configHash;
        result.errorMessage = "Configuration error: " + std::string(e.what());
        return result;
        
    } catch (const util::SimulationError& e) {
        logger.error("BatchExecutor", "Simulation error for config " + configHash + ": " + std::string(e.what()));
        executionStatus_[configHash] = ExecutionStatus::FAILED;
        
        ExecutionResult result;
        result.status = ExecutionStatus::FAILED;
        result.configHash = configHash;
        result.errorMessage = "Simulation error: " + std::string(e.what());
        return result;
        
    } catch (const std::exception& e) {
        logger.error("BatchExecutor", "Unexpected error for config " + configHash + ": " + std::string(e.what()));
        executionStatus_[configHash] = ExecutionStatus::FAILED;
        
        ExecutionResult result;
        result.status = ExecutionStatus::FAILED;
        result.configHash = configHash;
        result.errorMessage = "Unexpected error: " + std::string(e.what());
        return result;
    }
}

void BatchExecutor::updateSummary(const ExecutionResult& result) {
    switch (result.status) {
        case ExecutionStatus::COMPLETED:
            summary_.successful++;
            break;
        case ExecutionStatus::FAILED:
            summary_.failed++;
            break;
        case ExecutionStatus::CACHED:
            summary_.cached++;
            summary_.successful++;  // Cached results count as successful
            break;
        default:
            break;
    }
}

void BatchExecutor::logSummary() {
    auto& logger = util::Logger::getInstance();
    
    logger.info("BatchExecutor", "=== Batch Execution Summary ===");
    logger.info("BatchExecutor", "Total runs: " + std::to_string(summary_.totalRuns));
    logger.info("BatchExecutor", "Successful: " + std::to_string(summary_.successful));
    logger.info("BatchExecutor", "Failed: " + std::to_string(summary_.failed));
    logger.info("BatchExecutor", "Cached: " + std::to_string(summary_.cached));
    logger.info("BatchExecutor", "Total time: " + std::to_string(summary_.totalTime) + " seconds");
    logger.info("BatchExecutor", "Average time: " + std::to_string(summary_.averageTime) + " seconds per simulation");
    
    // Calculate success rate
    double successRate = (summary_.totalRuns > 0) ? 
        (static_cast<double>(summary_.successful) / summary_.totalRuns * 100.0) : 0.0;
    
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << successRate;
    logger.info("BatchExecutor", "Success rate: " + oss.str() + "%");
    logger.info("BatchExecutor", "===============================");
}

void BatchExecutor::reportProgress(int currentIndex, int totalCount,
                                   const std::string& configHash,
                                   const ExecutionResult& result) {
    auto& logger = util::Logger::getInstance();
    
    // Calculate estimated completion time
    double avgTime = (currentIndex > 0) ? (summary_.totalTime / currentIndex) : 0.0;
    int remaining = totalCount - currentIndex;
    double estimatedRemaining = avgTime * remaining;
    
    // Log progress
    std::ostringstream oss;
    oss << "Progress: " << currentIndex << "/" << totalCount;
    oss << " | Status: " << toString(result.status);
    oss << " | Time: " << std::fixed << std::setprecision(2) << result.executionTime << "s";
    
    if (remaining > 0 && avgTime > 0.0) {
        oss << " | Est. remaining: " << std::fixed << std::setprecision(1) << estimatedRemaining << "s";
    }
    
    logger.info("BatchExecutor", oss.str());
    
    // Call progress callback if set
    if (progressCallback_) {
        progressCallback_(currentIndex, totalCount, configHash, result);
    }
}

} // namespace exec
} // namespace thz

std::string BatchExecutor::generateSummaryAnimation(
    const std::map<std::string, ExecutionResult>& results) {
    
    auto& logger = util::Logger::getInstance();
    
    // Check if there are any animations to summarize
    if (!shouldGenerateSummary(results)) {
        logger.info("BatchExecutor", "No animations generated in batch, skipping summary");
        return "";
    }
    
    // Generate timestamp for summary file
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    std::tm tm_now;
    
    #ifdef _WIN32
        localtime_s(&tm_now, &time_t_now);
    #else
        localtime_r(&time_t_now, &tm_now);
    #endif
    
    std::ostringstream timestamp;
    timestamp << std::put_time(&tm_now, "%Y%m%d_%H%M%S");
    
    // Create summary file path
    std::string summaryPath = outputDirectory_ + "/batch_summary_" + timestamp.str() + ".txt";
    
    // Open summary file
    std::ofstream summaryFile(summaryPath);
    if (!summaryFile.is_open()) {
        logger.error("BatchExecutor", "Failed to create summary file: " + summaryPath);
        return "";
    }
    
    // Write summary header
    summaryFile << "========================================\n";
    summaryFile << "Batch Execution NetAnim Summary\n";
    summaryFile << "========================================\n";
    summaryFile << "Generated: " << std::put_time(&tm_now, "%Y-%m-%d %H:%M:%S") << "\n";
    summaryFile << "Total Simulations: " << results.size() << "\n";
    summaryFile << "\n";
    
    // Count animations
    int animationCount = 0;
    for (const auto& pair : results) {
        if (pair.second.hasAnimation && !pair.second.animationFilePath.empty()) {
            animationCount++;
        }
    }
    
    summaryFile << "Animations Generated: " << animationCount << "\n";
    summaryFile << "========================================\n\n";
    
    // List all animation files
    summaryFile << "Individual Animation Files:\n";
    summaryFile << "----------------------------\n";
    
    int index = 1;
    for (const auto& pair : results) {
        const auto& result = pair.second;
        
        if (result.hasAnimation && !result.animationFilePath.empty()) {
            summaryFile << index << ". " << result.animationFilePath << "\n";
            summaryFile << "   Config Hash: " << result.configHash << "\n";
            summaryFile << "   Status: " << toString(result.status) << "\n";
            summaryFile << "   Execution Time: " << std::fixed << std::setprecision(2) 
                       << result.executionTime << " seconds\n";
            summaryFile << "\n";
            index++;
        }
    }
    
    // Add viewing instructions
    summaryFile << "\n========================================\n";
    summaryFile << "Viewing Instructions:\n";
    summaryFile << "========================================\n";
    summaryFile << "\n";
    summaryFile << "To view individual animations:\n";
    summaryFile << "  netanim <animation_file_path>\n";
    summaryFile << "\n";
    summaryFile << "To view all animations sequentially:\n";
    
    for (const auto& pair : results) {
        const auto& result = pair.second;
        if (result.hasAnimation && !result.animationFilePath.empty()) {
            summaryFile << "  netanim " << result.animationFilePath << "\n";
        }
    }
    
    summaryFile << "\n";
    summaryFile << "========================================\n";
    
    summaryFile.close();
    
    logger.info("BatchExecutor", "Batch summary generated: " + summaryPath);
    
    return summaryPath;
}

bool BatchExecutor::shouldGenerateSummary(
    const std::map<std::string, ExecutionResult>& results) const {
    
    // Check if at least one simulation generated an animation
    for (const auto& pair : results) {
        if (pair.second.hasAnimation && !pair.second.animationFilePath.empty()) {
            return true;
        }
    }
    
    return false;
}
