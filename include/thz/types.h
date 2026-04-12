#ifndef THZ_TYPES_H
#define THZ_TYPES_H

#include <string>
#include <map>

namespace thz {

// MAC Protocol enumeration
enum class MACProtocol {
    CSMA,      // 0-way handshake
    ADAPT_1,   // 1-way handshake
    CSMA_CA,   // 2-way handshake
    ADAPT_3    // 3-way handshake
};

// Modulation Scheme enumeration
enum class ModulationScheme {
    BPSK,
    QPSK,
    PSK_8,
    QAM_16,
    QAM_64
};

// Antenna Type enumeration
enum class AntennaType {
    DIRECTIONAL,
    OMNIDIRECTIONAL
};

// Execution Status enumeration
enum class ExecutionStatus {
    PENDING,
    RUNNING,
    COMPLETED,
    FAILED,
    CACHED
};

// Trace Entry structure
struct TraceEntry {
    int clientId = 0;
    int packetSize = 0;      // bytes
    double packetDelay = 0.0;  // microseconds
    bool success = false;
    bool discard = false;
    
    // Default constructor
    TraceEntry() = default;
    
    // Parameterized constructor
    TraceEntry(int cid, int psize, double pdelay, bool succ, bool disc)
        : clientId(cid), packetSize(psize), packetDelay(pdelay), 
          success(succ), discard(disc) {}
};

// Latency Statistics structure
struct LatencyStats {
    double mean = 0.0;      // ms
    double stdDev = 0.0;    // ms
    double min = 0.0;       // ms
    double max = 0.0;       // ms
    double p50 = 0.0;       // ms (50th percentile)
    double p95 = 0.0;       // ms (95th percentile)
    double p99 = 0.0;       // ms (99th percentile)
    
    // Default constructor
    LatencyStats() = default;
    
    // Parameterized constructor
    LatencyStats(double m, double sd, double mn, double mx, double p_50, double p_95, double p_99)
        : mean(m), stdDev(sd), min(mn), max(mx), p50(p_50), p95(p_95), p99(p_99) {}
};

// Jitter Statistics structure
struct JitterStats {
    double mean = 0.0;      // ms
    double stdDev = 0.0;    // ms
    
    // Default constructor
    JitterStats() = default;
    
    // Parameterized constructor
    JitterStats(double m, double sd)
        : mean(m), stdDev(sd) {}
};

// Node Metrics structure
struct NodeMetrics {
    int nodeId = 0;
    double throughput = 0.0;
    LatencyStats latency;
    JitterStats jitter;
    double pdr = 0.0;
    
    // Default constructor
    NodeMetrics() = default;
    
    // Parameterized constructor
    NodeMetrics(int nid, double tp, const LatencyStats& lat, const JitterStats& jit, double p)
        : nodeId(nid), throughput(tp), latency(lat), jitter(jit), pdr(p) {}
};

// Metrics Result structure
struct MetricsResult {
    double throughput = 0.0;           // Mbps
    double spectralEfficiency = 0.0;   // bits/s/Hz
    LatencyStats latency;
    JitterStats jitter;
    double pdr = 0.0;                  // percentage
    double qos = 0.0;                  // composite score
    std::map<int, NodeMetrics> perNodeMetrics;
    
    // Default constructor
    MetricsResult() = default;
    
    // Parameterized constructor
    MetricsResult(double tp, double se, const LatencyStats& lat, const JitterStats& jit, 
                  double p, double q, const std::map<int, NodeMetrics>& nodeMetrics)
        : throughput(tp), spectralEfficiency(se), latency(lat), jitter(jit), 
          pdr(p), qos(q), perNodeMetrics(nodeMetrics) {}
};

// Execution Result structure
struct ExecutionResult {
    ExecutionStatus status = ExecutionStatus::PENDING;
    std::string traceFilePath;
    std::string animationFilePath;  // NetAnim XML file path
    std::string errorMessage;
    double executionTime = 0.0;  // seconds
    std::string configHash;
    bool hasAnimation = false;  // true if NetAnim output was generated
    
    // Default constructor
    ExecutionResult() = default;
    
    // Parameterized constructor
    ExecutionResult(ExecutionStatus st, const std::string& tracePath, const std::string& errMsg,
                    double execTime, const std::string& hash)
        : status(st), traceFilePath(tracePath), errorMessage(errMsg), 
          executionTime(execTime), configHash(hash), hasAnimation(false) {}
    
    // Extended constructor with animation parameters
    ExecutionResult(ExecutionStatus st, const std::string& tracePath, const std::string& animPath,
                    const std::string& errMsg, double execTime, const std::string& hash, bool hasAnim)
        : status(st), traceFilePath(tracePath), animationFilePath(animPath), errorMessage(errMsg), 
          executionTime(execTime), configHash(hash), hasAnimation(hasAnim) {}
};

// Utility functions for enum conversions
std::string toString(MACProtocol protocol);
std::string toString(ModulationScheme modulation);
std::string toString(AntennaType antenna);
std::string toString(ExecutionStatus status);

MACProtocol macProtocolFromString(const std::string& str);
ModulationScheme modulationSchemeFromString(const std::string& str);
AntennaType antennaTypeFromString(const std::string& str);
ExecutionStatus executionStatusFromString(const std::string& str);

} // namespace thz

#endif // THZ_TYPES_H
