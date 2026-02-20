#include "thz/sim.h"
#include "thz/exceptions.h"
#include "ns3/thz-phy-macro-helper.h"
#include "ns3/thz-mac-macro-ap-helper.h"
#include "ns3/thz-mac-macro-client-helper.h"
#include "ns3/thz-mac-macro-helper.h"
#include "ns3/thz-directional-antenna-helper.h"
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

NodeConfigurator::NodeConfigurator(const config::SimulationConfig& config)
    : config_(config) {
}

double NodeConfigurator::getBandwidth() const {
    int configuration = config_.getConfiguration();
    
    if (configuration == 1) {
        return 90e9;  // Hz - True THz window
    } else {
        return 69.12e9;  // Hz - Configs 20-29
    }
}

double NodeConfigurator::calculateNoiseFloor() const {
    double bandwidth = getBandwidth();
    
    // Calculate noise floor: 10 * log10(k * T * B) + 30 [dBm]
    double noiseFloor = 10.0 * std::log10(BOLTZMANN_CONSTANT * DEFAULT_TEMPERATURE * bandwidth) + 30.0;
    
    // Add noise figure to get total noise
    double noiseTotal = noiseFloor + DEFAULT_NOISE_FIGURE;
    
    return noiseTotal;
}

double NodeConfigurator::getDataRate(ModulationScheme modulation) const {
    int index = static_cast<int>(modulation);
    if (index < 0 || index >= 5) {
        throw util::ConfigurationError("modulation", "Invalid modulation scheme index");
    }
    return MODULATION_TABLE[index].dataRate;
}

double NodeConfigurator::getBitEnergy(ModulationScheme modulation) const {
    int index = static_cast<int>(modulation);
    if (index < 0 || index >= 5) {
        throw util::ConfigurationError("modulation", "Invalid modulation scheme index");
    }
    return MODULATION_TABLE[index].bitEnergy;
}

double NodeConfigurator::calculateSINRThreshold(ModulationScheme modulation) const {
    double bandwidth = getBandwidth();
    double dataRate = getDataRate(modulation);
    double bitEnergy = getBitEnergy(modulation);
    
    // SINR_th = Eb/N0 + 10*log10(R/B)
    double sinrTh = bitEnergy + 10.0 * std::log10(dataRate / bandwidth);
    
    return sinrTh;
}

double NodeConfigurator::calculateCarrierSenseThreshold(ModulationScheme modulation) const {
    double noiseTotal = calculateNoiseFloor();
    double sinrTh = calculateSINRThreshold(modulation);
    
    // Carrier sense threshold = noise floor + SINR threshold
    double carrierSenseTh = noiseTotal + sinrTh;
    
    return carrierSenseTh;
}

void NodeConfigurator::configurePhyLayer(ns3::NetDeviceContainer& devices) {
    // Get PHY parameters based on configuration
    ModulationScheme modulation = config_.getModulation();
    double carrierSenseTh = calculateCarrierSenseThreshold(modulation);
    double sinrTh = calculateSINRThreshold(modulation);
    double dataRate = getDataRate(modulation);
    double basicRate = dataRate;  // Basic rate same as data rate
    
    // Transmit power
    double txPower;
    int configuration = config_.getConfiguration();
    if (configuration == 1) {
        txPower = 0.0;  // dBm for config 1
    } else {
        txPower = 20.0;  // dBm for configs 20-29
    }
    
    // Configure PHY layer for all devices
    // Note: In the original code, PHY configuration is done through helpers before device creation
    // Since devices are already created by NetworkBuilder, we need to access and configure them
    // This is typically done through the helper pattern in ns-3
    
    // For now, we'll store these parameters and they should be applied during device creation
    // This will be integrated with NetworkBuilder in the actual implementation
    
    // Log configuration for verification
    // std::cout << "PHY Configuration:" << std::endl;
    // std::cout << "  Carrier Sense Threshold: " << carrierSenseTh << " dBm" << std::endl;
    // std::cout << "  TX Power: " << txPower << " dBm" << std::endl;
    // std::cout << "  SINR Threshold: " << sinrTh << " dB" << std::endl;
    // std::cout << "  Basic Rate: " << basicRate << " bps" << std::endl;
    // std::cout << "  Data Rate: " << dataRate << " bps" << std::endl;
}

void NodeConfigurator::configureMacLayer(ns3::NetDeviceContainer& devices) {
    // Get MAC parameters
    MACProtocol protocol = config_.getProtocol();
    int packetSize = config_.getPacketSize();
    
    // Protocol-specific parameters
    int boSlots = 5;      // Backoff slots
    int rtsRetryLimit = 5; // RTS retry limit
    
    // Calculate propagation delay based on configuration
    int configuration = config_.getConfiguration();
    double radius;
    
    // Get radius based on configuration
    // This should ideally come from the configuration, but for now we'll use defaults
    if (configuration == 20) {
        radius = 18.0;  // meters
    } else if (configuration == 29) {
        radius = 7.5;   // meters
    } else {
        radius = 20.0;  // default
    }
    
    // Propagation delay: 3336 ps/m (1/c s/m)
    double propDelayPs = radius * 3336.0;
    
    // Configure MAC based on protocol type
    // Note: Similar to PHY, MAC configuration in ns-3 is typically done through helpers
    // before device creation. This method documents the configuration that should be applied.
    
    // Log configuration for verification
    // std::cout << "MAC Configuration:" << std::endl;
    // std::cout << "  Protocol: " << static_cast<int>(protocol) << std::endl;
    // std::cout << "  Packet Size: " << packetSize << " bytes" << std::endl;
    // std::cout << "  BO Slots: " << boSlots << std::endl;
    // std::cout << "  RTS Retry Limit: " << rtsRetryLimit << std::endl;
    // std::cout << "  Propagation Delay: " << propDelayPs << " ps" << std::endl;
}

void NodeConfigurator::configureAntennas(ns3::NetDeviceContainer& devices) {
    // Get antenna parameters
    int configuration = config_.getConfiguration();
    
    // Calculate antenna parameters based on configuration
    int sectors;
    double beamwidth;
    double maxGain;
    double turningSpeed = 0.0;
    
    // Determine sectors based on configuration
    if (configuration == 20) {
        sectors = 30;
        turningSpeed = 9000.0;  // deg/s
    } else if (configuration == 29) {
        sectors = 30;
        turningSpeed = 19000.0;  // deg/s
    } else {
        sectors = 30;  // default
        turningSpeed = 9000.0;
    }
    
    // Calculate beamwidth and max gain from sectors
    beamwidth = 360.0 / sectors;  // degrees
    maxGain = 20.0 * std::log10(sectors) - 4.971498726941338;  // dBi
    
    // Configure antennas
    // Note: Antenna configuration is also done through helpers in ns-3
    // This method documents the configuration that should be applied
    
    // Log configuration for verification
    // std::cout << "Antenna Configuration:" << std::endl;
    // std::cout << "  Sectors: " << sectors << std::endl;
    // std::cout << "  Beamwidth: " << beamwidth << " degrees" << std::endl;
    // std::cout << "  Max Gain: " << maxGain << " dBi" << std::endl;
    // std::cout << "  Turning Speed: " << turningSpeed << " deg/s" << std::endl;
}

} // namespace sim
} // namespace thz
