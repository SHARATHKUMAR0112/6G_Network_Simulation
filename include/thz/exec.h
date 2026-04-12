#ifndef THZ_EXEC_H
#define THZ_EXEC_H

#include "thz/config.h"
#include "thz/types.h"
#include "thz/sim.h"
#include <functional>
#include <memory>
#include <string>
#include <optional>
#include <map>

namespace thz {
namespace exec {

/**
 * @brief Callback function type for progress monitoring
 * 
 * Parameters:
 * - double: Current simulation time (seconds)
 * - double: Progress percentage (0.0 to 100.0)
 */
using ProgressCallback = std::function<void(double, double)>;

/**
 * @brief ProgressMonitor class for tracking simulation progress
 * 
 * Provides real-time progress monitoring with callback support for
 * integration with UI or logging systems. Reports current simulation
 * time and progress percentage at regular intervals.
 */
class ProgressMonitor {
public:
    /**
     * @brief Construct a ProgressMonitor
     * @param totalDuration Total simulation duration in seconds
     * @param updateInterval Progress update interval as percentage (default: 10%)
     */
    explicit ProgressMonitor(double totalDuration, double updateInterval = 10.0);
    
    /**
     * @brief Set progress callback function
     * @param callback Function to call on progress updates
     */
    void setCallback(ProgressCallback callback);
    
    /**
     * @brief Update current progress
     * @param currentTime Current simulation time in seconds
     */
    void update(double currentTime);
    
    /**
     * @brief Get current progress percentage
     * @return Progress percentage (0.0 to 100.0)
     */
    double getProgress() const;
    
    /**
     * @brief Reset progress monitor
     */
    void reset();
    
private:
    double totalDuration_;
    double updateInterval_;
    double lastReportedProgress_;
    ProgressCallback callback_;
};

/**
 * @brief SimulationExecutor class for executing single simulations
 * 
 * Orchestrates simulation execution with comprehensive error handling,
 * progress monitoring, and reproducibility support. Captures execution
 * time and returns detailed execution results including trace file path,
 * status, and any error messages.
 */
class SimulationExecutor {
public:
    /**
     * @brief Construct a SimulationExecutor
     */
    SimulationExecutor();
    
    /**
     * @brief Execute a simulation with the given configuration
     * 
     * Performs the following steps:
     * 1. Validate configuration
     * 2. Initialize random seed (generate if not provided)
     * 3. Set up SimulationRunner
     * 4. Execute simulation with error handling
     * 5. Capture execution time
     * 6. Return ExecutionResult with status and metadata
     * 
     * @param config Simulation configuration
     * @return ExecutionResult with status, trace file path, execution time, etc.
     */
    ExecutionResult execute(const config::SimulationConfig& config);
    
    /**
     * @brief Execute a simulation with progress monitoring
     * 
     * Same as execute() but with progress callback support.
     * 
     * @param config Simulation configuration
     * @param progressCallback Callback function for progress updates
     * @return ExecutionResult with status, trace file path, execution time, etc.
     */
    ExecutionResult execute(const config::SimulationConfig& config,
                           ProgressCallback progressCallback);
    
    /**
     * @brief Set output directory for trace files
     * @param directory Output directory path
     */
    void setOutputDirectory(const std::string& directory);
    
    /**
     * @brief Get output directory for trace files
     * @return Output directory path
     */
    std::string getOutputDirectory() const { return outputDirectory_; }
    
private:
    std::string outputDirectory_;
    
    /**
     * @brief Initialize random seed for reproducibility
     * 
     * If seed is provided in config, uses that seed.
     * If seed is 0 or not provided, generates random seed using std::random_device.
     * Logs the seed being used.
     * 
     * @param config Simulation configuration
     * @return Seed value used
     */
    int initializeRandomSeed(const config::SimulationConfig& config);
    
    /**
     * @brief Log software versions for reproducibility
     * 
     * Logs:
     * - ns-3 version
     * - THz module version
     * - System version
     */
    void logSoftwareVersions();
    
    /**
     * @brief Execute simulation with error handling
     * 
     * Wraps simulation execution in try-catch blocks to handle:
     * - ConfigurationError
     * - SimulationError
     * - IOError
     * - ParseError
     * - std::exception
     * 
     * @param runner SimulationRunner instance
     * @param result ExecutionResult to populate
     */
    void executeWithErrorHandling(sim::SimulationRunner& runner,
                                  ExecutionResult& result);
};

/**
 * @brief ResultCache class for caching simulation results
 * 
 * Provides result caching indexed by configuration hash to avoid
 * re-running expensive simulations. Supports cache validation,
 * invalidation, and persistence across runs via JSON file.
 */
class ResultCache {
public:
    /**
     * @brief Construct a ResultCache
     * @param cacheDirectory Directory for cache storage (default: "./cache")
     */
    explicit ResultCache(const std::string& cacheDirectory = "./cache");
    
    /**
     * @brief Check if cached result exists for configuration hash
     * 
     * Checks cache index and verifies that the cached trace file exists
     * and is not corrupted.
     * 
     * @param configHash Configuration hash to look up
     * @return Optional ExecutionResult (empty if cache miss or invalid)
     */
    std::optional<ExecutionResult> checkCache(const std::string& configHash);
    
    /**
     * @brief Store simulation result in cache
     * 
     * Stores the execution result indexed by configuration hash.
     * Updates the cache index JSON file for persistence.
     * 
     * @param configHash Configuration hash
     * @param result ExecutionResult to cache
     */
    void storeResult(const std::string& configHash, const ExecutionResult& result);
    
    /**
     * @brief Verify cache validity for configuration hash
     * 
     * Checks that:
     * 1. Cache entry exists in index
     * 2. Trace file exists at specified path
     * 3. Trace file is not corrupted (readable and non-empty)
     * 
     * @param configHash Configuration hash to verify
     * @return true if cache is valid, false otherwise
     */
    bool verifyCache(const std::string& configHash);
    
    /**
     * @brief Invalidate cache entry for configuration hash
     * 
     * Removes the cache entry from the index and optionally
     * deletes the associated trace file.
     * 
     * @param configHash Configuration hash to invalidate
     * @param deleteTraceFile If true, delete the trace file (default: false)
     */
    void invalidateCache(const std::string& configHash, bool deleteTraceFile = false);
    
    /**
     * @brief Clear all cache entries
     * 
     * Removes all entries from the cache index and optionally
     * deletes all cached trace files.
     * 
     * @param deleteTraceFiles If true, delete all trace files (default: false)
     */
    void clearCache(bool deleteTraceFiles = false);
    
    /**
     * @brief Get number of cached results
     * @return Number of entries in cache
     */
    size_t size() const { return cache_.size(); }
    
    /**
     * @brief Check if cache is empty
     * @return true if cache has no entries
     */
    bool empty() const { return cache_.empty(); }
    
    /**
     * @brief Get cache directory path
     * @return Cache directory path
     */
    std::string getCacheDirectory() const { return cacheDirectory_; }
    
private:
    std::string cacheDirectory_;
    std::string cacheIndexFile_;
    std::map<std::string, ExecutionResult> cache_;
    
    /**
     * @brief Load cache index from JSON file
     * 
     * Reads the cache index JSON file and populates the cache map.
     * If file doesn't exist or is corrupted, starts with empty cache.
     */
    void loadCacheIndex();
    
    /**
     * @brief Save cache index to JSON file
     * 
     * Writes the current cache map to the cache index JSON file
     * for persistence across runs.
     */
    void saveCacheIndex();
    
    /**
     * @brief Verify trace file exists and is readable
     * 
     * @param traceFilePath Path to trace file
     * @return true if file exists and is readable
     */
    bool verifyTraceFile(const std::string& traceFilePath);
};

/**
 * @brief Batch execution summary statistics
 */
struct BatchExecutionSummary {
    int totalRuns = 0;
    int successful = 0;
    int failed = 0;
    int cached = 0;
    double totalTime = 0.0;  // seconds
    double averageTime = 0.0;  // seconds per simulation
    
    BatchExecutionSummary() = default;
};

/**
 * @brief BatchExecutor class for executing multiple simulations
 * 
 * Provides both sequential and parallel execution modes for running
 * multiple simulation configurations. Supports progress monitoring,
 * graceful error handling, and summary reporting.
 */
class BatchExecutor {
public:
    /**
     * @brief Construct a BatchExecutor
     * @param useCache If true, check cache before running simulations (default: true)
     */
    explicit BatchExecutor(bool useCache = true);
    
    /**
     * @brief Execute simulations sequentially
     * 
     * Runs simulations one at a time in the order provided.
     * Handles individual failures gracefully and continues with remaining simulations.
     * 
     * @param configs Vector of simulation configurations to execute
     * @return Map of config hash to ExecutionResult for each simulation
     */
    std::map<std::string, ExecutionResult> executeSequential(
        const std::vector<config::SimulationConfig>& configs);
    
    /**
     * @brief Execute simulations in parallel
     * 
     * Runs simulations concurrently using a thread pool.
     * Thread count is limited to available CPU cores or specified maximum.
     * Handles individual failures gracefully and continues with remaining simulations.
     * 
     * @param configs Vector of simulation configurations to execute
     * @param maxThreads Maximum number of concurrent threads (0 = use hardware_concurrency)
     * @return Map of config hash to ExecutionResult for each simulation
     */
    std::map<std::string, ExecutionResult> executeParallel(
        const std::vector<config::SimulationConfig>& configs,
        unsigned int maxThreads = 0);
    
    /**
     * @brief Set progress callback for batch execution
     * 
     * Callback is invoked after each simulation completes with:
     * - Current simulation index (1-based)
     * - Total number of simulations
     * - Current simulation config hash
     * - Current simulation result
     * 
     * @param callback Function to call on progress updates
     */
    void setProgressCallback(
        std::function<void(int, int, const std::string&, const ExecutionResult&)> callback);
    
    /**
     * @brief Get execution summary for last batch run
     * @return BatchExecutionSummary with statistics
     */
    BatchExecutionSummary getSummary() const { return summary_; }
    
    /**
     * @brief Get execution status for each configuration
     * @return Map of config hash to ExecutionStatus
     */
    std::map<std::string, ExecutionStatus> getExecutionStatus() const { return executionStatus_; }
    
    /**
     * @brief Set output directory for trace files
     * @param directory Output directory path
     */
    void setOutputDirectory(const std::string& directory);
    
    /**
     * @brief Set cache directory
     * @param directory Cache directory path
     */
    void setCacheDirectory(const std::string& directory);
    
    /**
     * @brief Enable or disable result caching
     * @param enabled If true, use cache for results
     */
    void setCacheEnabled(bool enabled) { useCache_ = enabled; }
    
    /**
     * @brief Generate summary animation report for batch execution
     * 
     * Creates a summary report listing all animation files generated
     * during batch execution. Returns the path to the summary file.
     * 
     * @param results Map of config hash to ExecutionResult
     * @return Path to summary report file, or empty string if no animations
     */
    std::string generateSummaryAnimation(
        const std::map<std::string, ExecutionResult>& results);
    
    /**
     * @brief Check if summary animation should be generated
     * 
     * Returns true if at least one simulation in the batch generated
     * an animation file.
     * 
     * @param results Map of config hash to ExecutionResult
     * @return true if summary should be generated
     */
    bool shouldGenerateSummary(
        const std::map<std::string, ExecutionResult>& results) const;
    
private:
    bool useCache_;
    std::string outputDirectory_;
    std::string cacheDirectory_;
    std::map<std::string, ExecutionStatus> executionStatus_;
    BatchExecutionSummary summary_;
    std::function<void(int, int, const std::string&, const ExecutionResult&)> progressCallback_;
    
    /**
     * @brief Execute a single simulation with error handling
     * 
     * Wraps simulation execution in try-catch to handle failures gracefully.
     * Updates execution status map and logs errors.
     * 
     * @param config Simulation configuration
     * @param executor SimulationExecutor instance
     * @param cache ResultCache instance (may be nullptr if caching disabled)
     * @return ExecutionResult
     */
    ExecutionResult executeSingle(
        const config::SimulationConfig& config,
        SimulationExecutor& executor,
        ResultCache* cache);
    
    /**
     * @brief Update summary statistics
     * 
     * @param result ExecutionResult to incorporate into summary
     */
    void updateSummary(const ExecutionResult& result);
    
    /**
     * @brief Generate and log summary report
     */
    void logSummary();
    
    /**
     * @brief Report progress for a completed simulation
     * 
     * @param currentIndex Current simulation index (1-based)
     * @param totalCount Total number of simulations
     * @param configHash Configuration hash
     * @param result Execution result
     */
    void reportProgress(int currentIndex, int totalCount,
                       const std::string& configHash,
                       const ExecutionResult& result);
};

} // namespace exec
} // namespace thz

#endif // THZ_EXEC_H
