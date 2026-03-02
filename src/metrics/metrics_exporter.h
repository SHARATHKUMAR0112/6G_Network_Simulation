#ifndef THZ_METRICS_EXPORTER_H
#define THZ_METRICS_EXPORTER_H

#include "thz/types.h"
#include <string>

namespace thz {

/**
 * @brief MetricsExporter class for exporting metrics to various formats
 * 
 * This class provides functionality to export MetricsResult data to JSON and CSV formats
 * with metadata including configuration hash, timestamp, and software version.
 */
class MetricsExporter {
public:
    /**
     * @brief Export metrics to JSON format
     * 
     * @param metricsResult The metrics data to export
     * @param filepath Path to the output JSON file
     * @param configHash Configuration hash for metadata
     * @param timestamp Timestamp string for metadata
     * @param version Software version string for metadata
     * @throws IOError if file cannot be written
     */
    static void exportToJSON(const MetricsResult& metricsResult,
                            const std::string& filepath,
                            const std::string& configHash = "",
                            const std::string& timestamp = "",
                            const std::string& version = "1.0.0");
    
    /**
     * @brief Export metrics to CSV format
     * 
     * @param metricsResult The metrics data to export
     * @param filepath Path to the output CSV file
     * @param configHash Configuration hash for metadata
     * @param timestamp Timestamp string for metadata
     * @param version Software version string for metadata
     * @throws IOError if file cannot be written
     */
    static void exportToCSV(const MetricsResult& metricsResult,
                           const std::string& filepath,
                           const std::string& configHash = "",
                           const std::string& timestamp = "",
                           const std::string& version = "1.0.0");

private:
    /**
     * @brief Get current timestamp as ISO 8601 string
     * @return Timestamp string in format YYYY-MM-DDTHH:MM:SS
     */
    static std::string getCurrentTimestamp();
    
    /**
     * @brief Validate that exported JSON is parseable
     * @param filepath Path to the JSON file to validate
     * @return true if valid, false otherwise
     */
    static bool validateJSON(const std::string& filepath);
};

} // namespace thz

#endif // THZ_METRICS_EXPORTER_H
