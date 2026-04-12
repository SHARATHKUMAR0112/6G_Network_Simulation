#include <gtest/gtest.h>
#include "thz/types.h"

namespace thz {

// Forward declarations of utility functions
std::string toString(MACProtocol protocol);
std::string toString(ModulationScheme modulation);
std::string toString(AntennaType antenna);
std::string toString(ExecutionStatus status);
MACProtocol macProtocolFromString(const std::string& str);
ModulationScheme modulationSchemeFromString(const std::string& str);
AntennaType antennaTypeFromString(const std::string& str);
ExecutionStatus executionStatusFromString(const std::string& str);

} // namespace thz

// Test MACProtocol enum
TEST(TypesTest, MACProtocolEnum) {
    using namespace thz;
    
    EXPECT_EQ(toString(MACProtocol::CSMA), "CSMA");
    EXPECT_EQ(toString(MACProtocol::ADAPT_1), "ADAPT_1");
    EXPECT_EQ(toString(MACProtocol::CSMA_CA), "CSMA_CA");
    EXPECT_EQ(toString(MACProtocol::ADAPT_3), "ADAPT_3");
    
    EXPECT_EQ(macProtocolFromString("CSMA"), MACProtocol::CSMA);
    EXPECT_EQ(macProtocolFromString("ADAPT_1"), MACProtocol::ADAPT_1);
    EXPECT_EQ(macProtocolFromString("CSMA_CA"), MACProtocol::CSMA_CA);
    EXPECT_EQ(macProtocolFromString("ADAPT_3"), MACProtocol::ADAPT_3);
    
    EXPECT_THROW(macProtocolFromString("INVALID"), std::invalid_argument);
}

// Test ModulationScheme enum
TEST(TypesTest, ModulationSchemeEnum) {
    using namespace thz;
    
    EXPECT_EQ(toString(ModulationScheme::BPSK), "BPSK");
    EXPECT_EQ(toString(ModulationScheme::QPSK), "QPSK");
    EXPECT_EQ(toString(ModulationScheme::PSK_8), "PSK_8");
    EXPECT_EQ(toString(ModulationScheme::QAM_16), "QAM_16");
    EXPECT_EQ(toString(ModulationScheme::QAM_64), "QAM_64");
    
    EXPECT_EQ(modulationSchemeFromString("BPSK"), ModulationScheme::BPSK);
    EXPECT_EQ(modulationSchemeFromString("QPSK"), ModulationScheme::QPSK);
    EXPECT_EQ(modulationSchemeFromString("PSK_8"), ModulationScheme::PSK_8);
    EXPECT_EQ(modulationSchemeFromString("QAM_16"), ModulationScheme::QAM_16);
    EXPECT_EQ(modulationSchemeFromString("QAM_64"), ModulationScheme::QAM_64);
    
    EXPECT_THROW(modulationSchemeFromString("INVALID"), std::invalid_argument);
}

// Test AntennaType enum
TEST(TypesTest, AntennaTypeEnum) {
    using namespace thz;
    
    EXPECT_EQ(toString(AntennaType::DIRECTIONAL), "DIRECTIONAL");
    EXPECT_EQ(toString(AntennaType::OMNIDIRECTIONAL), "OMNIDIRECTIONAL");
    
    EXPECT_EQ(antennaTypeFromString("DIRECTIONAL"), AntennaType::DIRECTIONAL);
    EXPECT_EQ(antennaTypeFromString("OMNIDIRECTIONAL"), AntennaType::OMNIDIRECTIONAL);
    
    EXPECT_THROW(antennaTypeFromString("INVALID"), std::invalid_argument);
}

// Test ExecutionStatus enum
TEST(TypesTest, ExecutionStatusEnum) {
    using namespace thz;
    
    EXPECT_EQ(toString(ExecutionStatus::PENDING), "PENDING");
    EXPECT_EQ(toString(ExecutionStatus::RUNNING), "RUNNING");
    EXPECT_EQ(toString(ExecutionStatus::COMPLETED), "COMPLETED");
    EXPECT_EQ(toString(ExecutionStatus::FAILED), "FAILED");
    EXPECT_EQ(toString(ExecutionStatus::CACHED), "CACHED");
    
    EXPECT_EQ(executionStatusFromString("PENDING"), ExecutionStatus::PENDING);
    EXPECT_EQ(executionStatusFromString("RUNNING"), ExecutionStatus::RUNNING);
    EXPECT_EQ(executionStatusFromString("COMPLETED"), ExecutionStatus::COMPLETED);
    EXPECT_EQ(executionStatusFromString("FAILED"), ExecutionStatus::FAILED);
    EXPECT_EQ(executionStatusFromString("CACHED"), ExecutionStatus::CACHED);
    
    EXPECT_THROW(executionStatusFromString("INVALID"), std::invalid_argument);
}

// Test TraceEntry structure
TEST(TypesTest, TraceEntryStructure) {
    using namespace thz;
    
    TraceEntry entry;
    entry.clientId = 1;
    entry.packetSize = 1024;
    entry.packetDelay = 5.5;
    entry.success = true;
    entry.discard = false;
    
    EXPECT_EQ(entry.clientId, 1);
    EXPECT_EQ(entry.packetSize, 1024);
    EXPECT_DOUBLE_EQ(entry.packetDelay, 5.5);
    EXPECT_TRUE(entry.success);
    EXPECT_FALSE(entry.discard);
}

// Test LatencyStats structure
TEST(TypesTest, LatencyStatsStructure) {
    using namespace thz;
    
    LatencyStats stats;
    stats.mean = 10.5;
    stats.stdDev = 2.3;
    stats.min = 5.0;
    stats.max = 20.0;
    stats.p50 = 10.0;
    stats.p95 = 18.0;
    stats.p99 = 19.5;
    
    EXPECT_DOUBLE_EQ(stats.mean, 10.5);
    EXPECT_DOUBLE_EQ(stats.stdDev, 2.3);
    EXPECT_DOUBLE_EQ(stats.min, 5.0);
    EXPECT_DOUBLE_EQ(stats.max, 20.0);
    EXPECT_DOUBLE_EQ(stats.p50, 10.0);
    EXPECT_DOUBLE_EQ(stats.p95, 18.0);
    EXPECT_DOUBLE_EQ(stats.p99, 19.5);
}

// Test JitterStats structure
TEST(TypesTest, JitterStatsStructure) {
    using namespace thz;
    
    JitterStats stats;
    stats.mean = 1.5;
    stats.stdDev = 0.5;
    
    EXPECT_DOUBLE_EQ(stats.mean, 1.5);
    EXPECT_DOUBLE_EQ(stats.stdDev, 0.5);
}

// Test NodeMetrics structure
TEST(TypesTest, NodeMetricsStructure) {
    using namespace thz;
    
    NodeMetrics metrics;
    metrics.nodeId = 1;
    metrics.throughput = 100.5;
    metrics.latency.mean = 10.0;
    metrics.jitter.mean = 1.0;
    metrics.pdr = 95.5;
    
    EXPECT_EQ(metrics.nodeId, 1);
    EXPECT_DOUBLE_EQ(metrics.throughput, 100.5);
    EXPECT_DOUBLE_EQ(metrics.latency.mean, 10.0);
    EXPECT_DOUBLE_EQ(metrics.jitter.mean, 1.0);
    EXPECT_DOUBLE_EQ(metrics.pdr, 95.5);
}

// Test MetricsResult structure
TEST(TypesTest, MetricsResultStructure) {
    using namespace thz;
    
    MetricsResult result;
    result.throughput = 500.0;
    result.spectralEfficiency = 2.5;
    result.latency.mean = 10.0;
    result.jitter.mean = 1.0;
    result.pdr = 98.0;
    result.qos = 0.95;
    
    NodeMetrics nodeMetrics;
    nodeMetrics.nodeId = 1;
    nodeMetrics.throughput = 100.0;
    result.perNodeMetrics[1] = nodeMetrics;
    
    EXPECT_DOUBLE_EQ(result.throughput, 500.0);
    EXPECT_DOUBLE_EQ(result.spectralEfficiency, 2.5);
    EXPECT_DOUBLE_EQ(result.latency.mean, 10.0);
    EXPECT_DOUBLE_EQ(result.jitter.mean, 1.0);
    EXPECT_DOUBLE_EQ(result.pdr, 98.0);
    EXPECT_DOUBLE_EQ(result.qos, 0.95);
    EXPECT_EQ(result.perNodeMetrics.size(), 1);
    EXPECT_EQ(result.perNodeMetrics[1].nodeId, 1);
}

// Test ExecutionResult structure
TEST(TypesTest, ExecutionResultStructure) {
    using namespace thz;
    
    ExecutionResult result;
    result.status = ExecutionStatus::COMPLETED;
    result.traceFilePath = "/path/to/trace.txt";
    result.animationFilePath = "/path/to/animation.xml";
    result.errorMessage = "";
    result.executionTime = 123.45;
    result.configHash = "abc123";
    result.hasAnimation = true;
    
    EXPECT_EQ(result.status, ExecutionStatus::COMPLETED);
    EXPECT_EQ(result.traceFilePath, "/path/to/trace.txt");
    EXPECT_EQ(result.animationFilePath, "/path/to/animation.xml");
    EXPECT_EQ(result.errorMessage, "");
    EXPECT_DOUBLE_EQ(result.executionTime, 123.45);
    EXPECT_EQ(result.configHash, "abc123");
    EXPECT_TRUE(result.hasAnimation);
}
