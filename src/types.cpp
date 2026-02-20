#include "thz/types.h"
#include <stdexcept>

namespace thz {

// Utility functions for enum to string conversions
std::string toString(MACProtocol protocol) {
    switch (protocol) {
        case MACProtocol::CSMA: return "CSMA";
        case MACProtocol::ADAPT_1: return "ADAPT_1";
        case MACProtocol::CSMA_CA: return "CSMA_CA";
        case MACProtocol::ADAPT_3: return "ADAPT_3";
        default: throw std::invalid_argument("Unknown MACProtocol");
    }
}

std::string toString(ModulationScheme modulation) {
    switch (modulation) {
        case ModulationScheme::BPSK: return "BPSK";
        case ModulationScheme::QPSK: return "QPSK";
        case ModulationScheme::PSK_8: return "PSK_8";
        case ModulationScheme::QAM_16: return "QAM_16";
        case ModulationScheme::QAM_64: return "QAM_64";
        default: throw std::invalid_argument("Unknown ModulationScheme");
    }
}

std::string toString(AntennaType antenna) {
    switch (antenna) {
        case AntennaType::DIRECTIONAL: return "DIRECTIONAL";
        case AntennaType::OMNIDIRECTIONAL: return "OMNIDIRECTIONAL";
        default: throw std::invalid_argument("Unknown AntennaType");
    }
}

std::string toString(ExecutionStatus status) {
    switch (status) {
        case ExecutionStatus::PENDING: return "PENDING";
        case ExecutionStatus::RUNNING: return "RUNNING";
        case ExecutionStatus::COMPLETED: return "COMPLETED";
        case ExecutionStatus::FAILED: return "FAILED";
        case ExecutionStatus::CACHED: return "CACHED";
        default: throw std::invalid_argument("Unknown ExecutionStatus");
    }
}

// Utility functions for string to enum conversions
MACProtocol macProtocolFromString(const std::string& str) {
    if (str == "CSMA") return MACProtocol::CSMA;
    if (str == "ADAPT_1") return MACProtocol::ADAPT_1;
    if (str == "CSMA_CA") return MACProtocol::CSMA_CA;
    if (str == "ADAPT_3") return MACProtocol::ADAPT_3;
    throw std::invalid_argument("Invalid MACProtocol string: " + str);
}

ModulationScheme modulationSchemeFromString(const std::string& str) {
    if (str == "BPSK") return ModulationScheme::BPSK;
    if (str == "QPSK") return ModulationScheme::QPSK;
    if (str == "PSK_8") return ModulationScheme::PSK_8;
    if (str == "QAM_16") return ModulationScheme::QAM_16;
    if (str == "QAM_64") return ModulationScheme::QAM_64;
    throw std::invalid_argument("Invalid ModulationScheme string: " + str);
}

AntennaType antennaTypeFromString(const std::string& str) {
    if (str == "DIRECTIONAL") return AntennaType::DIRECTIONAL;
    if (str == "OMNIDIRECTIONAL") return AntennaType::OMNIDIRECTIONAL;
    throw std::invalid_argument("Invalid AntennaType string: " + str);
}

ExecutionStatus executionStatusFromString(const std::string& str) {
    if (str == "PENDING") return ExecutionStatus::PENDING;
    if (str == "RUNNING") return ExecutionStatus::RUNNING;
    if (str == "COMPLETED") return ExecutionStatus::COMPLETED;
    if (str == "FAILED") return ExecutionStatus::FAILED;
    if (str == "CACHED") return ExecutionStatus::CACHED;
    throw std::invalid_argument("Invalid ExecutionStatus string: " + str);
}

} // namespace thz
