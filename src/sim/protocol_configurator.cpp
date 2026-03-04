#include "thz/sim.h"
#include "thz/exceptions.h"
#include "ns3/thz-phy-macro-helper.h"
#include "ns3/thz-mac-macro-ap-helper.h"
#include "ns3/thz-mac-macro-client-helper.h"
#include "ns3/thz-mac-macro-helper.h"
#include "ns3/thz-directional-antenna-helper.h"
#include "ns3/thz-helper.h"
#include <cmath>

namespace thz {
namespace sim {

// Physical constants
const double BOLTZMANN_CONSTANT = 1.380649e-23;  // [J/K]
const double DEFAULT_TEMPERATURE = 300.0;         // [K]
const double DEFAULT_NOISE_FIGURE = 7.0;          // [dB]

// Modulation scheme parameters (for 69.12 GHz bandwidth at 287.28 GHz central frequency)
struct ModulationParams {
    double dataRate;    // bps
    double bitEnergy;   // dB (Eb/N0)
};

// Data rates and bit energies for each modulation scheme
const ModulationParams MODULATION_TABLE[] = {
    {52.4e9, 10.6},    // BPSK
    {105.28e9, 10.6},  // QPSK
    {157.44e9, 14.0},  // PSK_8
    {210.24e9, 14.4},  // QAM_16
    {315.52e9, 18.8}   // QAM_64
};

ProtocolConfigurator::ProtocolConfigurator(const config::SimulationConfig& config)
    : config_(config) {
}

double ProtocolConfigurator::getBandwidth() const {
    int configuration = config_.getConfiguration();
    
    if (configuration == 1) {
        return 90e9;  // Hz - True THz window
    } else {
        return 69.12e9;  // Hz - Configs 20-29
    }
}

double ProtocolConfigurator::calculateNoiseFloor() const {
    double bandwidth = getBandwidth();
    
    // Calculate noise floor: 10 * log10(k * T * B) + 30 [dBm]
    double noiseFloor = 10.0 * std::log10(BOLTZMANN_CONSTANT * DEFAULT_TEMPERATURE * bandwidth) + 30.0;
    
    // Add noise figure to get total noise
    double noiseTotal = noiseFloor + DEFAULT_NOISE_FIGURE;
    
    return noiseTotal;
}

double ProtocolConfigurator::getBitEnergy(ModulationScheme modulation) const {
    int index = static_cast<int>(modulation);
    if (index < 0 || index >= 5) {
        throw util::ConfigurationError("modulation", "Invalid modulation scheme index");
    }
    return MODULATION_TABLE[index].bitEnergy;
}

double ProtocolConfigurator::getDataRateForModulation(ModulationScheme modulation) const {
    int index = static_cast<int>(modulation);
    if (index < 0 || index >= 5) {
        throw util::ConfigurationError("modulation", "Invalid modulation scheme index");
    }
    return MODULATION_TABLE[index].dataRate;
}

double ProtocolConfigurator::getDataRate() const {
    return getDataRateForModulation(config_.getModulation());
}

double ProtocolConfigurator::calculateCarrierSenseThreshold(ModulationScheme modulation) const {
    double bandwidth = getBandwidth();
    double dataRate = getDataRateForModulation(modulation);
    double bitEnergy = getBitEnergy(modulation);
    double noiseTotal = calculateNoiseFloor();
    
    // SINR_th = Eb/N0 + 10*log10(R/B)
    double sinrTh = bitEnergy + 10.0 * std::log10(dataRate / bandwidth);
    
    // Carrier sense threshold = noise floor + SINR threshold
    double carrierSenseTh = noiseTotal + sinrTh;
    
    return carrierSenseTh;
}

int ProtocolConfigurator::getSectors() const {
    int configuration = config_.getConfiguration();
    
    // Sectors based on configuration from Thz_Demo.cc
    switch (configuration) {
        case 20:
            return 30;
        case 21:
            return 45;
        case 22:
            return 30;
        case 23:
            return 45;
        case 24:
            return 60;
        case 25:
            return 30;
        case 26:
            return 45;
        case 27:
            return 60;
        case 28:
            return 15;
        case 29:
            return 30;
        default:
            return 30;  // default
    }
}

double ProtocolConfigurator::getRadius() const {
    int configuration = config_.getConfiguration();
    
    // Radius values based on configuration from Thz_Demo.cc
    switch (configuration) {
        case 1:
            return 2.7;   // meters
        case 20:
            return 18.0;  // meters
        case 21:
            return 16.7;  // meters
        case 22:
            return 34.0;  // meters
        case 23:
            return 35.0;  // meters
        case 24:
            return 30.0;  // meters
        case 25:
            return 48.0;  // meters
        case 26:
            return 40.0;  // meters
        case 27:
            return 64.0;  // meters
        case 28:
            return 8.4;   // meters
        case 29:
            return 7.5;   // meters
        default:
            return 20.0;  // default
    }
}

double ProtocolConfigurator::calculateTurningSpeed() const {
    int configuration = config_.getConfiguration();
    
    // Turning speed for CSMA protocols based on configuration
    // Config 20: Tsector is approx 3704 ns, enough for 1 DATA packet of 65000 B
    // Config 29: Tsector is approx 1754 ns
    if (configuration == 20) {
        return 9000.0;  // degrees/second
    } else if (configuration == 29) {
        return 19000.0;  // degrees/second
    } else {
        // For other configurations, use default
        return 9000.0;  // degrees/second
    }
}

void ProtocolConfigurator::configureADAPT(ns3::NetDeviceContainer& serverDevices,
                                          ns3::NetDeviceContainer& clientDevices) {
    // ADAPT protocols use 1-way (ADAPT-1) or 3-way (ADAPT-3) handshake
    MACProtocol protocol = config_.getProtocol();
    int handshakeWays = (protocol == MACProtocol::ADAPT_1) ? 1 : 3;
    
    // Get configuration parameters
    int packetSize = config_.getPacketSize();
    int boSlots = 5;  // Backoff slots
    int rtsRetryLimit = 5;  // RTS retry limit
    
    // Calculate propagation delay based on radius
    double radius = getRadius();
    double propDelayPs = radius * 3336.0;  // Propagation delay: 3336 ps/m (1/c s/m)
    ns3::Time propDelay = ns3::PicoSeconds(propDelayPs);
    
    // Calculate carrier sense thresholds for all modulation schemes (for adaptive MCS)
    double csth_BPSK = calculateCarrierSenseThreshold(ModulationScheme::BPSK);
    double csth_QPSK = calculateCarrierSenseThreshold(ModulationScheme::QPSK);
    double csth_8PSK = calculateCarrierSenseThreshold(ModulationScheme::PSK_8);
    double csth_16QAM = calculateCarrierSenseThreshold(ModulationScheme::QAM_16);
    double csth_64QAM = calculateCarrierSenseThreshold(ModulationScheme::QAM_64);
    
    // Get data rate for current modulation
    double dataRate = getDataRate();
    
    // White list and adaptive MCS flags
    bool useWhiteList = true;   // Use white list for node filtering
    bool useAdaptMCS = true;    // Use adaptive modulation and coding scheme
    
    // Output file for trace data
    std::string outputFile = "trace_" + std::to_string(handshakeWays) + "way_" + 
                            std::to_string(config_.getNodeCount()) + "n.txt";
    
    // Configure MAC for Access Point (server nodes)
    // Note: In ns-3, MAC configuration is typically done through helpers before device creation
    // This implementation documents the configuration that should be applied
    // The actual device creation would be done by NetworkBuilder using these parameters
    
    // For ADAPT protocols, we configure:
    // - Server nodes use THzMacMacroAp (Access Point MAC)
    // - Client nodes use THzMacMacroClient (Client MAC)
    // - Both use directional antennas without turning (fixed pointing)
    
    // Log configuration for verification
    // std::cout << "ADAPT Protocol Configuration:" << std::endl;
    // std::cout << "  Handshake Ways: " << handshakeWays << std::endl;
    // std::cout << "  Packet Size: " << packetSize << " bytes" << std::endl;
    // std::cout << "  BO Slots: " << boSlots << std::endl;
    // std::cout << "  RTS Retry Limit: " << rtsRetryLimit << std::endl;
    // std::cout << "  Propagation Delay: " << propDelayPs << " ps" << std::endl;
    // std::cout << "  Use White List: " << useWhiteList << std::endl;
    // std::cout << "  Use Adaptive MCS: " << useAdaptMCS << std::endl;
    // std::cout << "  CS Thresholds (dBm):" << std::endl;
    // std::cout << "    BPSK: " << csth_BPSK << std::endl;
    // std::cout << "    QPSK: " << csth_QPSK << std::endl;
    // std::cout << "    8-PSK: " << csth_8PSK << std::endl;
    // std::cout << "    16-QAM: " << csth_16QAM << std::endl;
    // std::cout << "    64-QAM: " << csth_64QAM << std::endl;
}

void ProtocolConfigurator::configureCSMA(ns3::NetDeviceContainer& serverDevices,
                                         ns3::NetDeviceContainer& clientDevices) {
    // CSMA protocols use 0-way (CSMA) or 2-way (CSMA/CA) handshake
    MACProtocol protocol = config_.getProtocol();
    int handshakeWays = (protocol == MACProtocol::CSMA) ? 0 : 2;
    
    // Get configuration parameters
    int packetSize = config_.getPacketSize();
    int interArrivalTime = config_.getInterArrivalTime();
    int nodeNum = config_.getNodeCount();
    
    // Calculate antenna parameters
    int sectors = getSectors();
    double beamwidth = 360.0 / sectors;  // degrees
    double maxGain = 20.0 * std::log10(sectors) - 4.971498726941338;  // dBi
    
    // Calculate turning speed for directional antenna
    double turningSpeed = calculateTurningSpeed();
    
    // Get data rates
    double dataRate = getDataRate();
    double basicRate = dataRate;  // Basic rate same as data rate
    
    // Get network radius
    double radius = getRadius();
    
    // Output file for trace data
    std::string outputFile = "trace_" + std::to_string(handshakeWays) + "way_" + 
                            std::to_string(nodeNum) + "n.txt";
    
    // Configure MAC for CSMA protocols
    // Note: In ns-3, MAC configuration is typically done through helpers before device creation
    // This implementation documents the configuration that should be applied
    
    // For CSMA protocols, we configure:
    // - Both server and client nodes use THzMacMacro (same MAC for all)
    // - All nodes use directional antennas with turning (rotating to scan sectors)
    // - Turning speed determines how fast the antenna rotates through sectors
    
    // Log configuration for verification
    // std::cout << "CSMA Protocol Configuration:" << std::endl;
    // std::cout << "  Handshake Ways: " << handshakeWays << std::endl;
    // std::cout << "  Packet Size: " << packetSize << " bytes" << std::endl;
    // std::cout << "  Inter-Arrival Time: " << interArrivalTime << " us" << std::endl;
    // std::cout << "  Node Count: " << nodeNum << std::endl;
    // std::cout << "  Sectors: " << sectors << std::endl;
    // std::cout << "  Beamwidth: " << beamwidth << " degrees" << std::endl;
    // std::cout << "  Max Gain: " << maxGain << " dBi" << std::endl;
    // std::cout << "  Turning Speed: " << turningSpeed << " deg/s" << std::endl;
    // std::cout << "  Data Rate: " << dataRate << " bps" << std::endl;
    // std::cout << "  Basic Rate: " << basicRate << " bps" << std::endl;
    // std::cout << "  Radius: " << radius << " m" << std::endl;
}

} // namespace sim
} // namespace thz
