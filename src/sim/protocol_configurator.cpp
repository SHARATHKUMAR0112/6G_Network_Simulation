#include "thz/sim.h"
#include "thz/exceptions.h"
#include "ns3/thz-phy-macro-helper.h"
#include "ns3/thz-mac-macro-ap-helper.h"
#include "ns3/thz-mac-macro-client-helper.h"
#include "ns3/thz-mac-macro-helper.h"
#include "ns3/thz-directional-antenna-helper.h"
#include "ns3/double.h"
#include "ns3/boolean.h"
#include "ns3/string.h"
#include "ns3/uinteger.h"
#include "ns3/time.h"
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

double ProtocolConfigurator::getDataRateForModulation(ModulationScheme modulation) const {
    int index = static_cast<int>(modulation);
    if (index < 0 || index >= 5) {
        throw util::ConfigurationError("modulation", "Invalid modulation scheme index");
    }
    return MODULATION_TABLE[index].dataRate;
}

double ProtocolConfigurator::getBitEnergy(ModulationScheme modulation) const {
    int index = static_cast<int>(modulation);