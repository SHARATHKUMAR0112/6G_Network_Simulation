#ifndef THZ_TYPES_H
#define THZ_TYPES_H

#include <string>

namespace thz {

/**
 * @brief MAC Protocol types for THz communication
 * 
 * Defines the Medium Access Control protocols supported by the simulation:
 * - CSMA: 0-way handshake
 * - ADAPT_1: 1-way handshake
 * - CSMA_CA: 2-way handshake
 * - ADAPT_3: 3-way handshake
 */
enum class MACProtocol {
    CSMA,
    ADAPT_1,
    CSMA_CA,
    ADAPT_3
};

/**
 * @brief Modulation schemes for signal transmission
 * 
 * Defines the signal modulation types supported:
 * - BPSK: Binary Phase Shift Keying
 * - QPSK: Quadrature Phase Shift Keying
 * - PSK_8: 8-Phase Shift Keying
 * - QAM_16: 16-Quadrature Amplitude Modulation
 * - QAM_64: 64-Quadrature Amplitude Modulation
 */
enum class ModulationScheme {
    BPSK,
    QPSK,
    PSK_8,
    QAM_16,
    QAM_64
};

/**
 * @brief Antenna types for THz communication
 * 
 * Defines the antenna configurations:
 * - DIRECTIONAL: Focused beam antenna
 * - OMNIDIRECTIONAL: All-direction antenna
 */
enum class AntennaType {
    DIRECTIONAL,
    OMNIDIRECTIONAL
};

/**
 * @brief Execution status for simulation runs
 * 
 * Tracks the state of simulation execution:
 * - PENDING: Simulation queued but not started
 * - RUNNING: Simulation currently executing
 * - COMPLETED: Simulation finished successfully
 * - FAILED: Simulation encountered an error
 * - CACHED: Results available from cache
 */
enum class ExecutionStatus {
    PENDING,
    RUNNING,
    COMPLETED,
    FAILED,
    CACHED
};

/**
 * @brief Convert MACProtocol enum to string representation
 * @param protocol The MAC protocol enum value
 * @return String representation of the protocol
 */
std::string toString(MACProtocol protocol);

/**
 * @brief Convert string to MACProtocol enum
 * @param str String representation of the protocol
 * @return MACProtocol enum value
 * @throws std::invalid_argument if string is not a valid protocol
 */
MACProtocol macProtocolFromString(const std::string& str);

/**
 * @brief Convert ModulationScheme enum to string representation
 * @param scheme The modulation scheme enum value
 * @return String representation of the scheme
 */
std::string toString(ModulationScheme scheme);

/**
 * @brief Convert string to ModulationScheme enum
 * @param str String representation of the scheme
 * @return ModulationScheme enum value
 * @throws std::invalid_argument if string is not a valid scheme
 */
ModulationScheme modulationSchemeFromString(const std::string& str);

/**
 * @brief Convert AntennaType enum to string representation
 * @param type The antenna type enum value
 * @return String representation of the type
 */
std::string toString(AntennaType type);

/**
 * @brief Convert string to AntennaType enum
 * @param str String representation of the type
 * @return AntennaType enum value
 * @throws std::invalid_argument if string is not a valid type
 */
AntennaType antennaTypeFromString(const std::string& str);

/**
 * @brief Convert ExecutionStatus enum to string representation
 * @param status The execution status enum value
 * @return String representation of the status
 */
std::string toString(ExecutionStatus status);

/**
 * @brief Convert string to ExecutionStatus enum
 * @param str String representation of the status
 * @return ExecutionStatus enum value
 * @throws std::invalid_argument if string is not a valid status
 */
ExecutionStatus executionStatusFromString(const std::string& str);

} // namespace thz

#endif // THZ_TYPES_H
