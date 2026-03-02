#ifndef THZ_METRICS_CALCULATOR_H
#define THZ_METRICS_CALCULATOR_H

#include "thz/types.h"
#include <vector>
#include <map>

namespace thz {
namespace metrics {

/**
 * @brief MetricsCalculator class for computing network performance metrics from trace data
 * 
 * This class provides methods to calculate various network performance metrics including:
 * - Throughput (aggregate and per-node)
 * - Latency statistics (mean, std dev, min, max, percentiles)
 * - Jitter (delay variation)
 * - Packet Delivery Ratio (PDR)
 * - Quality of Service (QoS) composite score
 * - Spectral efficiency
 */
class MetricsCalculator {
public:
    /**
     * @brief Calculate aggregate throughput from trace data
     * @param traceData Vector of trace entries
     * @param simulationDuration Simulation duration in seconds
     * @return Throughput in Mbps
     */
    static double calculateThroughput(const std::vector<TraceEntry>& traceData, 
                                     double simulationDuration);
    
    /**
     * @brief Calculate per-node throughput grouped by client_id
     * @param traceData Vector of trace entries
     * @param simulationDuration Simulation duration in seconds
     * @return Map of node ID to throughput in Mbps
     */
    static std::map<int, double> calculatePerNodeThroughput(
        const std::vector<TraceEntry>& traceData, 
        double simulationDuration);
    
    /**
     * @brief Calculate aggregate throughput (sum across all nodes)
     * @param perNodeThroughput Map of node ID to throughput
     * @return Total throughput in Mbps
     */
    static double calculateAggregateThroughput(
        const std::map<int, double>& perNodeThroughput);
    
    /**
     * @brief Calculate latency statistics from trace data
     * @param traceData Vector of trace entries
     * @return LatencyStats structure with mean, std dev, min, max, percentiles
     */
    static LatencyStats calculateLatencyStats(const std::vector<TraceEntry>& traceData);
    
    /**
     * @brief Calculate per-node latency statistics grouped by client_id
     * @param traceData Vector of trace entries
     * @return Map of node ID to latency statistics
     */
    static std::map<int, LatencyStats> calculatePerNodeLatency(
        const std::vector<TraceEntry>& traceData);
    
    /**
     * @brief Calculate jitter statistics from trace data
     * @param traceData Vector of trace entries
     * @return JitterStats structure with mean and std dev
     */
    static JitterStats calculateJitter(const std::vector<TraceEntry>& traceData);
    
    /**
     * @brief Calculate per-node jitter statistics grouped by client_id
     * @param traceData Vector of trace entries
     * @return Map of node ID to jitter statistics
     */
    static std::map<int, JitterStats> calculatePerNodeJitter(
        const std::vector<TraceEntry>& traceData);
    
    /**
     * @brief Calculate Packet Delivery Ratio (PDR)
     * @param traceData Vector of trace entries
     * @return PDR as percentage in range [0, 100]
     */
    static double calculatePDR(const std::vector<TraceEntry>& traceData);
    
    /**
     * @brief Calculate per-node PDR grouped by client_id
     * @param traceData Vector of trace entries
     * @return Map of node ID to PDR percentage
     */
    static std::map<int, double> calculatePerNodePDR(
        const std::vector<TraceEntry>& traceData);
    
    /**
     * @brief Calculate Quality of Service (QoS) composite score
     * @param metricsResult Metrics result containing throughput, latency, and PDR
     * @param throughputWeight Weight for throughput (default: 0.4)
     * @param latencyWeight Weight for latency (default: 0.3)
     * @param pdrWeight Weight for PDR (default: 0.3)
     * @return QoS score in range [0, 1]
     */
    static double calculateQoS(const MetricsResult& metricsResult,
                              double throughputWeight = 0.4,
                              double latencyWeight = 0.3,
                              double pdrWeight = 0.3);
    
    /**
     * @brief Calculate spectral efficiency
     * @param throughput Throughput in bps
     * @param bandwidth Bandwidth in Hz
     * @return Spectral efficiency in bits/s/Hz
     */
    static double calculateSpectralEfficiency(double throughput, double bandwidth);
    
    /**
     * @brief Validate metrics for correctness
     * @param metricsResult Metrics result to validate
     * @throws std::invalid_argument if metrics are invalid
     */
    static void validateMetrics(const MetricsResult& metricsResult);

private:
    /**
     * @brief Calculate mean of a vector of values
     */
    static double calculateMean(const std::vector<double>& values);
    
    /**
     * @brief Calculate standard deviation of a vector of values
     */
    static double calculateStdDev(const std::vector<double>& values, double mean);
    
    /**
     * @brief Calculate percentile of a sorted vector of values
     * @param sortedValues Sorted vector of values
     * @param percentile Percentile to calculate (0-100)
     */
    static double calculatePercentile(const std::vector<double>& sortedValues, double percentile);
};

} // namespace metrics
} // namespace thz

#endif // THZ_METRICS_CALCULATOR_H
