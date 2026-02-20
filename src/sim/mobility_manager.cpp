#include "thz/sim.h"
#include "thz/exceptions.h"
#include "ns3/mobility-helper.h"
#include "ns3/constant-position-mobility-model.h"
#include "ns3/list-position-allocator.h"

namespace thz {
namespace sim {

MobilityManager::MobilityManager(const config::SimulationConfig& config)
    : config_(config), radius_(calculateRadius()) {
}

double MobilityManager::calculateRadius() const {
    int configuration = config_.getConfiguration();
    
    // Radius values based on configuration from Thz_Demo.cc
    switch (configuration) {
        case 1:
            return 2.7;   // meters - True THz window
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
            // Default radius for unknown configurations
            return 20.0;  // meters
    }
}

void MobilityManager::setupServerMobility(ns3::NodeContainer& nodes) {
    if (nodes.GetN() == 0) {
        throw util::SimulationError("Cannot setup server mobility: node container is empty");
    }
    
    // Create mobility helper
    ns3::MobilityHelper mobility;
    
    // Create position allocator for fixed position at origin
    ns3::Ptr<ns3::ListPositionAllocator> positionAlloc = 
        ns3::CreateObject<ns3::ListPositionAllocator>();
    
    // Add origin position (0, 0, 0) for server node
    positionAlloc->Add(ns3::Vector(0.0, 0.0, 0.0));
    
    // Set position allocator
    mobility.SetPositionAllocator(positionAlloc);
    
    // Set mobility model to constant position (stationary)
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    
    // Install mobility on server nodes
    mobility.Install(nodes);
}

void MobilityManager::setupClientMobility(ns3::NodeContainer& nodes) {
    if (nodes.GetN() == 0) {
        throw util::SimulationError("Cannot setup client mobility: node container is empty");
    }
    
    // Create mobility helper
    ns3::MobilityHelper mobility;
    
    // Set position allocator to uniform disc distribution
    // Clients are distributed uniformly within a disc centered at (0, 0)
    // with radius determined by configuration
    mobility.SetPositionAllocator("ns3::UniformDiscPositionAllocator",
                                 "X", ns3::DoubleValue(0.0),
                                 "Y", ns3::DoubleValue(0.0),
                                 "rho", ns3::DoubleValue(radius_));
    
    // Set mobility model to constant position (stationary)
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    
    // Install mobility on client nodes
    mobility.Install(nodes);
}

} // namespace sim
} // namespace thz
