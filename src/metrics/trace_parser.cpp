#include "trace_parser.h"
#include "thz/exceptions.h"
#include "thz/logger.h"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace thz {
namespace metrics {

std::vector<TraceEntry> TraceParser::parseTraceFile(const std::string& filepath) {
    // Get logger instance
    auto& logger = util::Logger::getInstance();
    
    // Try to open the file
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw util::IOError(filepath, "Cannot open file for reading");
    }
    
    std::vector<TraceEntry> entries;
    std::string line;
    int lineNumber = 0;
    
    // Read all lines
    while (std::getline(file, line)) {
        lineNumber++;
        
        // Skip empty lines
        if (line.empty() || std::all_of(line.begin(), line.end(), ::isspace)) {
            continue;
        }
        
        TraceEntry entry;
        if (parseLine(line, lineNumber, entry)) {
            entries.push_back(entry);
        } else {
            // Log warning for malformed line and skip
            std::ostringstream oss;
            oss << "Malformed line " << lineNumber << " in trace file: " << filepath;
            logger.warning("TraceParser", oss.str());
        }
    }
    
    file.close();
    
    // Check if file was empty (no valid entries)
    if (entries.empty()) {
        throw util::ParseError(filepath, 0, "Trace file is empty or contains no valid entries");
    }
    
    logger.info("TraceParser", "Successfully parsed " + std::to_string(entries.size()) + 
                " entries from " + filepath);
    
    return entries;
}

bool TraceParser::parseLine(const std::string& line, int lineNumber, TraceEntry& entry) {
    std::istringstream iss(line);
    
    // Parse the 5 fields: client_id packet_size packet_delay success discard
    int clientId, packetSize, success, discard;
    double packetDelay;
    
    if (!(iss >> clientId >> packetSize >> packetDelay >> success >> discard)) {
        return false;
    }
    
    // Check if there are extra fields (should be exactly 5 fields)
    std::string extra;
    if (iss >> extra) {
        return false;
    }
    
    // Validate field types and ranges
    if (packetSize < 0 || packetDelay < 0.0) {
        return false;
    }
    
    // Convert success and discard to boolean (expecting 0 or 1)
    if ((success != 0 && success != 1) || (discard != 0 && discard != 1)) {
        return false;
    }
    
    // Populate the entry
    entry.clientId = clientId;
    entry.packetSize = packetSize;
    entry.packetDelay = packetDelay;
    entry.success = (success == 1);
    entry.discard = (discard == 1);
    
    return true;
}

} // namespace metrics
} // namespace thz
