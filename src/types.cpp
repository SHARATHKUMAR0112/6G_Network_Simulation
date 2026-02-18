#include "thz/types.h"
#include <stdexcept>
#include <algorithm>
#include <cctype>

namespace thz {

// Helper function to convert string to uppercase
static std::string toUpper(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return str;
}

// MACProtocol conversions
std::string toString(MACProtocol protocol) {
    switch (protocol) {
        case MACProtocol::CSMA:
            return "CSMA";
        case MACProtocol::ADAPT_1:
            return "ADAPT_1";
        case MACProtocol::CSMA_CA:
            return "CSMA_CA";
        case MACProtocol::ADAPT_3:
            return "ADAPT_3";
        default:
            throw std::invalid_argument("Unknown MACProtocol value");
    }
}

MACProtocol macProtocolFromString(const std::string& str) {
    std::string upper = toUpper(str);
    
    if (upper == "CSMA") {
        return MACProtocol::CSMA;
    } else if (upper == "ADAPT_1" || upper == "ADAPT-1" || upper == "ADAPT1") {
        return MACProtocol::ADAPT_1;
    } else if (upper == "CSMA_CA" || upper == "CSMA/CA" || upper == "CSMACA") {
        return MACProtocol::CSMA_CA;
    } else if (upper == "ADAPT_3" || upper == "ADAPT-3" || upper == "ADAPT3") {
        return MACProtocol::ADAPT_3;
    } else {
        throw std::invalid_argument("Invalid MACProtocol string: " + str + 
                                    ". Valid values: CSMA, ADAPT_1, CSMA_CA, ADAPT_3");
    }
}

// ModulationScheme conversions
std::string toString(ModulationScheme scheme) {
    switch (scheme) {
        case ModulationScheme::BPSK:
            return "BPSK";
        case ModulationScheme::QPSK:
            return "QPSK";
        case ModulationScheme::PSK_8:
            return "PSK_8";
        case ModulationScheme::QAM_16:
            return "QAM_16";
        case ModulationScheme::QAM_64:
            return "QAM_64";
        default:
            throw std::invalid_argument("Unknown ModulationScheme value");
    }
}

ModulationScheme modulationSchemeFromString(const std::string& str) {
    std::string upper = toUpper(str);
    
    if (upper == "BPSK") {
        return ModulationScheme::BPSK;
    } else if (upper == "QPSK") {
        return ModulationScheme::QPSK;
    } else if (upper == "PSK_8" || upper == "PSK-8" || upper == "8PSK" || upper == "8-PSK") {
        return ModulationScheme::PSK_8;
    } else if (upper == "QAM_16" || upper == "QAM-16" || upper == "16QAM" || upper == "16-QAM") {
        return ModulationScheme::QAM_16;
    } else if (upper == "QAM_64" || upper == "QAM-64" || upper == "64QAM" || upper == "64-QAM") {
        return ModulationScheme::QAM_64;
    } else {
        throw std::invalid_argument("Invalid ModulationScheme string: " + str + 
                                    ". Valid values: BPSK, QPSK, PSK_8, QAM_16, QAM_64");
    }
}

// AntennaType conversions
std::string toString(AntennaType type) {
    switch (type) {
        case AntennaType::DIRECTIONAL:
            return "DIRECTIONAL";
        case AntennaType::OMNIDIRECTIONAL:
            return "OMNIDIRECTIONAL";
        default:
            throw std::invalid_argument("Unknown AntennaType value");
    }
}

AntennaType antennaTypeFromString(const std::string& str) {
    std::string upper = toUpper(str);
    
    if (upper == "DIRECTIONAL") {
        return AntennaType::DIRECTIONAL;
    } else if (upper == "OMNIDIRECTIONAL") {
        return AntennaType::OMNIDIRECTIONAL;
    } else {
        throw std::invalid_argument("Invalid AntennaType string: " + str + 
                                    ". Valid values: DIRECTIONAL, OMNIDIRECTIONAL");
    }
}

// ExecutionStatus conversions
std::string toString(ExecutionStatus status) {
    switch (status) {
        case ExecutionStatus::PENDING:
            return "PENDING";
        case ExecutionStatus::RUNNING:
            return "RUNNING";
        case ExecutionStatus::COMPLETED:
            return "COMPLETED";
        case ExecutionStatus::FAILED:
            return "FAILED";
        case ExecutionStatus::CACHED:
            return "CACHED";
        default:
            throw std::invalid_argument("Unknown ExecutionStatus value");
    }
}

ExecutionStatus executionStatusFromString(const std::string& str) {
    std::string upper = toUpper(str);
    
    if (upper == "PENDING") {
        return ExecutionStatus::PENDING;
    } else if (upper == "RUNNING") {
        return ExecutionStatus::RUNNING;
    } else if (upper == "COMPLETED") {
        return ExecutionStatus::COMPLETED;
    } else if (upper == "FAILED") {
        return ExecutionStatus::FAILED;
    } else if (upper == "CACHED") {
        return ExecutionStatus::CACHED;
    } else {
        throw std::invalid_argument("Invalid ExecutionStatus string: " + str + 
                                    ". Valid values: PENDING, RUNNING, COMPLETED, FAILED, CACHED");
    }
}

} // namespace thz
