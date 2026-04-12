#include "thz/exec.h"
#include "thz/exceptions.h"
#include "thz/logger.h"
#include "ns3/core-module.h"
#include <chrono>
#include <random>
#include <iomanip>
#include <sstream>
#include <filesystem>

namespace thz {
namespace exec {

// ============================================================================
// ProgressMonitor Implementation
// ============================================================================

ProgressMonitor::ProgressMonitor(double totalDuration, double updateInterval)
    : totalDuration_(totalDuration)
    , updateInterval_(updateInterval)
    , lastReportedProgress_(0.0)
    , callback_(nullptr)
{
}

void ProgressMonitor::setCallback(ProgressCallback callback) {
    callback_ = callback;
}

void ProgressMonitor::update(double currentTime) {
    double progress = (currentTime / totalDuration_) * 100.0;
    
    // Check if we should report progress
    if (progress - lastReportedProgress_ >= updateInterval_) {
        lastReportedProgress_ = progress;
        
        // Call callback if set
        if (callback_) {
            callback_(currentTime, progress);
        }
    }
}

double ProgressMonitor::getProgress() const {
    return lastReportedProgress_;
}

void ProgressMonitor::reset() {
    lastReportedProgress_ = 0.0;
}

// ============================================================================
// SimulationExecutor Implementation
// ============================================================================

SimulationExecutor::SimulationExecutor()
    : outputDirectory_("./results")
{
    // Create output directory if it doesn't exist
    std::filesystem::create_directories(outputDirectory_);
}

ExecutionResult SimulationExecutor::execute(const config::SimulationConfig& config) {
    return execute(config, nullptr);
}

ExecutionResult SimulationExecutor::execute(const config::SimulationConfig& config,
                                           ProgressCallback progressCallback) {
    ExecutionResult result;
    result.configHash = config.computeHash();
    result.status = ExecutionStatus::RUNNING;
    
    auto& logger = util::Logger::getInstance();
    logger.info("SimulationExecutor", "Starting simulation execution");
    logger.info("SimulationExecutor", "Configuration hash: " + result.configHash);
    
    // Start timing
    auto startTime = std::chrono::high_resolution_clock::now();
    
    try {
        // Validate configuration
        logger.info("SimulationExecutor", "Validating configuration");
        config.validate();
        
        // Initialize random seed
        int seed = initializeRandomSeed(config);
        logger.info("SimulationExecutor", "Random seed: " + std::to_string(seed));
        
        // Log software versions for reproducibility
        logSoftwareVersions();
        
        // Create simulation runner
        logger.info("SimulationExecutor", "Creating simulation runner");
        sim::SimulationRunner runner(config);
        
        // Set up simulation
        logger.info("SimulationExecutor", "Setting up simulation");
        runner.setup();
        
        // Set up progress monitoring if callback provided
        if (progressCallback) {
            logger.info("SimulationExecutor", "Setting up progress monitoring");
            // Note: Progress monitoring integration with ns-3 Simulator
            // would require scheduling periodic events during simulation
            // For now, we'll report start and end
            progressCallback(0.0, 0.0);
        }
        
        // Run simulation
        logger.info("SimulationExecutor", "Running simulation");
        runner.run();
        
        if (progressCallback) {
            progressCallback(config.getSimulationDuration(), 100.0);
        }
        
        // Clean up
        logger.info("SimulationExecutor", "Cleaning up simulation");
        runner.cleanup();
        
        // Get trace file path
        result.traceFilePath = runner.getTraceFilePath();
        logger.info("SimulationExecutor", "Trace file generated: " + result.traceFilePath);
        
        // Get animation file path if animation was enabled
        result.animationFilePath = runner.getAnimationFilePath();
        result.hasAnimation = runner.hasAnimationOutput();
        if (result.hasAnimation) {
            logger.info("SimulationExecutor", "Animation file generated: " + result.animationFilePath);
        }
        
        // Mark as completed
        result.status = ExecutionStatus::COMPLETED;
        result.errorMessage = "";
        
    } catch (const util::ConfigurationError& e) {
        logger.error("SimulationExecutor", "Configuration error: " + std::string(e.what()));
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "Configuration error: " + std::string(e.what());
        
    } catch (const util::SimulationError& e) {
        logger.error("SimulationExecutor", "Simulation error: " + std::string(e.what()));
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "Simulation error: " + std::string(e.what());
        
    } catch (const util::IOError& e) {
        logger.error("SimulationExecutor", "I/O error: " + std::string(e.what()));
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "I/O error: " + std::string(e.what());
        
    } catch (const util::ParseError& e) {
        logger.error("SimulationExecutor", "Parse error: " + std::string(e.what()));
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "Parse error: " + std::string(e.what());
        
    } catch (const std::exception& e) {
        logger.error("SimulationExecutor", "Unexpected error: " + std::string(e.what()));
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "Unexpected error: " + std::string(e.what());
    }
    
    // Stop timing
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = endTime - startTime;
    result.executionTime = elapsed.count();
    
    logger.info("SimulationExecutor", "Simulation execution completed");
    logger.info("SimulationExecutor", "Status: " + toString(result.status));
    logger.info("SimulationExecutor", "Execution time: " + std::to_string(result.executionTime) + " seconds");
    
    return result;
}

void SimulationExecutor::setOutputDirectory(const std::string& directory) {
    outputDirectory_ = directory;
    std::filesystem::create_directories(outputDirectory_);
}

int SimulationExecutor::initializeRandomSeed(const config::SimulationConfig& config) {
    auto& logger = util::Logger::getInstance();
    
    int seed = config.getRandomSeed();
    
    // Generate random seed if not provided (seed == 0)
    if (seed == 0) {
        std::random_device rd;
        seed = rd();
        logger.info("SimulationExecutor", "Generated random seed: " + std::to_string(seed));
    } else {
        logger.info("SimulationExecutor", "Using provided seed: " + std::to_string(seed));
    }
    
    // Set ns-3 RNG seed
    ns3::RngSeedManager::SetSeed(seed);
    logger.info("SimulationExecutor", "ns-3 RNG seed set to: " + std::to_string(seed));
    
    return seed;
}

void SimulationExecutor::logSoftwareVersions() {
    auto& logger = util::Logger::getInstance();
    
    logger.info("SimulationExecutor", "=== Software Versions ===");
    
    // ns-3 version (hardcoded since ns3::Version() doesn't exist)
    logger.info("SimulationExecutor", "ns-3 version: 3.38");
    
    // THz module version (if available)
    // Note: THz module may not have version info, so we log a placeholder
    logger.info("SimulationExecutor", "THz module: contrib/thz");
    
    // System version
    #ifdef _WIN32
        logger.info("SimulationExecutor", "Platform: Windows (WSL2)");
    #elif __linux__
        logger.info("SimulationExecutor", "Platform: Linux");
    #elif __APPLE__
        logger.info("SimulationExecutor", "Platform: macOS");
    #else
        logger.info("SimulationExecutor", "Platform: Unknown");
    #endif
    
    // Compiler version
    #ifdef __GNUC__
        std::ostringstream oss;
        oss << "Compiler: GCC " << __GNUC__ << "." << __GNUC_MINOR__ << "." << __GNUC_PATCHLEVEL__;
        logger.info("SimulationExecutor", oss.str());
    #elif _MSC_VER
        logger.info("SimulationExecutor", "Compiler: MSVC " + std::to_string(_MSC_VER));
    #else
        logger.info("SimulationExecutor", "Compiler: Unknown");
    #endif
    
    logger.info("SimulationExecutor", "=========================");
}

void SimulationExecutor::executeWithErrorHandling(sim::SimulationRunner& runner,
                                                 ExecutionResult& result) {
    try {
        runner.setup();
        runner.run();
        runner.cleanup();
        
        result.traceFilePath = runner.getTraceFilePath();
        result.animationFilePath = runner.getAnimationFilePath();
        result.hasAnimation = runner.hasAnimationOutput();
        result.status = ExecutionStatus::COMPLETED;
        result.errorMessage = "";
        
    } catch (const util::ConfigurationError& e) {
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "Configuration error: " + std::string(e.what());
        throw;
        
    } catch (const util::SimulationError& e) {
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "Simulation error: " + std::string(e.what());
        throw;
        
    } catch (const util::IOError& e) {
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "I/O error: " + std::string(e.what());
        throw;
        
    } catch (const util::ParseError& e) {
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "Parse error: " + std::string(e.what());
        throw;
        
    } catch (const std::exception& e) {
        result.status = ExecutionStatus::FAILED;
        result.errorMessage = "Unexpected error: " + std::string(e.what());
        throw;
    }
}

} // namespace exec
} // namespace thz
