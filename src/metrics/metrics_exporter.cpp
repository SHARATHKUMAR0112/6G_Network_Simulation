#include "metrics_exporter.h"
#include "thz/exceptions.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>

namespace thz {

std::string MetricsExporter::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    std::tm tm_now;
    
    #ifdef _WIN32
    localtime_s(&tm_now, &time_t_now);
    #else
    localtime_r(&time_t_now, &tm_now);
    #endif
    
    std::ostringstream oss;
    oss << std::put_time(&tm_now, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}

void MetricsExporter::exportToJSON(const MetricsResult& metricsResult,
                                   const std::string& filepath,
                                   const std::string& configHash,
                                   const std::string& timestamp,
                                   const std::string& version) {
    std::ofstream outFile(filepath);
    if (!outFile.is_open()) {
        throw util::IOError(filepath, "Cannot open file for writing");
    }
    
    // Use provided timestamp or generate current one
    std::string ts = timestamp.empty() ? getCurrentTimestamp() : timestamp;
    
    // Write JSON manually to avoid external dependencies
    outFile << "{\n";
    
    // Metadata section
    outFile << "  \"metadata\": {\n";
    outFile << "    \"configHash\": \"" << configHash << "\",\n";
    outFile << "    \"timestamp\": \"" << ts << "\",\n";
    outFile << "    \"version\": \"" << version << "\"\n";
    outFile << "  },\n";
    
    // Aggregate metrics section
    outFile << "  \"aggregateMetrics\": {\n";
    outFile << "    \"throughput\": " << std::fixed << std::setprecision(6) 
            << metricsResult.throughput << ",\n";
    outFile << "    \"spectralEfficiency\": " << std::fixed << std::setprecision(6) 
            << metricsResult.spectralEfficiency << ",\n";
    outFile << "    \"pdr\": " << std::fixed << std::setprecision(2) 
            << metricsResult.pdr << ",\n";
    outFile << "    \"qos\": " << std::fixed << std::setprecision(6) 
            << metricsResult.qos << ",\n";
    
    // Latency stats
    outFile << "    \"latency\": {\n";
    outFile << "      \"mean\": " << std::fixed << std::setprecision(6) 
            << metricsResult.latency.mean << ",\n";
    outFile << "      \"stdDev\": " << std::fixed << std::setprecision(6) 
            << metricsResult.latency.stdDev << ",\n";
    outFile << "      \"min\": " << std::fixed << std::setprecision(6) 
            << metricsResult.latency.min << ",\n";
    outFile << "      \"max\": " << std::fixed << std::setprecision(6) 
            << metricsResult.latency.max << ",\n";
    outFile << "      \"p50\": " << std::fixed << std::setprecision(6) 
            << metricsResult.latency.p50 << ",\n";
    outFile << "      \"p95\": " << std::fixed << std::setprecision(6) 
            << metricsResult.latency.p95 << ",\n";
    outFile << "      \"p99\": " << std::fixed << std::setprecision(6) 
            << metricsResult.latency.p99 << "\n";
    outFile << "    },\n";
    
    // Jitter stats
    outFile << "    \"jitter\": {\n";
    outFile << "      \"mean\": " << std::fixed << std::setprecision(6) 
            << metricsResult.jitter.mean << ",\n";
    outFile << "      \"stdDev\": " << std::fixed << std::setprecision(6) 
            << metricsResult.jitter.stdDev << "\n";
    outFile << "    }\n";
    outFile << "  }";
    
    // Per-node metrics section
    if (!metricsResult.perNodeMetrics.empty()) {
        outFile << ",\n  \"perNodeMetrics\": [\n";
        
        bool first = true;
        for (const auto& [nodeId, nodeMetrics] : metricsResult.perNodeMetrics) {
            if (!first) {
                outFile << ",\n";
            }
            first = false;
            
            outFile << "    {\n";
            outFile << "      \"nodeId\": " << nodeId << ",\n";
            outFile << "      \"throughput\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.throughput << ",\n";
            outFile << "      \"pdr\": " << std::fixed << std::setprecision(2) 
                    << nodeMetrics.pdr << ",\n";
            
            // Node latency stats
            outFile << "      \"latency\": {\n";
            outFile << "        \"mean\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.latency.mean << ",\n";
            outFile << "        \"stdDev\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.latency.stdDev << ",\n";
            outFile << "        \"min\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.latency.min << ",\n";
            outFile << "        \"max\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.latency.max << ",\n";
            outFile << "        \"p50\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.latency.p50 << ",\n";
            outFile << "        \"p95\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.latency.p95 << ",\n";
            outFile << "        \"p99\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.latency.p99 << "\n";
            outFile << "      },\n";
            
            // Node jitter stats
            outFile << "      \"jitter\": {\n";
            outFile << "        \"mean\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.jitter.mean << ",\n";
            outFile << "        \"stdDev\": " << std::fixed << std::setprecision(6) 
                    << nodeMetrics.jitter.stdDev << "\n";
            outFile << "      }\n";
            outFile << "    }";
        }
        
        outFile << "\n  ]";
    }
    
    outFile << "\n}\n";
    
    outFile.close();
    
    // Validate the exported JSON
    if (!validateJSON(filepath)) {
        throw util::IOError(filepath, "Exported JSON file is not valid");
    }
}

void MetricsExporter::exportToCSV(const MetricsResult& metricsResult,
                                 const std::string& filepath,
                                 const std::string& configHash,
                                 const std::string& timestamp,
                                 const std::string& version) {
    std::ofstream outFile(filepath);
    if (!outFile.is_open()) {
        throw util::IOError(filepath, "Cannot open file for writing");
    }
    
    // Use provided timestamp or generate current one
    std::string ts = timestamp.empty() ? getCurrentTimestamp() : timestamp;
    
    // Write metadata as comments
    outFile << "# Metadata\n";
    outFile << "# Config Hash: " << configHash << "\n";
    outFile << "# Timestamp: " << ts << "\n";
    outFile << "# Version: " << version << "\n";
    outFile << "#\n";
    
    // Write aggregate metrics section
    outFile << "# Aggregate Metrics\n";
    outFile << "Metric,Value,Unit\n";
    outFile << "Throughput," << std::fixed << std::setprecision(6) 
            << metricsResult.throughput << ",Mbps\n";
    outFile << "Spectral Efficiency," << std::fixed << std::setprecision(6) 
            << metricsResult.spectralEfficiency << ",bits/s/Hz\n";
    outFile << "PDR," << std::fixed << std::setprecision(2) 
            << metricsResult.pdr << ",%\n";
    outFile << "QoS," << std::fixed << std::setprecision(6) 
            << metricsResult.qos << ",score\n";
    outFile << "Latency Mean," << std::fixed << std::setprecision(6) 
            << metricsResult.latency.mean << ",ms\n";
    outFile << "Latency StdDev," << std::fixed << std::setprecision(6) 
            << metricsResult.latency.stdDev << ",ms\n";
    outFile << "Latency Min," << std::fixed << std::setprecision(6) 
            << metricsResult.latency.min << ",ms\n";
    outFile << "Latency Max," << std::fixed << std::setprecision(6) 
            << metricsResult.latency.max << ",ms\n";
    outFile << "Latency P50," << std::fixed << std::setprecision(6) 
            << metricsResult.latency.p50 << ",ms\n";
    outFile << "Latency P95," << std::fixed << std::setprecision(6) 
            << metricsResult.latency.p95 << ",ms\n";
    outFile << "Latency P99," << std::fixed << std::setprecision(6) 
            << metricsResult.latency.p99 << ",ms\n";
    outFile << "Jitter Mean," << std::fixed << std::setprecision(6) 
            << metricsResult.jitter.mean << ",ms\n";
    outFile << "Jitter StdDev," << std::fixed << std::setprecision(6) 
            << metricsResult.jitter.stdDev << ",ms\n";
    
    // Write per-node metrics section if available
    if (!metricsResult.perNodeMetrics.empty()) {
        outFile << "#\n";
        outFile << "# Per-Node Metrics\n";
        outFile << "NodeID,Throughput(Mbps),PDR(%),Latency_Mean(ms),Latency_StdDev(ms),"
                << "Latency_Min(ms),Latency_Max(ms),Latency_P50(ms),Latency_P95(ms),"
                << "Latency_P99(ms),Jitter_Mean(ms),Jitter_StdDev(ms)\n";
        
        for (const auto& [nodeId, nodeMetrics] : metricsResult.perNodeMetrics) {
            outFile << nodeId << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.throughput << ","
                    << std::fixed << std::setprecision(2) << nodeMetrics.pdr << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.latency.mean << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.latency.stdDev << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.latency.min << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.latency.max << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.latency.p50 << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.latency.p95 << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.latency.p99 << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.jitter.mean << ","
                    << std::fixed << std::setprecision(6) << nodeMetrics.jitter.stdDev << "\n";
        }
    }
    
    outFile.close();
}

bool MetricsExporter::validateJSON(const std::string& filepath) {
    std::ifstream inFile(filepath);
    if (!inFile.is_open()) {
        return false;
    }
    
    // Basic validation: check for balanced braces and brackets
    int braceCount = 0;
    int bracketCount = 0;
    char ch;
    bool inString = false;
    bool escaped = false;
    
    while (inFile.get(ch)) {
        if (escaped) {
            escaped = false;
            continue;
        }
        
        if (ch == '\\') {
            escaped = true;
            continue;
        }
        
        if (ch == '"') {
            inString = !inString;
            continue;
        }
        
        if (!inString) {
            if (ch == '{') braceCount++;
            else if (ch == '}') braceCount--;
            else if (ch == '[') bracketCount++;
            else if (ch == ']') bracketCount--;
            
            // Check for negative counts (closing before opening)
            if (braceCount < 0 || bracketCount < 0) {
                return false;
            }
        }
    }
    
    inFile.close();
    
    // Valid JSON should have balanced braces and brackets
    return (braceCount == 0 && bracketCount == 0 && !inString);
}

} // namespace thz
