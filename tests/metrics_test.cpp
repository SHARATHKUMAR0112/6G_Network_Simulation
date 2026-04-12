#include <gtest/gtest.h>
#include "thz/metrics.h"

using namespace thz;

/**
 * @brief Test suite for metrics data structures
 * 
 * Tests the basic functionality of all metrics-related data structures:
 * - TraceEntry
 * - LatencyStats
 * - JitterStats
 * - NodeMetrics
 * - MetricsResult
 * - ExecutionResult
 */

// Test TraceEntry structure
TEST(MetricsTest, TraceEntryDefaultConstructor) {
    TraceEntry entry;
    
    EXPECT_EQ(entry.clientId, 0);
    EXPECT_EQ(entry.packetSize, 0);
    EXPECT_DOUBLE_EQ(entry.packetDelay, 0.0);
    EXPECT_FALSE(entry.success);
    EXPECT_FALSE(entry.discard);
}

TEST(MetricsTest, TraceEntryParameterizedConstructor) {
    TraceEntry entry(1, 1024, 150.5, true, false);
    
    EXPECT_EQ(entry.clientId, 1);
    EXPECT_EQ(entry.packetSize, 1024);
    EXPECT_DOUBLE_EQ(entry.packetDelay, 150.5);
    EXPECT_TRUE(entry.success);
    EXPECT_FALSE(entry.discard);
}

// Test LatencyStats structure
TEST(MetricsTest, LatencyStatsDefaultConstructor) {
    LatencyStats stats;
    
    EXPECT_DOUBLE_EQ(stats.mean, 0.0);
    EXPECT_DOUBLE_EQ(stats.stdDev, 0.0);
    EXPECT_DOUBLE_EQ(stats.min, 0.0);
    EXPECT_DOUBLE_EQ(stats.max, 0.0);
    EXPECT_DOUBLE_EQ(stats.p50, 0.0);
    EXPECT_DOUBLE_EQ(stats.p95, 0.0);
    EXPECT_DOUBLE_EQ(stats.p99, 0.0);
}

TEST(MetricsTest, LatencyStatsParameterizedConstructor) {
    LatencyStats stats(10.5, 2.3, 5.0, 20.0, 10.0, 18.0, 19.5);
    
    EXPECT_DOUBLE_EQ(stats.mean, 10.5);
    EXPECT_DOUBLE_EQ(stats.stdDev, 2.3);
    EXPECT_DOUBLE_EQ(stats.min, 5.0);
    EXPECT_DOUBLE_EQ(stats.max, 20.0);
    EXPECT_DOUBLE_EQ(stats.p50, 10.0);
    EXPECT_DOUBLE_EQ(stats.p95, 18.0);
    EXPECT_DOUBLE_EQ(stats.p99, 19.5);
}

// Test JitterStats structure
TEST(MetricsTest, JitterStatsDefaultConstructor) {
    JitterStats stats;
    
    EXPECT_DOUBLE_EQ(stats.mean, 0.0);
    EXPECT_DOUBLE_EQ(stats.stdDev, 0.0);
}

TEST(MetricsTest, JitterStatsParameterizedConstructor) {
    JitterStats stats(3.5, 1.2);
    
    EXPECT_DOUBLE_EQ(stats.mean, 3.5);
    EXPECT_DOUBLE_EQ(stats.stdDev, 1.2);
}

// Test NodeMetrics structure
TEST(MetricsTest, NodeMetricsDefaultConstructor) {
    NodeMetrics metrics;
    
    EXPECT_EQ(metrics.nodeId, 0);
    EXPECT_DOUBLE_EQ(metrics.throughput, 0.0);
    EXPECT_DOUBLE_EQ(metrics.pdr, 0.0);
    EXPECT_DOUBLE_EQ(metrics.latency.mean, 0.0);
    EXPECT_DOUBLE_EQ(metrics.jitter.mean, 0.0);
}

TEST(MetricsTest, NodeMetricsParameterizedConstructor) {
    LatencyStats latency(10.0, 2.0, 5.0, 15.0, 10.0, 14.0, 14.5);
    JitterStats jitter(2.5, 0.8);
    NodeMetrics metrics(1, 100.5, latency, jitter, 95.5);
    
    EXPECT_EQ(metrics.nodeId, 1);
    EXPECT_DOUBLE_EQ(metrics.throughput, 100.5);
    EXPECT_DOUBLE_EQ(metrics.pdr, 95.5);
    EXPECT_DOUBLE_EQ(metrics.latency.mean, 10.0);
    EXPECT_DOUBLE_EQ(metrics.jitter.mean, 2.5);
}

// Test MetricsResult structure
TEST(MetricsTest, MetricsResultDefaultConstructor) {
    MetricsResult result;
    
    EXPECT_DOUBLE_EQ(result.throughput, 0.0);
    EXPECT_DOUBLE_EQ(result.spectralEfficiency, 0.0);
    EXPECT_DOUBLE_EQ(result.pdr, 0.0);
    EXPECT_DOUBLE_EQ(result.qos, 0.0);
    EXPECT_TRUE(result.perNodeMetrics.empty());
}

TEST(MetricsTest, MetricsResultParameterizedConstructor) {
    LatencyStats latency(12.0, 3.0, 6.0, 18.0, 12.0, 17.0, 17.8);
    JitterStats jitter(3.0, 1.0);
    std::map<int, NodeMetrics> nodeMetrics;
    
    NodeMetrics node1(1, 50.0, latency, jitter, 96.0);
    nodeMetrics[1] = node1;
    
    MetricsResult result(200.5, 5.5, latency, jitter, 95.0, 0.85, nodeMetrics);
    
    EXPECT_DOUBLE_EQ(result.throughput, 200.5);
    EXPECT_DOUBLE_EQ(result.spectralEfficiency, 5.5);
    EXPECT_DOUBLE_EQ(result.pdr, 95.0);
    EXPECT_DOUBLE_EQ(result.qos, 0.85);
    EXPECT_EQ(result.perNodeMetrics.size(), 1);
    EXPECT_EQ(result.perNodeMetrics[1].nodeId, 1);
}

// Test ExecutionResult structure
TEST(MetricsTest, ExecutionResultDefaultConstructor) {
    ExecutionResult result;
    
    EXPECT_EQ(result.status, ExecutionStatus::PENDING);
    EXPECT_TRUE(result.traceFilePath.empty());
    EXPECT_TRUE(result.animationFilePath.empty());
    EXPECT_TRUE(result.errorMessage.empty());
    EXPECT_DOUBLE_EQ(result.executionTime, 0.0);
    EXPECT_TRUE(result.configHash.empty());
    EXPECT_FALSE(result.hasAnimation);
}

TEST(MetricsTest, ExecutionResultParameterizedConstructor) {
    ExecutionResult result(
        ExecutionStatus::COMPLETED,
        "/path/to/trace.txt",
        "",
        45.5,
        "abc123def456"
    );
    
    EXPECT_EQ(result.status, ExecutionStatus::COMPLETED);
    EXPECT_EQ(result.traceFilePath, "/path/to/trace.txt");
    EXPECT_TRUE(result.errorMessage.empty());
    EXPECT_DOUBLE_EQ(result.executionTime, 45.5);
    EXPECT_EQ(result.configHash, "abc123def456");
    EXPECT_FALSE(result.hasAnimation);  // Default constructor doesn't set animation
}

TEST(MetricsTest, ExecutionResultWithError) {
    ExecutionResult result(
        ExecutionStatus::FAILED,
        "",
        "Simulation crashed: out of memory",
        10.2,
        "xyz789"
    );
    
    EXPECT_EQ(result.status, ExecutionStatus::FAILED);
    EXPECT_TRUE(result.traceFilePath.empty());
    EXPECT_EQ(result.errorMessage, "Simulation crashed: out of memory");
    EXPECT_DOUBLE_EQ(result.executionTime, 10.2);
    EXPECT_EQ(result.configHash, "xyz789");
    EXPECT_FALSE(result.hasAnimation);
}

TEST(MetricsTest, ExecutionResultWithAnimation) {
    ExecutionResult result(
        ExecutionStatus::COMPLETED,
        "/path/to/trace.txt",
        "/path/to/animation.xml",
        "",
        45.5,
        "abc123def456",
        true
    );
    
    EXPECT_EQ(result.status, ExecutionStatus::COMPLETED);
    EXPECT_EQ(result.traceFilePath, "/path/to/trace.txt");
    EXPECT_EQ(result.animationFilePath, "/path/to/animation.xml");
    EXPECT_TRUE(result.errorMessage.empty());
    EXPECT_DOUBLE_EQ(result.executionTime, 45.5);
    EXPECT_EQ(result.configHash, "abc123def456");
    EXPECT_TRUE(result.hasAnimation);
}

// Test that structures can be copied
TEST(MetricsTest, StructuresCopyable) {
    TraceEntry entry1(1, 1024, 150.5, true, false);
    TraceEntry entry2 = entry1;
    
    EXPECT_EQ(entry2.clientId, entry1.clientId);
    EXPECT_EQ(entry2.packetSize, entry1.packetSize);
    EXPECT_DOUBLE_EQ(entry2.packetDelay, entry1.packetDelay);
    EXPECT_EQ(entry2.success, entry1.success);
    EXPECT_EQ(entry2.discard, entry1.discard);
}

// Test that structures can be assigned
TEST(MetricsTest, StructuresAssignable) {
    LatencyStats stats1(10.0, 2.0, 5.0, 15.0, 10.0, 14.0, 14.5);
    LatencyStats stats2;
    
    stats2 = stats1;
    
    EXPECT_DOUBLE_EQ(stats2.mean, stats1.mean);
    EXPECT_DOUBLE_EQ(stats2.stdDev, stats1.stdDev);
    EXPECT_DOUBLE_EQ(stats2.min, stats1.min);
    EXPECT_DOUBLE_EQ(stats2.max, stats1.max);
}
