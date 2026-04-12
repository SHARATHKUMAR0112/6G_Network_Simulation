/**
 * @file main.cpp
 * @brief Command-line interface for THz network simulation system
 * 
 * Provides CLI for running simulations, batch execution, metrics analysis,
 * and cache management.
 */

#include "thz/config.h"
#include "thz/exec.h"
#include "thz/types.h"
#include "thz/logger.h"
#include "thz/exceptions.h"
#include "src/metrics/trace_parser.h"
#include "src/metrics/metrics_calculator.h"
#include "src/metrics/metrics_exporter.h"
#include "src/sim/animation_manager.h"

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <cstdlib>

// CLI11 is a header-only library - we'll include it from a single header
// For now, we'll implement a simple argument parser
// TODO: Integrate CLI11 library for production use

namespace fs = std::filesystem;

// Exit codes
constexpr int EXIT_SUCCESS_CODE = 0;
constexpr int EXIT_CONFIG_ERROR = 1;
constexpr int EXIT_SIMULATION_ERROR = 2;
constexpr int EXIT_IO_ERROR = 3;

// Forward declarations
void printUsage(const std::string& programName);
void printVersion();
void displaySimulationResults(const thz::ExecutionResult& result);
int executeDemoCommand();
int runSimulation(const std::vector<std::string>& args);
int runBatch(const std::vector<std::string>& args);
int analyzeTrace(const std::vector<std::string>& args);
int manageCache(const std::vector<std::string>& args);

// Helper functions
std::string getArgValue(const std::vector<std::string>& args, const std::string& flag, const std::string& defaultValue = "");
bool hasFlag(const std::vector<std::string>& args, const std::string& flag);
int getIntArg(const std::vector<std::string>& args, const std::string& flag, int defaultValue);
double getDoubleArg(const std::vector<std::string>& args, const std::string& flag, double defaultValue);

int main(int argc, char* argv[]) {
    try {
        // Convert arguments to vector for easier handling
        std::vector<std::string> args(argv, argv + argc);
        
        if (args.size() < 2) {
            printUsage(args[0]);
            return EXIT_CONFIG_ERROR;
        }
        
        std::string command = args[1];
        
        // Handle help flag
        if (command == "--help" || command == "-h") {
            printUsage(args[0]);
            return EXIT_SUCCESS_CODE;
        }
        
        // Handle version flag
        if (command == "--version" || command == "-v") {
            printVersion();
            return EXIT_SUCCESS_CODE;
        }
        
        // Handle commands
        if (command == "run") {
            return runSimulation(args);
        } else if (command == "--demo") {
            return executeDemoCommand();
        } else if (command == "batch") {
            return runBatch(args);
        } else if (command == "analyze") {
            return analyzeTrace(args);
        } else if (command == "cache") {
            return manageCache(args);
        } else {
            std::cerr << "Error: Unknown command '" << command << "'" << std::endl;
            std::cerr << "Run '" << args[0] << " --help' for usage information" << std::endl;
            return EXIT_CONFIG_ERROR;
        }
        
    } catch (const thz::util::ConfigurationError& e) {
        std::cerr << "Configuration Error: " << e.what() << std::endl;
        return EXIT_CONFIG_ERROR;
    } catch (const thz::util::SimulationError& e) {
        std::cerr << "Simulation Error: " << e.what() << std::endl;
        return EXIT_SIMULATION_ERROR;
    } catch (const thz::util::IOError& e) {
        std::cerr << "I/O Error: " << e.what() << std::endl;
        return EXIT_IO_ERROR;
    } catch (const std::exception& e) {
        std::cerr << "Unexpected Error: " << e.what() << std::endl;
        return EXIT_SIMULATION_ERROR;
    }
    
    return EXIT_SUCCESS_CODE;
}

void printUsage(const std::string& programName) {
    std::cout << "THz Network Simulation System v1.0.0\n";
    std::cout << "Usage: " << programName << " <command> [options]\n\n";
    
    std::cout << "Commands:\n";
    std::cout << "  run                 Execute a single simulation\n";
    std::cout << "  --demo              Run quick demonstration with NetAnim visualization\n";
    std::cout << "  batch               Execute multiple simulations from directory\n";
    std::cout << "  analyze             Analyze trace file and calculate metrics\n";
    std::cout << "  cache               Manage result cache\n";
    std::cout << "  --help, -h          Display this help message\n";
    std::cout << "  --version, -v       Display version information\n\n";
    
    std::cout << "Run Command Options:\n";
    std::cout << "  --config <path>     Load configuration from JSON/YAML file\n";
    std::cout << "  --nodes <N>         Number of nodes (1-100)\n";
    std::cout << "  --packet-size <N>   Packet size in bytes (64-1500)\n";
    std::cout << "  --inter-arrival <T> Inter-arrival time in seconds (0.001-10.0)\n";
    std::cout << "  --protocol <name>   MAC protocol (CSMA, ADAPT_1, CSMA_CA, ADAPT_3)\n";
    std::cout << "  --modulation <name> Modulation scheme (BPSK, QPSK, PSK_8, QAM_16, QAM_64)\n";
    std::cout << "  --antenna <type>    Antenna type (DIRECTIONAL, OMNIDIRECTIONAL)\n";
    std::cout << "  --seed <N>          Random seed for reproducibility\n";
    std::cout << "  --duration <T>      Simulation duration in seconds\n";
    std::cout << "  --output <dir>      Output directory for trace files\n";
    std::cout << "  --verbose           Enable verbose logging to console\n";
    std::cout << "  --animation         Enable NetAnim XML generation (default: enabled)\n";
    std::cout << "  --no-animation      Disable NetAnim XML generation\n\n";
    
    std::cout << "Batch Command Options:\n";
    std::cout << "  --batch <dir>       Directory containing configuration files\n";
    std::cout << "  --parallel <N>      Number of parallel threads (0 = auto)\n";
    std::cout << "  --output <dir>      Output directory for trace files\n";
    std::cout << "  --verbose           Enable verbose logging to console\n\n";
    
    std::cout << "Analyze Command Options:\n";
    std::cout << "  --analyze <file>    Trace file to analyze\n";
    std::cout << "  --output <dir>      Output directory for metrics files\n";
    std::cout << "  --format <fmt>      Output format (json, csv, both) [default: both]\n\n";
    
    std::cout << "Cache Command Options:\n";
    std::cout << "  cache list          List all cached results\n";
    std::cout << "  cache clear         Clear all cached results\n";
    std::cout << "  cache invalidate <hash>  Invalidate specific cache entry\n\n";
    
    std::cout << "Examples:\n";
    std::cout << "  # Run quick demo with visualization\n";
    std::cout << "  " << programName << " --demo\n\n";
    std::cout << "  # Run simulation from config file\n";
    std::cout << "  " << programName << " run --config configs/nanoscale.json\n\n";
    std::cout << "  # Run simulation with inline parameters\n";
    std::cout << "  " << programName << " run --nodes 20 --packet-size 512 --protocol ADAPT_1\n\n";
    std::cout << "  # Run batch simulations in parallel\n";
    std::cout << "  " << programName << " batch --batch configs/ --parallel 4\n\n";
    std::cout << "  # Analyze existing trace file\n";
    std::cout << "  " << programName << " analyze --analyze results/trace_abc123.txt\n\n";
    std::cout << "  # List cached results\n";
    std::cout << "  " << programName << " cache list\n\n";
}

void printVersion() {
    std::cout << "THz Network Simulation System\n";
    std::cout << "Version: 1.0.0\n";
    std::cout << "Build: " << __DATE__ << " " << __TIME__ << "\n";
    std::cout << "C++ Standard: C++" << __cplusplus << "\n";
}

void displaySimulationResults(const thz::ExecutionResult& result) {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "Simulation Complete\n";
    std::cout << "========================================\n\n";
    
    // NetAnim output FIRST and PROMINENT
    if (result.hasAnimation) {
        std::cout << "📊 VISUALIZATION OUTPUT:\n";
        std::cout << "   NetAnim File: " << result.animationFilePath << "\n\n";
        std::cout << "   View with: netanim " << result.animationFilePath << "\n";
        
        // Attempt automatic launch
        if (thz::sim::AnimationManager::isNetAnimInstalled()) {
            std::cout << "   Attempting to launch NetAnim viewer...\n";
            if (thz::sim::AnimationManager::launchViewer(result.animationFilePath)) {
                std::cout << "   ✓ NetAnim viewer launched\n";
            } else {
                std::cout << "   ⚠ Failed to launch NetAnim viewer\n";
            }
        } else {
            std::cout << "   ⚠ NetAnim viewer not found\n";
            std::cout << "   Install with: " << thz::sim::AnimationManager::getInstallInstructions() << "\n";
        }
        std::cout << "\n";
    } else {
        // Check if animation was requested but failed
        // This would be indicated by the result not having animation but the config having it enabled
        // For now, we'll display a generic message if no animation is present
        std::cout << "⚠ VISUALIZATION OUTPUT:\n";
        std::cout << "   No NetAnim animation file was generated.\n";
        std::cout << "   Animation may have been disabled or failed during generation.\n";
        std::cout << "   Check the log file for details.\n\n";
    }
    
    // Other outputs follow
    std::cout << "📁 Data Files:\n";
    std::cout << "   Trace File: " << result.traceFilePath << "\n";
    std::cout << "   Execution Time: " << result.executionTime << " seconds\n";
    std::cout << "   Config Hash: " << result.configHash << "\n";
    std::cout << "\n========================================\n";
}

int executeDemoCommand() {
    try {
        std::cout << "Running demonstration simulation...\n";
        std::cout << "This will showcase NetAnim visualization capabilities.\n\n";
        
        // Create a small, fast demo configuration
        thz::config::SimulationConfig demoConfig;
        demoConfig.setNodeCount(5);
        demoConfig.setPacketSize(512);
        demoConfig.setInterArrivalTime(0.05);
        demoConfig.setSimulationDuration(10.0);  // 10 seconds
        demoConfig.setProtocol(thz::MACProtocol::ADAPT_1);
        demoConfig.setModulation(thz::ModulationScheme::QPSK);
        demoConfig.setEnableAnimation(true);
        demoConfig.setAnimationOutputPath("demo_animation.xml");
        
        // Validate configuration
        demoConfig.validate();
        
        // Set up executor
        thz::exec::SimulationExecutor executor;
        executor.setOutputDirectory("./results");
        
        // Execute simulation
        auto& logger = thz::util::Logger::getInstance();
        logger.info("CLI", "Executing demo simulation...");
        
        thz::ExecutionResult result = executor.execute(demoConfig);
        
        // Display results with emphasis on NetAnim
        if (result.status == thz::ExecutionStatus::COMPLETED) {
            displaySimulationResults(result);
            return EXIT_SUCCESS_CODE;
        } else {
            std::cerr << "\nDemo simulation failed: " << result.errorMessage << "\n";
            return EXIT_SIMULATION_ERROR;
        }
        
    } catch (const thz::util::ConfigurationError& e) {
        std::cerr << "Configuration Error: " << e.what() << std::endl;
        return EXIT_CONFIG_ERROR;
    } catch (const thz::util::SimulationError& e) {
        std::cerr << "Simulation Error: " << e.what() << std::endl;
        return EXIT_SIMULATION_ERROR;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_SIMULATION_ERROR;
    }
}

int runSimulation(const std::vector<std::string>& args) {
    try {
        // Initialize logger
        bool verbose = hasFlag(args, "--verbose");
        auto& logger = thz::util::Logger::getInstance();
        logger.setConsoleOutput(verbose);
        
        logger.info("CLI", "Starting simulation execution");
        
        // Check if config file is provided
        std::string configPath = getArgValue(args, "--config");
        
        thz::config::SimulationConfig config;
        
        if (!configPath.empty()) {
            // Load from file
            logger.info("CLI", "Loading configuration from: " + configPath);
            
            if (configPath.ends_with(".json")) {
                config = thz::config::SimulationConfig::fromJSON(configPath);
            } else if (configPath.ends_with(".yaml") || configPath.ends_with(".yml")) {
                config = thz::config::SimulationConfig::fromYAML(configPath);
            } else {
                throw thz::util::ConfigurationError("config", 
                    "Unsupported configuration file format. Use .json or .yaml");
            }
        } else {
            // Create default config and override with inline parameters
            logger.info("CLI", "Creating configuration from inline parameters");
            config = thz::config::SimulationConfig::createNanoscale();
        }
        
        // Override with inline parameters if provided
        if (hasFlag(args, "--nodes")) {
            config.setNodeCount(getIntArg(args, "--nodes", config.getNodeCount()));
        }
        if (hasFlag(args, "--packet-size")) {
            config.setPacketSize(getIntArg(args, "--packet-size", config.getPacketSize()));
        }
        if (hasFlag(args, "--inter-arrival")) {
            config.setInterArrivalTime(getDoubleArg(args, "--inter-arrival", config.getInterArrivalTime()));
        }
        if (hasFlag(args, "--seed")) {
            config.setRandomSeed(getIntArg(args, "--seed", config.getRandomSeed()));
        }
        if (hasFlag(args, "--duration")) {
            config.setSimulationDuration(getDoubleArg(args, "--duration", config.getSimulationDuration()));
        }
        if (hasFlag(args, "--animation")) {
            config.setEnableAnimation(true);
        }
        if (hasFlag(args, "--no-animation")) {
            config.setEnableAnimation(false);
        }
        
        // Handle protocol parameter
        std::string protocolStr = getArgValue(args, "--protocol");
        if (!protocolStr.empty()) {
            if (protocolStr == "CSMA") {
                config.setProtocol(thz::MACProtocol::CSMA);
            } else if (protocolStr == "ADAPT_1") {
                config.setProtocol(thz::MACProtocol::ADAPT_1);
            } else if (protocolStr == "CSMA_CA") {
                config.setProtocol(thz::MACProtocol::CSMA_CA);
            } else if (protocolStr == "ADAPT_3") {
                config.setProtocol(thz::MACProtocol::ADAPT_3);
            } else {
                throw thz::util::ConfigurationError("protocol", 
                    "Invalid protocol: " + protocolStr);
            }
        }
        
        // Handle modulation parameter
        std::string modulationStr = getArgValue(args, "--modulation");
        if (!modulationStr.empty()) {
            if (modulationStr == "BPSK") {
                config.setModulation(thz::ModulationScheme::BPSK);
            } else if (modulationStr == "QPSK") {
                config.setModulation(thz::ModulationScheme::QPSK);
            } else if (modulationStr == "PSK_8") {
                config.setModulation(thz::ModulationScheme::PSK_8);
            } else if (modulationStr == "QAM_16") {
                config.setModulation(thz::ModulationScheme::QAM_16);
            } else if (modulationStr == "QAM_64") {
                config.setModulation(thz::ModulationScheme::QAM_64);
            } else {
                throw thz::util::ConfigurationError("modulation", 
                    "Invalid modulation: " + modulationStr);
            }
        }
        
        // Handle antenna parameter
        std::string antennaStr = getArgValue(args, "--antenna");
        if (!antennaStr.empty()) {
            if (antennaStr == "DIRECTIONAL") {
                config.setAntennaType(thz::AntennaType::DIRECTIONAL);
            } else if (antennaStr == "OMNIDIRECTIONAL") {
                config.setAntennaType(thz::AntennaType::OMNIDIRECTIONAL);
            } else {
                throw thz::util::ConfigurationError("antenna", 
                    "Invalid antenna type: " + antennaStr);
            }
        }
        
        // Validate configuration
        config.validate();
        logger.info("CLI", "Configuration validated successfully");
        
        // Set up executor
        thz::exec::SimulationExecutor executor;
        
        std::string outputDir = getArgValue(args, "--output", "./results");
        executor.setOutputDirectory(outputDir);
        
        // Execute simulation
        logger.info("CLI", "Executing simulation...");
        thz::ExecutionResult result = executor.execute(config);
        
        // Report results using new display function
        if (result.status == thz::ExecutionStatus::COMPLETED) {
            logger.info("CLI", "Simulation completed successfully");
            displaySimulationResults(result);
            return EXIT_SUCCESS_CODE;
        } else {
            logger.error("CLI", "Simulation failed: " + result.errorMessage);
            std::cerr << "\nSimulation failed: " << result.errorMessage << "\n";
            return EXIT_SIMULATION_ERROR;
        }
        
    } catch (const thz::util::ConfigurationError& e) {
        std::cerr << "Configuration Error: " << e.what() << std::endl;
        return EXIT_CONFIG_ERROR;
    } catch (const thz::util::SimulationError& e) {
        std::cerr << "Simulation Error: " << e.what() << std::endl;
        return EXIT_SIMULATION_ERROR;
    } catch (const thz::util::IOError& e) {
        std::cerr << "I/O Error: " << e.what() << std::endl;
        return EXIT_IO_ERROR;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_SIMULATION_ERROR;
    }
}

int runBatch(const std::vector<std::string>& args) {
    try {
        // Initialize logger
        bool verbose = hasFlag(args, "--verbose");
        auto& logger = thz::util::Logger::getInstance();
        logger.setConsoleOutput(verbose);
        
        logger.info("CLI", "Starting batch execution");
        
        // Get batch directory
        std::string batchDir = getArgValue(args, "--batch");
        if (batchDir.empty()) {
            std::cerr << "Error: --batch <dir> is required for batch command\n";
            return EXIT_CONFIG_ERROR;
        }
        
        if (!fs::exists(batchDir) || !fs::is_directory(batchDir)) {
            std::cerr << "Error: Batch directory does not exist: " << batchDir << "\n";
            return EXIT_IO_ERROR;
        }
        
        // Load all configuration files from directory
        std::vector<thz::config::SimulationConfig> configs;
        logger.info("CLI", "Loading configuration files from: " + batchDir);
        
        for (const auto& entry : fs::directory_iterator(batchDir)) {
            if (entry.is_regular_file()) {
                std::string path = entry.path().string();
                
                try {
                    if (path.ends_with(".json")) {
                        configs.push_back(thz::config::SimulationConfig::fromJSON(path));
                        logger.info("CLI", "Loaded: " + path);
                    } else if (path.ends_with(".yaml") || path.ends_with(".yml")) {
                        configs.push_back(thz::config::SimulationConfig::fromYAML(path));
                        logger.info("CLI", "Loaded: " + path);
                    }
                } catch (const std::exception& e) {
                    logger.warning("CLI", "Failed to load " + path + ": " + e.what());
                }
            }
        }
        
        if (configs.empty()) {
            std::cerr << "Error: No valid configuration files found in " << batchDir << "\n";
            return EXIT_CONFIG_ERROR;
        }
        
        logger.info("CLI", "Loaded " + std::to_string(configs.size()) + " configurations");
        
        // Set up batch executor
        thz::exec::BatchExecutor batchExecutor;
        
        std::string outputDir = getArgValue(args, "--output", "./results");
        batchExecutor.setOutputDirectory(outputDir);
        
        // Set progress callback
        batchExecutor.setProgressCallback(
            [](int current, int total, const std::string& hash, const thz::ExecutionResult& result) {
                std::cout << "\r[" << current << "/" << total << "] ";
                if (result.status == thz::ExecutionStatus::COMPLETED) {
                    std::cout << "✓ Completed: " << hash.substr(0, 8) << "... (" 
                             << result.executionTime << "s)";
                } else if (result.status == thz::ExecutionStatus::CACHED) {
                    std::cout << "⚡ Cached: " << hash.substr(0, 8) << "...";
                } else {
                    std::cout << "✗ Failed: " << hash.substr(0, 8) << "...";
                }
                std::cout << std::flush;
            }
        );
        
        // Execute batch
        int parallelThreads = getIntArg(args, "--parallel", 0);
        
        std::map<std::string, thz::ExecutionResult> results;
        if (parallelThreads > 0 || hasFlag(args, "--parallel")) {
            logger.info("CLI", "Executing batch in parallel mode");
            results = batchExecutor.executeParallel(configs, parallelThreads);
        } else {
            logger.info("CLI", "Executing batch in sequential mode");
            results = batchExecutor.executeSequential(configs);
        }
        
        // Generate summary animation if animations were created
        std::string summaryPath = batchExecutor.generateSummaryAnimation(results);
        
        // Print summary
        auto summary = batchExecutor.getSummary();
        std::cout << "\n\n=== Batch Execution Summary ===\n";
        std::cout << "Total runs: " << summary.totalRuns << "\n";
        std::cout << "Successful: " << summary.successful << "\n";
        std::cout << "Failed: " << summary.failed << "\n";
        std::cout << "Cached: " << summary.cached << "\n";
        std::cout << "Total time: " << summary.totalTime << " seconds\n";
        std::cout << "Average time: " << summary.averageTime << " seconds per simulation\n";
        
        // Display NetAnim summary prominently if generated
        if (!summaryPath.empty()) {
            std::cout << "\n";
            std::cout << "========================================\n";
            std::cout << "📊 BATCH SUMMARY ANIMATION:\n";
            std::cout << "========================================\n";
            std::cout << "Summary File: " << summaryPath << "\n";
            std::cout << "\n";
            std::cout << "Individual Animation Files:\n";
            
            int animIndex = 1;
            for (const auto& pair : results) {
                const auto& result = pair.second;
                if (result.hasAnimation && !result.animationFilePath.empty()) {
                    std::cout << "  " << animIndex << ". " << result.animationFilePath << "\n";
                    animIndex++;
                }
            }
            
            std::cout << "\n";
            std::cout << "View with: netanim <animation_file>\n";
            std::cout << "\n";
            
            // Attempt to launch viewer if NetAnim is installed
            if (thz::sim::AnimationManager::isNetAnimInstalled()) {
                std::cout << "NetAnim viewer detected.\n";
                std::cout << "To view animations, run:\n";
                for (const auto& pair : results) {
                    const auto& result = pair.second;
                    if (result.hasAnimation && !result.animationFilePath.empty()) {
                        std::cout << "  netanim " << result.animationFilePath << "\n";
                    }
                }
            } else {
                std::cout << "⚠ NetAnim viewer not found\n";
                std::cout << "Install with: " << thz::sim::AnimationManager::getInstallInstructions() << "\n";
            }
            
            std::cout << "========================================\n";
        }
        
        if (summary.failed > 0) {
            return EXIT_SIMULATION_ERROR;
        }
        
        return EXIT_SUCCESS_CODE;
        
    } catch (const thz::util::IOError& e) {
        std::cerr << "I/O Error: " << e.what() << std::endl;
        return EXIT_IO_ERROR;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_SIMULATION_ERROR;
    }
}

int analyzeTrace(const std::vector<std::string>& args) {
    try {
        // Initialize logger
        bool verbose = hasFlag(args, "--verbose");
        auto& logger = thz::util::Logger::getInstance();
        logger.setConsoleOutput(verbose);
        
        logger.info("CLI", "Starting trace analysis");
        
        // Get trace file path
        std::string traceFile = getArgValue(args, "--analyze");
        if (traceFile.empty()) {
            std::cerr << "Error: --analyze <file> is required for analyze command\n";
            return EXIT_CONFIG_ERROR;
        }
        
        if (!fs::exists(traceFile)) {
            std::cerr << "Error: Trace file does not exist: " << traceFile << "\n";
            return EXIT_IO_ERROR;
        }
        
        logger.info("CLI", "Analyzing trace file: " + traceFile);
        
        // Parse trace file
        thz::metrics::TraceParser parser;
        std::vector<thz::TraceEntry> traceData = parser.parseTraceFile(traceFile);
        
        logger.info("CLI", "Parsed " + std::to_string(traceData.size()) + " trace entries");
        
        // Calculate metrics
        thz::metrics::MetricsCalculator calculator;
        
        // Assume simulation duration from trace data or use default
        double simulationDuration = 10.0; // TODO: Get from config or trace metadata
        
        // Calculate all metrics
        thz::MetricsResult metrics;
        metrics.throughput = calculator.calculateThroughput(traceData, simulationDuration);
        metrics.latency = calculator.calculateLatencyStats(traceData);
        metrics.jitter = calculator.calculateJitter(traceData);
        metrics.pdr = calculator.calculatePDR(traceData);
        metrics.perNodeMetrics = {}; // TODO: Calculate per-node metrics if needed
        
        // Calculate QoS and spectral efficiency
        metrics.qos = calculator.calculateQoS(metrics);
        double bandwidth = 10e9; // 10 GHz default bandwidth for THz
        metrics.spectralEfficiency = calculator.calculateSpectralEfficiency(
            metrics.throughput * 1e6, bandwidth); // Convert Mbps to bps
        
        // Validate metrics
        calculator.validateMetrics(metrics);
        
        logger.info("CLI", "Metrics calculated successfully");
        
        // Export metrics
        std::string outputDir = getArgValue(args, "--output", "./results");
        std::string format = getArgValue(args, "--format", "both");
        
        // Create output directory if it doesn't exist
        fs::create_directories(outputDir);
        
        thz::MetricsExporter exporter;
        
        std::string baseName = fs::path(traceFile).stem().string();
        
        if (format == "json" || format == "both") {
            std::string jsonPath = outputDir + "/" + baseName + "_metrics.json";
            exporter.exportToJSON(metrics, jsonPath);
            logger.info("CLI", "Exported metrics to JSON: " + jsonPath);
            std::cout << "Metrics exported to: " << jsonPath << "\n";
        }
        
        if (format == "csv" || format == "both") {
            std::string csvPath = outputDir + "/" + baseName + "_metrics.csv";
            exporter.exportToCSV(metrics, csvPath);
            logger.info("CLI", "Exported metrics to CSV: " + csvPath);
            std::cout << "Metrics exported to: " << csvPath << "\n";
        }
        
        // Print summary to console
        std::cout << "\n=== Metrics Summary ===\n";
        std::cout << "Throughput: " << metrics.throughput << " Mbps\n";
        std::cout << "Latency (mean): " << metrics.latency.mean << " ms\n";
        std::cout << "Jitter (mean): " << metrics.jitter.mean << " ms\n";
        std::cout << "PDR: " << metrics.pdr << " %\n";
        std::cout << "QoS Score: " << metrics.qos << "\n";
        std::cout << "Spectral Efficiency: " << metrics.spectralEfficiency << " bits/s/Hz\n";
        
        return EXIT_SUCCESS_CODE;
        
    } catch (const thz::util::ParseError& e) {
        std::cerr << "Parse Error: " << e.what() << std::endl;
        return EXIT_CONFIG_ERROR;
    } catch (const thz::util::IOError& e) {
        std::cerr << "I/O Error: " << e.what() << std::endl;
        return EXIT_IO_ERROR;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_SIMULATION_ERROR;
    }
}

int manageCache(const std::vector<std::string>& args) {
    try {
        if (args.size() < 3) {
            std::cerr << "Error: cache command requires a subcommand (list, clear, invalidate)\n";
            return EXIT_CONFIG_ERROR;
        }
        
        std::string subcommand = args[2];
        
        thz::exec::ResultCache cache;
        
        if (subcommand == "list") {
            // List all cached results
            std::cout << "Cached results: " << cache.size() << " entries\n";
            
            if (cache.empty()) {
                std::cout << "Cache is empty\n";
            } else {
                std::cout << "\nNote: Use cache invalidate <hash> to remove specific entries\n";
                std::cout << "      Use cache clear to remove all entries\n";
            }
            
            return EXIT_SUCCESS_CODE;
            
        } else if (subcommand == "clear") {
            // Clear all cache
            size_t count = cache.size();
            cache.clearCache(false); // Don't delete trace files
            std::cout << "Cleared " << count << " cache entries\n";
            return EXIT_SUCCESS_CODE;
            
        } else if (subcommand == "invalidate") {
            // Invalidate specific cache entry
            if (args.size() < 4) {
                std::cerr << "Error: invalidate requires a config hash\n";
                return EXIT_CONFIG_ERROR;
            }
            
            std::string hash = args[3];
            
            if (cache.verifyCache(hash)) {
                cache.invalidateCache(hash, false);
                std::cout << "Invalidated cache entry: " << hash << "\n";
                return EXIT_SUCCESS_CODE;
            } else {
                std::cerr << "Error: Cache entry not found: " << hash << "\n";
                return EXIT_CONFIG_ERROR;
            }
            
        } else {
            std::cerr << "Error: Unknown cache subcommand: " << subcommand << "\n";
            return EXIT_CONFIG_ERROR;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_SIMULATION_ERROR;
    }
}

// Helper function implementations

std::string getArgValue(const std::vector<std::string>& args, const std::string& flag, const std::string& defaultValue) {
    for (size_t i = 0; i < args.size() - 1; ++i) {
        if (args[i] == flag) {
            return args[i + 1];
        }
    }
    return defaultValue;
}

bool hasFlag(const std::vector<std::string>& args, const std::string& flag) {
    for (const auto& arg : args) {
        if (arg == flag) {
            return true;
        }
    }
    return false;
}

int getIntArg(const std::vector<std::string>& args, const std::string& flag, int defaultValue) {
    std::string value = getArgValue(args, flag);
    if (value.empty()) {
        return defaultValue;
    }
    try {
        return std::stoi(value);
    } catch (...) {
        throw thz::util::ConfigurationError(flag, "Invalid integer value: " + value);
    }
}

double getDoubleArg(const std::vector<std::string>& args, const std::string& flag, double defaultValue) {
    std::string value = getArgValue(args, flag);
    if (value.empty()) {
        return defaultValue;
    }
    try {
        return std::stod(value);
    } catch (...) {
        throw thz::util::ConfigurationError(flag, "Invalid numeric value: " + value);
    }
}
