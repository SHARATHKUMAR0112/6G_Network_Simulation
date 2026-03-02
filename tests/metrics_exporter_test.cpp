#include <gtest/gtest.h>
#include "thz/types.h"
#include "thz/exceptions.h"
#include "../src/metrics/metrics_exporter.h"
#include <fstream>
#include <sstream>
#include <filesystem>

using namespace thz;
using namespace thz::util;

class MetricsExporterTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create sample metrics result
        metricsResult.throughput = 125.456789;
        metricsResult.spectralEfficiency = 3.14159;
        metricsResult.pdr = 95.75;
        metricsResult.qos = 0.875;
        
        metricsResult.latency.mean = 12.345;
        metricsResult.latency.stdDev = 2.456;
        metricsResult.latency.min = 8.123;
        metricsResult.latency.max = 18.987;
        metricsResult.latency.p50 = 11.234;
        metricsResult.latency.p95 = 16.789;
        metricsResult.latency.p99 = 17.890;
        
        metricsResult.jitter.mean = 1.234;
        metricsResult.jitter.stdDev = 0.567;
        
        // Add per-node metrics
        NodeMetrics node1;
        node1.nodeId = 1;
        node1.throughput = 62.5;
        node1.pdr = 96.0;
        node1.latency.mean = 11.5;
        node1.latency.stdDev = 2.1;
        node1.latency.min = 8.0;
        node1.latency.max = 17.0;
        node1.latency.p50 = 11.0;
        node1.latency.p95 = 15.5;
        node1.latency.p99 = 16.8;
        node1.jitter.mean = 1.1;
        node1.jitter.stdDev = 0.5;
        
        NodeMetrics node2;
        node2.nodeId = 2;
        node2.throughput = 63.0;
        node2.pdr = 95.5;
        node2.latency.mean = 13.2;
        node2.latency.stdDev = 2.8;
        node2.latency.min = 8.5;
        node2.latency.max = 19.0;
        node2.latency.p50 = 12.5;
        node2.latency.p95 = 17.5;
        node2.latency.p99 = 18.5;
        node2.jitter.mean = 1.4;
        node2.jitter.stdDev = 0.6;
        
        metricsResult.perNodeMetrics[1] = node1;
        metricsResult.perNodeMetrics[2] = node2;
    }
    
    void TearDown() override {
        // Clean up test files
        if (std::filesystem::exists("test_metrics.json")) {
            std::filesystem::remove("test_metrics.json");
        }
        if (std::filesystem::exists("test_metrics.csv")) {
            std::filesystem::remove("test_metrics.csv");
        }
    }
    
    MetricsResult metricsResult;
};

TEST_F(MetricsExporterTest, ExportToJSONCreatesFile) {
    MetricsExporter::exportToJSON(metricsResult, "test_metrics.json", 
                                  "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    EXPECT_TRUE(std::filesystem::exists("test_metrics.json"));
}

TEST_F(MetricsExporterTest, ExportToJSONContainsMetadata) {
    MetricsExporter::exportToJSON(metricsResult, "test_metrics.json", 
                                  "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    std::ifstream inFile("test_metrics.json");
    std::stringstream buffer;
    buffer << inFile.rdbuf();
    std::string content = buffer.str();
    
    EXPECT_NE(content.find("\"metadata\""), std::string::npos);
    EXPECT_NE(content.find("\"configHash\": \"abc123\""), std::string::npos);
    EXPECT_NE(content.find("\"timestamp\": \"2024-01-15T10:30:00\""), std::string::npos);
    EXPECT_NE(content.find("\"version\": \"1.0.0\""), std::string::npos);
}

TEST_F(MetricsExporterTest, ExportToJSONContainsAggregateMetrics) {
    MetricsExporter::exportToJSON(metricsResult, "test_metrics.json", 
                                  "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    std::ifstream inFile("test_metrics.json");
    std::stringstream buffer;
    buffer << inFile.rdbuf();
    std::string content = buffer.str();
    
    EXPECT_NE(content.find("\"aggregateMetrics\""), std::string::npos);
    EXPECT_NE(content.find("\"throughput\""), std::string::npos);
    EXPECT_NE(content.find("\"spectralEfficiency\""), std::string::npos);
    EXPECT_NE(content.find("\"pdr\""), std::string::npos);
    EXPECT_NE(content.find("\"qos\""), std::string::npos);
    EXPECT_NE(content.find("\"latency\""), std::string::npos);
    EXPECT_NE(content.find("\"jitter\""), std::string::npos);
}

TEST_F(MetricsExporterTest, ExportToJSONContainsPerNodeMetrics) {
    MetricsExporter::exportToJSON(metricsResult, "test_metrics.json", 
                                  "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    std::ifstream inFile("test_metrics.json");
    std::stringstream buffer;
    buffer << inFile.rdbuf();
    std::string content = buffer.str();
    
    EXPECT_NE(content.find("\"perNodeMetrics\""), std::string::npos);
    EXPECT_NE(content.find("\"nodeId\": 1"), std::string::npos);
    EXPECT_NE(content.find("\"nodeId\": 2"), std::string::npos);
}

TEST_F(MetricsExporterTest, ExportToJSONIsValidJSON) {
    // This test verifies that the exported JSON is parseable
    EXPECT_NO_THROW({
        MetricsExporter::exportToJSON(metricsResult, "test_metrics.json", 
                                      "abc123", "2024-01-15T10:30:00", "1.0.0");
    });
    
    // The exportToJSON method internally validates the JSON
    // If it doesn't throw, the JSON is valid
}

TEST_F(MetricsExporterTest, ExportToCSVCreatesFile) {
    MetricsExporter::exportToCSV(metricsResult, "test_metrics.csv", 
                                 "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    EXPECT_TRUE(std::filesystem::exists("test_metrics.csv"));
}

TEST_F(MetricsExporterTest, ExportToCSVContainsMetadata) {
    MetricsExporter::exportToCSV(metricsResult, "test_metrics.csv", 
                                 "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    std::ifstream inFile("test_metrics.csv");
    std::stringstream buffer;
    buffer << inFile.rdbuf();
    std::string content = buffer.str();
    
    EXPECT_NE(content.find("# Config Hash: abc123"), std::string::npos);
    EXPECT_NE(content.find("# Timestamp: 2024-01-15T10:30:00"), std::string::npos);
    EXPECT_NE(content.find("# Version: 1.0.0"), std::string::npos);
}

TEST_F(MetricsExporterTest, ExportToCSVContainsHeaders) {
    MetricsExporter::exportToCSV(metricsResult, "test_metrics.csv", 
                                 "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    std::ifstream inFile("test_metrics.csv");
    std::stringstream buffer;
    buffer << inFile.rdbuf();
    std::string content = buffer.str();
    
    EXPECT_NE(content.find("Metric,Value,Unit"), std::string::npos);
    EXPECT_NE(content.find("NodeID,Throughput(Mbps),PDR(%)"), std::string::npos);
}

TEST_F(MetricsExporterTest, ExportToCSVContainsAggregateMetrics) {
    MetricsExporter::exportToCSV(metricsResult, "test_metrics.csv", 
                                 "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    std::ifstream inFile("test_metrics.csv");
    std::stringstream buffer;
    buffer << inFile.rdbuf();
    std::string content = buffer.str();
    
    EXPECT_NE(content.find("Throughput,"), std::string::npos);
    EXPECT_NE(content.find("Spectral Efficiency,"), std::string::npos);
    EXPECT_NE(content.find("PDR,"), std::string::npos);
    EXPECT_NE(content.find("QoS,"), std::string::npos);
    EXPECT_NE(content.find("Latency Mean,"), std::string::npos);
    EXPECT_NE(content.find("Jitter Mean,"), std::string::npos);
}

TEST_F(MetricsExporterTest, ExportToCSVContainsPerNodeMetrics) {
    MetricsExporter::exportToCSV(metricsResult, "test_metrics.csv", 
                                 "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    std::ifstream inFile("test_metrics.csv");
    std::stringstream buffer;
    buffer << inFile.rdbuf();
    std::string content = buffer.str();
    
    // Check for node IDs in per-node section
    EXPECT_NE(content.find("1,"), std::string::npos);
    EXPECT_NE(content.find("2,"), std::string::npos);
}

TEST_F(MetricsExporterTest, ExportToCSVIsCommaDelimited) {
    MetricsExporter::exportToCSV(metricsResult, "test_metrics.csv", 
                                 "abc123", "2024-01-15T10:30:00", "1.0.0");
    
    std::ifstream inFile("test_metrics.csv");
    std::string line;
    bool foundDataLine = false;
    
    while (std::getline(inFile, line)) {
        // Skip comment lines
        if (line.empty() || line[0] == '#') continue;
        
        // Check that data lines contain commas
        if (line.find(',') != std::string::npos) {
            foundDataLine = true;
            break;
        }
    }
    
    EXPECT_TRUE(foundDataLine);
}

TEST_F(MetricsExporterTest, ExportWithEmptyPerNodeMetrics) {
    MetricsResult emptyNodeMetrics;
    emptyNodeMetrics.throughput = 100.0;
    emptyNodeMetrics.pdr = 95.0;
    emptyNodeMetrics.latency.mean = 10.0;
    emptyNodeMetrics.jitter.mean = 1.0;
    
    EXPECT_NO_THROW({
        MetricsExporter::exportToJSON(emptyNodeMetrics, "test_metrics.json", 
                                      "abc123", "2024-01-15T10:30:00", "1.0.0");
        MetricsExporter::exportToCSV(emptyNodeMetrics, "test_metrics.csv", 
                                     "abc123", "2024-01-15T10:30:00", "1.0.0");
    });
}

TEST_F(MetricsExporterTest, ExportWithDefaultTimestamp) {
    // Test that exporter generates timestamp when not provided
    EXPECT_NO_THROW({
        MetricsExporter::exportToJSON(metricsResult, "test_metrics.json", "abc123");
        MetricsExporter::exportToCSV(metricsResult, "test_metrics.csv", "abc123");
    });
    
    // Verify files were created
    EXPECT_TRUE(std::filesystem::exists("test_metrics.json"));
    EXPECT_TRUE(std::filesystem::exists("test_metrics.csv"));
}

TEST_F(MetricsExporterTest, ExportToInvalidPathThrowsIOError) {
    // Try to write to an invalid path
    EXPECT_THROW({
        MetricsExporter::exportToJSON(metricsResult, "/invalid/path/test.json");
    }, IOError);
    
    EXPECT_THROW({
        MetricsExporter::exportToCSV(metricsResult, "/invalid/path/test.csv");
    }, IOError);
}
