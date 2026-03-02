/**
 * @file end_to_end_test.cpp
 * @brief End-to-end integration test for complete simulation workflow
 * 
 * Tests the complete workflow:
 * - Load configuration
 * - Execute simulation
 * - Parse trace file
 * - Calculate metrics
 * - Export results
 * 
 * Validates all output files are generated correctly and results are consistent.
 * 
 * Requirements: All requirements (comprehensive validation)
 */

#include <gtest/gtest.h>
#include "thz/config.h"
#include "thz/exec.h"
#include "thz/sim.h"
#include "thz/metrics.h"
#include "thz/types.h"
#include "thz/exceptions.h"
#include "thz/logger.h"
#include "src/metrics/trace_parser.h"
#include "src/metrics/metrics_calculator.h"
#include "src/metrics/metrics_exporter.h"
#include <filesystem>
#include <fstream>
#include <cmath>

namespace fs = std::filesystem;

class EndToEndIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create temporary output directory
        outputDir_ = "test_output_e2e";
        fs::create_directories(outputDir_);
        
        // Initialize logger
        thz::util::Logger::getInstance().setLogLevel(thz::util::LogLevel::INFO);
    }
    
    void TearDown() override {
        // Clean up output directory
        if (fs::exists(outputDir_)) {
            fs::remove_all(outputDir_);
        }
    }
    
    std::string outputDir_;
};

/**
 * Test complete workflow with nanoscale configuration
 */
TEST_F(EndToEndIntegrationTest, NanoscaleWorkflow) {
    // Step 1: Create configuration
    auto config = thz::config::SimulationConfig::createNanoscale();
    config.setRandomSeed(12345);  // Fixed seed for reproducibility
    config.setSimulationDuration(1.0);  // Short duration for fast test
    
    // Validate configuration
    ASSERT_NO_THROW(config.validate());
    
    // Step 2: Execute simulation
    thz::exec::SimulationExecutor executor;
    executor.setOutputDirectory(outputDir_);
    
    thz::ExecutionResult result;
    ASSERT_NO_THROW(result = executor.execute(config));
    
    // Verify execution succeeded
    EXPECT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
    EXPECT_FALSE(result.traceFilePath.empty());
    EXPECT_TRUE(result.errorMessage.empty());
    EXPECT_GT(result.executionTime, 0.0);
    
    // Step 3: Verify trace file exists and is readable
    ASSERT_TRUE(fs::exists(result.traceFilePath));
    EXPECT_GT(fs::file_size(result.traceFilePath), 0);
    
    // Step 4: Parse trace file
    thz::metrics::TraceParser parser;
    std::vector<thz::TraceEntry> traceData;
    ASSERT_NO_THROW(traceData = parser.parseTraceFile(result.traceFilePath));
    
    // Verify trace data is not empty
    EXPECT_GT(traceData.size(), 0);
    
    // Verify trace format (all entries have valid fields)
    for (const auto& entry : traceData) {
        EXPECT_GE(entry.clientId, 0);
        EXPECT_GT(entry.packetSize, 0);
        EXPECT_GE(entry.packetDelay, 0.0);
        // success and discard are booleans, no validation needed
    }
    
    // Step 5: Calculate metrics
    thz::metrics::MetricsCalculator calculator;
    thz::MetricsResult metrics;
    ASSERT_NO_THROW(metrics = calculator.calculateMetrics(traceData, config.getSimulationDuration()));
    
    // Verify metrics are within valid ranges
    EXPECT_GE(metrics.throughput, 0.0);
    EXPECT_GE(metrics.spectralEfficiency, 0.0);
    EXPECT_GE(metrics.pdr, 0.0);
    EXPECT_LE(metrics.pdr, 100.0);
    EXPECT_GT(metrics.latency.mean, 0.0);
    EXPECT_GE(metrics.jitter.mean, 0.0);
    
    // Step 6: Export metrics to JSON
    std::string jsonPath = outputDir_ + "/metrics_nanoscale.json";
    thz::metrics::MetricsExporter exporter;
    ASSERT_NO_THROW(exporter.exportToJSON(metrics, jsonPath, config.computeHash()));
    
    // Verify JSON file exists and is valid
    ASSERT_TRUE(fs::exists(jsonPath));
    EXPECT_GT(fs::file_size(jsonPath), 0);
    
    // Verify JSON is parseable
    std::ifstream jsonFile(jsonPath);
    ASSERT_TRUE(jsonFile.is_open());
    std::string jsonContent((std::istreambuf_iterator<char>(jsonFile)),
                            std::istreambuf_iterator<char>());
    EXPECT_FALSE(jsonContent.empty());
    EXPECT_NE(jsonContent.find("\"throughput\""), std::string::npos);
    
    // Step 7: Export metrics to CSV
    std::string csvPath = outputDir_ + "/metrics_nanoscale.csv";
    ASSERT_NO_THROW(exporter.exportToCSV(metrics, csvPath, config.computeHash()));
    
    // Verify CSV file exists and has headers
    ASSERT_TRUE(fs::exists(csvPath));
    EXPECT_GT(fs::file_size(csvPath), 0);
    
    std::ifstream csvFile(csvPath);
    ASSERT_TRUE(csvFile.is_open());
    std::string firstLine;
    std::getline(csvFile, firstLine);
    EXPECT_NE(firstLine.find("throughput"), std::string::npos);
}

/**
 * Test complete workflow with macroscale configuration
 */
TEST_F(EndToEndIntegrationTest, MacroscaleWorkflow) {
    // Create macroscale configuration
    auto config = thz::config::SimulationConfig::createMacroscale();
    config.setRandomSeed(54321);
    config.setSimulationDuration(1.0);  // Short duration for fast test
    
    ASSERT_NO_THROW(config.validate());
    
    // Execute simulation
    thz::exec::SimulationExecutor executor;
    executor.setOutputDirectory(outputDir_);
    
    thz::ExecutionResult result;
    ASSERT_NO_THROW(result = executor.execute(config));
    
    EXPECT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
    ASSERT_TRUE(fs::exists(result.traceFilePath));
    
    // Parse and calculate metrics
    thz::metrics::TraceParser parser;
    auto traceData = parser.parseTraceFile(result.traceFilePath);
    EXPECT_GT(traceData.size(), 0);
    
    thz::metrics::MetricsCalculator calculator;
    auto metrics = calculator.calculateMetrics(traceData, config.getSimulationDuration());
    
    // Verify metrics are valid
    EXPECT_GE(metrics.throughput, 0.0);
    EXPECT_GE(metrics.pdr, 0.0);
    EXPECT_LE(metrics.pdr, 100.0);
}

/**
 * Test complete workflow with high-density configuration
 */
TEST_F(EndToEndIntegrationTest, HighDensityWorkflow) {
    // Create high-density configuration
    auto config = thz::config::SimulationConfig::createHighDensity();
    config.setRandomSeed(99999);
    config.setSimulationDuration(1.0);  // Short duration for fast test
    
    ASSERT_NO_THROW(config.validate());
    
    // Execute simulation
    thz::exec::SimulationExecutor executor;
    executor.setOutputDirectory(outputDir_);
    
    thz::ExecutionResult result;
    ASSERT_NO_THROW(result = executor.execute(config));
    
    EXPECT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
    ASSERT_TRUE(fs::exists(result.traceFilePath));
    
    // Parse and calculate metrics
    thz::metrics::TraceParser parser;
    auto traceData = parser.parseTraceFile(result.traceFilePath);
    EXPECT_GT(traceData.size(), 0);
    
    thz::metrics::MetricsCalculator calculator;
    auto metrics = calculator.calculateMetrics(traceData, config.getSimulationDuration());
    
    // Verify metrics are valid
    EXPECT_GE(metrics.throughput, 0.0);
    EXPECT_GE(metrics.pdr, 0.0);
    EXPECT_LE(metrics.pdr, 100.0);
}

/**
 * Test reproducibility: same configuration with same seed produces identical results
 * This test validates:
 * - Trace files match line-by-line (Property 6: Simulation Reproducibility)
 * - Metrics match within 0.1% tolerance
 */
TEST_F(EndToEndIntegrationTest, ReproducibilityTest) {
    // Create configuration with fixed seed
    auto config = thz::config::SimulationConfig::createNanoscale();
    config.setRandomSeed(42);
    config.setSimulationDuration(0.5);  // Very short for speed
    
    thz::exec::SimulationExecutor executor;
    executor.setOutputDirectory(outputDir_);
    
    // Run simulation twice
    auto result1 = executor.execute(config);
    auto result2 = executor.execute(config);
    
    ASSERT_EQ(result1.status, thz::ExecutionStatus::COMPLETED);
    ASSERT_EQ(result2.status, thz::ExecutionStatus::COMPLETED);
    
    // Parse both trace files
    thz::metrics::TraceParser parser;
    auto trace1 = parser.parseTraceFile(result1.traceFilePath);
    auto trace2 = parser.parseTraceFile(result2.traceFilePath);
    
    // Verify same number of packets
    ASSERT_EQ(trace1.size(), trace2.size()) << "Trace files have different number of entries";
    
    // Verify trace files match line-by-line
    for (size_t i = 0; i < trace1.size(); ++i) {
        EXPECT_EQ(trace1[i].clientId, trace2[i].clientId) 
            << "Mismatch at entry " << i << ": clientId";
        EXPECT_EQ(trace1[i].packetSize, trace2[i].packetSize) 
            << "Mismatch at entry " << i << ": packetSize";
        EXPECT_DOUBLE_EQ(trace1[i].packetDelay, trace2[i].packetDelay) 
            << "Mismatch at entry " << i << ": packetDelay";
        EXPECT_EQ(trace1[i].success, trace2[i].success) 
            << "Mismatch at entry " << i << ": success";
        EXPECT_EQ(trace1[i].discard, trace2[i].discard) 
            << "Mismatch at entry " << i << ": discard";
    }
    
    // Calculate metrics for both
    thz::metrics::MetricsCalculator calculator;
    auto metrics1 = calculator.calculateMetrics(trace1, config.getSimulationDuration());
    auto metrics2 = calculator.calculateMetrics(trace2, config.getSimulationDuration());
    
    // Verify metrics match within 0.1% tolerance
    double tolerance = 0.001;  // 0.1%
    
    // Since trace files are identical, metrics should be exactly equal
    EXPECT_DOUBLE_EQ(metrics1.throughput, metrics2.throughput) 
        << "Throughput mismatch";
    EXPECT_DOUBLE_EQ(metrics1.pdr, metrics2.pdr) 
        << "PDR mismatch";
    EXPECT_DOUBLE_EQ(metrics1.latency.mean, metrics2.latency.mean) 
        << "Mean latency mismatch";
    EXPECT_DOUBLE_EQ(metrics1.latency.stdDev, metrics2.latency.stdDev) 
        << "Latency stdDev mismatch";
    EXPECT_DOUBLE_EQ(metrics1.jitter.mean, metrics2.jitter.mean) 
        << "Mean jitter mismatch";
    EXPECT_DOUBLE_EQ(metrics1.spectralEfficiency, metrics2.spectralEfficiency) 
        << "Spectral efficiency mismatch";
}

/**
 * Test error handling: invalid configuration
 */
TEST_F(EndToEndIntegrationTest, InvalidConfigurationHandling) {
    // Create invalid configuration
    auto config = thz::config::SimulationConfig::createNanoscale();
    config.setNodeCount(-5);  // Invalid node count
    
    // Validation should fail
    EXPECT_THROW(config.validate(), thz::util::ConfigurationError);
    
    // Execution should fail gracefully
    thz::exec::SimulationExecutor executor;
    executor.setOutputDirectory(outputDir_);
    
    thz::ExecutionResult result;
    ASSERT_NO_THROW(result = executor.execute(config));
    
    // Result should indicate failure
    EXPECT_EQ(result.status, thz::ExecutionStatus::FAILED);
    EXPECT_FALSE(result.errorMessage.empty());
}

/**
 * Test trace file format consistency
 */
TEST_F(EndToEndIntegrationTest, TraceFileFormatConsistency) {
    auto config = thz::config::SimulationConfig::createNanoscale();
    config.setRandomSeed(777);
    config.setSimulationDuration(0.5);
    
    thz::exec::SimulationExecutor executor;
    executor.setOutputDirectory(outputDir_);
    
    auto result = executor.execute(config);
    ASSERT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
    
    // Read trace file line by line and verify format
    std::ifstream traceFile(result.traceFilePath);
    ASSERT_TRUE(traceFile.is_open());
    
    std::string line;
    int lineCount = 0;
    while (std::getline(traceFile, line)) {
        lineCount++;
        
        // Skip empty lines
        if (line.empty()) continue;
        
        // Parse line
        std::istringstream iss(line);
        int clientId, packetSize, success, discard;
        double packetDelay;
        
        // Verify exactly 5 fields
        ASSERT_TRUE(iss >> clientId >> packetSize >> packetDelay >> success >> discard)
            << "Line " << lineCount << " does not have 5 fields: " << line;
        
        // Verify no extra fields
        std::string extra;
        EXPECT_FALSE(iss >> extra) << "Line " << lineCount << " has extra fields: " << line;
        
        // Verify field values are reasonable
        EXPECT_GE(clientId, 0) << "Line " << lineCount;
        EXPECT_GT(packetSize, 0) << "Line " << lineCount;
        EXPECT_GE(packetDelay, 0.0) << "Line " << lineCount;
        EXPECT_TRUE(success == 0 || success == 1) << "Line " << lineCount;
        EXPECT_TRUE(discard == 0 || discard == 1) << "Line " << lineCount;
    }
    
    EXPECT_GT(lineCount, 0) << "Trace file is empty";
}

/**
 * Comprehensive test: All configuration templates produce valid results
 * Tests all three templates (nanoscale, macroscale, high-density) with:
 * - Complete workflow execution
 * - Metrics validation
 * - Output file verification
 * - Performance characteristics verification
 */
TEST_F(EndToEndIntegrationTest, AllConfigurationTemplatesComprehensive) {
    struct TemplateTestCase {
        std::string name;
        std::function<thz::config::SimulationConfig()> factory;
        int expectedMinNodes;
        int expectedMaxNodes;
    };
    
    std::vector<TemplateTestCase> testCases = {
        {"Nanoscale", 
         []() { return thz::config::SimulationConfig::createNanoscale(); },
         1, 20},
        {"Macroscale", 
         []() { return thz::config::SimulationConfig::createMacroscale(); },
         1, 20},
        {"HighDensity", 
         []() { return thz::config::SimulationConfig::createHighDensity(); },
         10, 100}
    };
    
    thz::exec::SimulationExecutor executor;
    executor.setOutputDirectory(outputDir_);
    thz::metrics::TraceParser parser;
    thz::metrics::MetricsCalculator calculator;
    thz::metrics::MetricsExporter exporter;
    
    for (const auto& testCase : testCases) {
        SCOPED_TRACE("Testing template: " + testCase.name);
        
        // Step 1: Create and validate configuration
        auto config = testCase.factory();
        config.setRandomSeed(12345);  // Fixed seed for reproducibility
        config.setSimulationDuration(1.0);  // Short duration for fast test
        
        ASSERT_NO_THROW(config.validate()) 
            << testCase.name << " template failed validation";
        
        // Verify node count is in expected range
        EXPECT_GE(config.getNodeCount(), testCase.expectedMinNodes)
            << testCase.name << " has too few nodes";
        EXPECT_LE(config.getNodeCount(), testCase.expectedMaxNodes)
            << testCase.name << " has too many nodes";
        
        // Step 2: Execute simulation
        thz::ExecutionResult result;
        ASSERT_NO_THROW(result = executor.execute(config))
            << testCase.name << " execution threw exception";
        
        EXPECT_EQ(result.status, thz::ExecutionStatus::COMPLETED)
            << testCase.name << " execution failed: " << result.errorMessage;
        EXPECT_FALSE(result.traceFilePath.empty())
            << testCase.name << " did not produce trace file path";
        EXPECT_GT(result.executionTime, 0.0)
            << testCase.name << " reported zero execution time";
        
        // Step 3: Verify trace file
        ASSERT_TRUE(fs::exists(result.traceFilePath))
            << testCase.name << " trace file does not exist: " << result.traceFilePath;
        EXPECT_GT(fs::file_size(result.traceFilePath), 0)
            << testCase.name << " trace file is empty";
        
        // Step 4: Parse trace file
        std::vector<thz::TraceEntry> traceData;
        ASSERT_NO_THROW(traceData = parser.parseTraceFile(result.traceFilePath))
            << testCase.name << " trace parsing failed";
        
        EXPECT_GT(traceData.size(), 0)
            << testCase.name << " produced no trace entries";
        
        // Verify trace data integrity
        for (size_t i = 0; i < traceData.size(); ++i) {
            EXPECT_GE(traceData[i].clientId, 0)
                << testCase.name << " entry " << i << " has negative clientId";
            EXPECT_GT(traceData[i].packetSize, 0)
                << testCase.name << " entry " << i << " has non-positive packetSize";
            EXPECT_GE(traceData[i].packetDelay, 0.0)
                << testCase.name << " entry " << i << " has negative packetDelay";
        }
        
        // Step 5: Calculate metrics
        thz::MetricsResult metrics;
        ASSERT_NO_THROW(metrics = calculator.calculateMetrics(traceData, config.getSimulationDuration()))
            << testCase.name << " metrics calculation failed";
        
        // Verify all metrics are within valid ranges
        EXPECT_GE(metrics.throughput, 0.0)
            << testCase.name << " has negative throughput";
        EXPECT_GE(metrics.spectralEfficiency, 0.0)
            << testCase.name << " has negative spectral efficiency";
        EXPECT_GE(metrics.pdr, 0.0)
            << testCase.name << " has negative PDR";
        EXPECT_LE(metrics.pdr, 100.0)
            << testCase.name << " has PDR > 100%";
        EXPECT_GT(metrics.latency.mean, 0.0)
            << testCase.name << " has non-positive mean latency";
        EXPECT_GE(metrics.latency.stdDev, 0.0)
            << testCase.name << " has negative latency stdDev";
        EXPECT_GE(metrics.latency.min, 0.0)
            << testCase.name << " has negative min latency";
        EXPECT_GE(metrics.latency.max, 0.0)
            << testCase.name << " has negative max latency";
        EXPECT_LE(metrics.latency.min, metrics.latency.max)
            << testCase.name << " has min latency > max latency";
        EXPECT_GE(metrics.jitter.mean, 0.0)
            << testCase.name << " has negative mean jitter";
        EXPECT_GE(metrics.jitter.stdDev, 0.0)
            << testCase.name << " has negative jitter stdDev";
        
        // Verify per-node metrics exist and are valid
        EXPECT_GT(metrics.perNodeMetrics.size(), 0)
            << testCase.name << " has no per-node metrics";
        
        for (const auto& [nodeId, nodeMetrics] : metrics.perNodeMetrics) {
            EXPECT_GE(nodeMetrics.throughput, 0.0)
                << testCase.name << " node " << nodeId << " has negative throughput";
            EXPECT_GE(nodeMetrics.pdr, 0.0)
                << testCase.name << " node " << nodeId << " has negative PDR";
            EXPECT_LE(nodeMetrics.pdr, 100.0)
                << testCase.name << " node " << nodeId << " has PDR > 100%";
        }
        
        // Step 6: Export to JSON
        std::string jsonPath = outputDir_ + "/metrics_" + testCase.name + ".json";
        ASSERT_NO_THROW(exporter.exportToJSON(metrics, jsonPath, config.computeHash()))
            << testCase.name << " JSON export failed";
        
        ASSERT_TRUE(fs::exists(jsonPath))
            << testCase.name << " JSON file not created";
        EXPECT_GT(fs::file_size(jsonPath), 0)
            << testCase.name << " JSON file is empty";
        
        // Verify JSON content
        std::ifstream jsonFile(jsonPath);
        ASSERT_TRUE(jsonFile.is_open())
            << testCase.name << " cannot open JSON file";
        std::string jsonContent((std::istreambuf_iterator<char>(jsonFile)),
                                std::istreambuf_iterator<char>());
        EXPECT_FALSE(jsonContent.empty())
            << testCase.name << " JSON content is empty";
        EXPECT_NE(jsonContent.find("\"throughput\""), std::string::npos)
            << testCase.name << " JSON missing throughput field";
        EXPECT_NE(jsonContent.find("\"pdr\""), std::string::npos)
            << testCase.name << " JSON missing pdr field";
        EXPECT_NE(jsonContent.find("\"latency\""), std::string::npos)
            << testCase.name << " JSON missing latency field";
        
        // Step 7: Export to CSV
        std::string csvPath = outputDir_ + "/metrics_" + testCase.name + ".csv";
        ASSERT_NO_THROW(exporter.exportToCSV(metrics, csvPath, config.computeHash()))
            << testCase.name << " CSV export failed";
        
        ASSERT_TRUE(fs::exists(csvPath))
            << testCase.name << " CSV file not created";
        EXPECT_GT(fs::file_size(csvPath), 0)
            << testCase.name << " CSV file is empty";
        
        // Verify CSV has headers
        std::ifstream csvFile(csvPath);
        ASSERT_TRUE(csvFile.is_open())
            << testCase.name << " cannot open CSV file";
        std::string headerLine;
        std::getline(csvFile, headerLine);
        EXPECT_NE(headerLine.find("throughput"), std::string::npos)
            << testCase.name << " CSV missing throughput header";
        EXPECT_NE(headerLine.find("pdr"), std::string::npos)
            << testCase.name << " CSV missing pdr header";
    }
}

/**
 * Test metrics tolerance: Verify metrics calculations are consistent
 * across multiple runs with different seeds
 */
TEST_F(EndToEndIntegrationTest, MetricsConsistencyAcrossSeeds) {
    thz::exec::SimulationExecutor executor;
    executor.setOutputDirectory(outputDir_);
    thz::metrics::TraceParser parser;
    thz::metrics::MetricsCalculator calculator;
    
    // Run same configuration with different seeds
    std::vector<int> seeds = {111, 222, 333, 444, 555};
    std::vector<thz::MetricsResult> allMetrics;
    
    for (int seed : seeds) {
        auto config = thz::config::SimulationConfig::createNanoscale();
        config.setRandomSeed(seed);
        config.setSimulationDuration(1.0);
        
        auto result = executor.execute(config);
        ASSERT_EQ(result.status, thz::ExecutionStatus::COMPLETED);
        
        auto traceData = parser.parseTraceFile(result.traceFilePath);
        auto metrics = calculator.calculateMetrics(traceData, config.getSimulationDuration());
        allMetrics.push_back(metrics);
    }
    
    // Verify all runs produced valid metrics
    for (size_t i = 0; i < allMetrics.size(); ++i) {
        EXPECT_GE(allMetrics[i].throughput, 0.0) << "Run " << i;
        EXPECT_GE(allMetrics[i].pdr, 0.0) << "Run " << i;
        EXPECT_LE(allMetrics[i].pdr, 100.0) << "Run " << i;
        EXPECT_GT(allMetrics[i].latency.mean, 0.0) << "Run " << i;
    }
    
    // Calculate mean and variance of metrics across runs
    double meanThroughput = 0.0;
    double meanPDR = 0.0;
    for (const auto& m : allMetrics) {
        meanThroughput += m.throughput;
        meanPDR += m.pdr;
    }
    meanThroughput /= allMetrics.size();
    meanPDR /= allMetrics.size();
    
    // Verify metrics are reasonably consistent (coefficient of variation < 50%)
    // This is a sanity check, not a strict requirement
    double throughputVariance = 0.0;
    double pdrVariance = 0.0;
    for (const auto& m : allMetrics) {
        throughputVariance += std::pow(m.throughput - meanThroughput, 2);
        pdrVariance += std::pow(m.pdr - meanPDR, 2);
    }
    throughputVariance /= allMetrics.size();
    pdrVariance /= allMetrics.size();
    
    double throughputCV = std::sqrt(throughputVariance) / meanThroughput;
    double pdrCV = std::sqrt(pdrVariance) / meanPDR;
    
    // Log statistics for debugging
    std::cout << "Throughput: mean=" << meanThroughput 
              << " CV=" << throughputCV << std::endl;
    std::cout << "PDR: mean=" << meanPDR 
              << " CV=" << pdrCV << std::endl;
    
    // Sanity check: metrics shouldn't vary wildly
    EXPECT_LT(throughputCV, 0.5) << "Throughput varies too much across seeds";
    EXPECT_LT(pdrCV, 0.5) << "PDR varies too much across seeds";
}
