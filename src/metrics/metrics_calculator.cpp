#include "metrics_calculator.h"
#include "thz/exceptions.h"
#include <algorithm>
#include <numeric>
#include <cmath>
#include <stdexcept>

namespace thz {
namespace metrics {

// ============================================================================
// Throughput Calculation (Task 14.1)
// ============================================================================

double MetricsCalculator::calculateThroughput(
    const std::vector<TraceEntry>& traceData, 
    double simulationDuration) {
    
    if (simulationDuration <= 0.0) {
        throw std::invalid_argument("Simulation duration must be positive");
    }
    
    // Sum packet sizes only for packets with success=1
    long long totalBytes = 0;
    for (const auto& entry : traceData) {
        if (entry.success) {
            totalBytes += entry.packetSize;
        }
    }
    
    // Calculate throughput: (sum_bytes * 8) / duration_seconds
    // Result in Mbps (megabits per second)
    double throughputMbps = (totalBytes * 8.0) / (simulationDuration * 1e6);
    
    return throughputMbps;
}

std::map<int, double> MetricsCalculator::calculatePerNodeThroughput(
    const std::vector<TraceEntry>& traceData, 
    double simulationDuration) {
    
    if (simulationDuration <= 0.0) {
        throw std::invalid_argument("Simulation duration must be positive");
    }
    
    // Group packets by client_id
    std::map<int, long long> bytesPerNode;
    
    for (const auto& entry : traceData) {
        if (entry.success) {
            bytesPerNode[entry.clientId] += entry.packetSize;
        }
    }
    
    // Calculate throughput for each node
    std::map<int, double> throughputPerNode;
    for (const auto& pair : bytesPerNode) {
        int nodeId = pair.first;
        long long totalBytes = pair.second;
        double throughputMbps = (totalBytes * 8.0) / (simulationDuration * 1e6);
        throughputPerNode[nodeId] = throughputMbps;
    }
    
    return throughputPerNode;
}

double MetricsCalculator::calculateAggregateThroughput(
    const std::map<int, double>& perNodeThroughput) {
    
    double totalThroughput = 0.0;
    for (const auto& pair : perNodeThroughput) {
        totalThroughput += pair.second;
    }
    
    return totalThroughput;
}

// ============================================================================
// Latency Analysis (Task 14.4)
// ============================================================================

LatencyStats MetricsCalculator::calculateLatencyStats(
    const std::vector<TraceEntry>& traceData) {
    
    // Extract packet_delay values only for packets with success=1
    std::vector<double> delays;
    for (const auto& entry : traceData) {
        if (entry.success) {
            delays.push_back(entry.packetDelay);
        }
    }
    
    if (delays.empty()) {
        throw std::invalid_argument("No successful packets found for latency calculation");
    }
    
    // Calculate mean
    double mean = calculateMean(delays);
    
    // Calculate standard deviation
    double stdDev = calculateStdDev(delays, mean);
    
    // Calculate min and max
    double minDelay = *std::min_element(delays.begin(), delays.end());
    double maxDelay = *std::max_element(delays.begin(), delays.end());
    
    // Sort for percentile calculation
    std::vector<double> sortedDelays = delays;
    std::sort(sortedDelays.begin(), sortedDelays.end());
    
    // Calculate percentiles
    double p50 = calculatePercentile(sortedDelays, 50.0);
    double p95 = calculatePercentile(sortedDelays, 95.0);
    double p99 = calculatePercentile(sortedDelays, 99.0);
    
    // Convert all results from microseconds to milliseconds
    LatencyStats stats;
    stats.mean = mean / 1000.0;
    stats.stdDev = stdDev / 1000.0;
    stats.min = minDelay / 1000.0;
    stats.max = maxDelay / 1000.0;
    stats.p50 = p50 / 1000.0;
    stats.p95 = p95 / 1000.0;
    stats.p99 = p99 / 1000.0;
    
    return stats;
}

std::map<int, LatencyStats> MetricsCalculator::calculatePerNodeLatency(
    const std::vector<TraceEntry>& traceData) {
    
    // Group packets by client_id
    std::map<int, std::vector<TraceEntry>> packetsPerNode;
    
    for (const auto& entry : traceData) {
        packetsPerNode[entry.clientId].push_back(entry);
    }
    
    // Calculate latency for each node
    std::map<int, LatencyStats> latencyPerNode;
    for (const auto& pair : packetsPerNode) {
        int nodeId = pair.first;
        const std::vector<TraceEntry>& nodePackets = pair.second;
        
        try {
            latencyPerNode[nodeId] = calculateLatencyStats(nodePackets);
        } catch (const std::invalid_argument&) {
            // Node has no successful packets, skip
            continue;
        }
    }
    
    return latencyPerNode;
}

// ============================================================================
// Jitter Calculation (Task 14.6)
// ============================================================================

JitterStats MetricsCalculator::calculateJitter(
    const std::vector<TraceEntry>& traceData) {
    
    // Extract packet_delay values only for packets with success=1
    std::vector<double> delays;
    for (const auto& entry : traceData) {
        if (entry.success) {
            delays.push_back(entry.packetDelay);
        }
    }
    
    if (delays.size() < 2) {
        throw std::invalid_argument("Need at least 2 successful packets for jitter calculation");
    }
    
    // Compute differences between consecutive packet delays
    std::vector<double> jitterValues;
    for (size_t i = 1; i < delays.size(); ++i) {
        double jitter = std::abs(delays[i] - delays[i-1]);
        jitterValues.push_back(jitter);
    }
    
    // Calculate mean jitter
    double meanJitter = calculateMean(jitterValues);
    
    // Calculate standard deviation of jitter
    double stdDevJitter = calculateStdDev(jitterValues, meanJitter);
    
    // Convert all results from microseconds to milliseconds
    JitterStats stats;
    stats.mean = meanJitter / 1000.0;
    stats.stdDev = stdDevJitter / 1000.0;
    
    return stats;
}

std::map<int, JitterStats> MetricsCalculator::calculatePerNodeJitter(
    const std::vector<TraceEntry>& traceData) {
    
    // Group packets by client_id and maintain order by timestamp
    std::map<int, std::vector<TraceEntry>> packetsPerNode;
    
    for (const auto& entry : traceData) {
        packetsPerNode[entry.clientId].push_back(entry);
    }
    
    // Calculate jitter for each node
    std::map<int, JitterStats> jitterPerNode;
    for (const auto& pair : packetsPerNode) {
        int nodeId = pair.first;
        const std::vector<TraceEntry>& nodePackets = pair.second;
        
        try {
            jitterPerNode[nodeId] = calculateJitter(nodePackets);
        } catch (const std::invalid_argument&) {
            // Node has insufficient successful packets, skip
            continue;
        }
    }
    
    return jitterPerNode;
}

// ============================================================================
// PDR Calculation (Task 14.9)
// ============================================================================

double MetricsCalculator::calculatePDR(const std::vector<TraceEntry>& traceData) {
    
    if (traceData.empty()) {
        return 0.0;
    }
    
    // Count packets with success=1
    int successfulCount = 0;
    for (const auto& entry : traceData) {
        if (entry.success) {
            successfulCount++;
        }
    }
    
    // Count total packets transmitted
    int totalCount = traceData.size();
    
    // Calculate ratio: (successful_count / total_count) * 100
    double pdr = (static_cast<double>(successfulCount) / totalCount) * 100.0;
    
    return pdr;
}

std::map<int, double> MetricsCalculator::calculatePerNodePDR(
    const std::vector<TraceEntry>& traceData) {
    
    // Group packets by client_id
    std::map<int, std::vector<TraceEntry>> packetsPerNode;
    
    for (const auto& entry : traceData) {
        packetsPerNode[entry.clientId].push_back(entry);
    }
    
    // Calculate PDR for each node
    std::map<int, double> pdrPerNode;
    for (const auto& pair : packetsPerNode) {
        int nodeId = pair.first;
        const std::vector<TraceEntry>& nodePackets = pair.second;
        pdrPerNode[nodeId] = calculatePDR(nodePackets);
    }
    
    return pdrPerNode;
}

// ============================================================================
// QoS and Spectral Efficiency (Task 14.11)
// ============================================================================

double MetricsCalculator::calculateQoS(const MetricsResult& metricsResult,
                                       double throughputWeight,
                                       double latencyWeight,
                                       double pdrWeight) {
    
    // Validate weights sum to 1.0 (with small tolerance)
    double weightSum = throughputWeight + latencyWeight + pdrWeight;
    if (std::abs(weightSum - 1.0) > 0.001) {
        throw std::invalid_argument("QoS weights must sum to 1.0");
    }
    
    // Normalize throughput to [0, 1] range
    // Assuming max throughput of 10 Gbps (10000 Mbps) for normalization
    const double MAX_THROUGHPUT = 10000.0;
    double normalizedThroughput = std::min(metricsResult.throughput / MAX_THROUGHPUT, 1.0);
    
    // Normalize latency to [0, 1] range (inverted: lower is better)
    // Assuming max acceptable latency of 100 ms
    const double MAX_LATENCY = 100.0;
    double normalizedLatency = 1.0 - std::min(metricsResult.latency.mean / MAX_LATENCY, 1.0);
    
    // Normalize PDR to [0, 1] range (already in [0, 100], divide by 100)
    double normalizedPDR = metricsResult.pdr / 100.0;
    
    // Apply weighted combination
    double qos = (throughputWeight * normalizedThroughput) +
                 (latencyWeight * normalizedLatency) +
                 (pdrWeight * normalizedPDR);
    
    return qos;
}

double MetricsCalculator::calculateSpectralEfficiency(double throughput, double bandwidth) {
    
    if (bandwidth <= 0.0) {
        throw std::invalid_argument("Bandwidth must be positive");
    }
    
    // Calculate: throughput_bps / bandwidth_hz
    // throughput is in Mbps, convert to bps
    double throughputBps = throughput * 1e6;
    
    // Express result in bits/s/Hz
    double spectralEfficiency = throughputBps / bandwidth;
    
    return spectralEfficiency;
}

// ============================================================================
// Metrics Validation (Task 14.13)
// ============================================================================

void MetricsCalculator::validateMetrics(const MetricsResult& metricsResult) {
    
    // Check throughput >= 0
    if (metricsResult.throughput < 0.0) {
        throw std::invalid_argument("Throughput must be non-negative, got: " + 
                                   std::to_string(metricsResult.throughput));
    }
    
    // Check latency > 0 for non-empty data
    if (metricsResult.latency.mean <= 0.0) {
        throw std::invalid_argument("Latency mean must be positive, got: " + 
                                   std::to_string(metricsResult.latency.mean));
    }
    
    // Check PDR in range [0, 100]
    if (metricsResult.pdr < 0.0 || metricsResult.pdr > 100.0) {
        throw std::invalid_argument("PDR must be in range [0, 100], got: " + 
                                   std::to_string(metricsResult.pdr));
    }
    
    // Check jitter >= 0
    if (metricsResult.jitter.mean < 0.0) {
        throw std::invalid_argument("Jitter must be non-negative, got: " + 
                                   std::to_string(metricsResult.jitter.mean));
    }
}

// ============================================================================
// Private Helper Methods
// ============================================================================

double MetricsCalculator::calculateMean(const std::vector<double>& values) {
    if (values.empty()) {
        return 0.0;
    }
    
    double sum = std::accumulate(values.begin(), values.end(), 0.0);
    return sum / values.size();
}

double MetricsCalculator::calculateStdDev(const std::vector<double>& values, double mean) {
    if (values.size() <= 1) {
        return 0.0;
    }
    
    double sumSquaredDiff = 0.0;
    for (const auto& value : values) {
        double diff = value - mean;
        sumSquaredDiff += diff * diff;
    }
    
    return std::sqrt(sumSquaredDiff / (values.size() - 1));
}

double MetricsCalculator::calculatePercentile(const std::vector<double>& sortedValues, 
                                              double percentile) {
    if (sortedValues.empty()) {
        return 0.0;
    }
    
    if (sortedValues.size() == 1) {
        return sortedValues[0];
    }
    
    // Use linear interpolation method
    double rank = (percentile / 100.0) * (sortedValues.size() - 1);
    size_t lowerIndex = static_cast<size_t>(std::floor(rank));
    size_t upperIndex = static_cast<size_t>(std::ceil(rank));
    
    if (lowerIndex == upperIndex) {
        return sortedValues[lowerIndex];
    }
    
    double fraction = rank - lowerIndex;
    return sortedValues[lowerIndex] + fraction * (sortedValues[upperIndex] - sortedValues[lowerIndex]);
}

} // namespace metrics
} // namespace thz