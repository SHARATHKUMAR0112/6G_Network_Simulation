#include "thz/sim.h"
#include "thz/exceptions.h"
#include "ns3/thz-udp-client-server-helper.h"
#include "ns3/application-container.h"
#include "ns3/uinteger.h"
#include "ns3/double.h"

namespace thz {
namespace sim {

ApplicationManager::ApplicationManager(const config::SimulationConfig& config)
    : config_(config) {
}

void ApplicationManager::installServerApplications(ns3::NodeContainer& servers,
                                                   const ns3::Ipv4InterfaceContainer& interfaces) {
    // Validate inputs
    if (servers.GetN() == 0) {
        throw util::SimulationError("Cannot install server applications: no server nodes provided");
    }
    
    if (interfaces.GetN() == 0) {
        throw util::SimulationError("Cannot install server applications: no interfaces provided");
    }
    
    // Create UDP server helper listening on port 9
    ns3::THzUdpServerHelper serverHelper(9);
    
    // Install server applications on all server nodes
    ns3::ApplicationContainer serverApps = serverHelper.Install(servers);
    
    // Configure application start and stop times
    serverApps.Start(ns3::Seconds(0.0));
    serverApps.Stop(ns3::Seconds(10.0));
}

void ApplicationManager::installClientApplications(ns3::NodeContainer& clients,
                                                   const ns3::Ipv4InterfaceContainer& interfaces) {
    // Validate inputs
    if (clients.GetN() == 0) {
        throw util::SimulationError("Cannot install client applications: no client nodes provided");
    }
    
    if (interfaces.GetN() == 0) {
        throw util::SimulationError("Cannot install client applications: no interfaces provided");
    }
    
    // Get server address (first interface address - the server node)
    ns3::Ipv4Address serverAddress = interfaces.GetAddress(0);
    
    // Get configuration parameters
    int packetSize = config_.getPacketSize();
    double interArrivalTime = config_.getInterArrivalTime();
    
    // Create UDP client helper targeting the server at port 9
    ns3::THzUdpClientHelper clientHelper(serverAddress, 9);
    
    // Configure packet size
    clientHelper.SetAttribute("PacketSize", ns3::UintegerValue(packetSize));
    
    // Configure mean inter-arrival time (exponential distribution)
    // Note: interArrivalTime is in microseconds in the original code
    clientHelper.SetAttribute("Mean", ns3::DoubleValue(interArrivalTime));
    
    // Install client applications on all client nodes
    ns3::ApplicationContainer clientApps = clientHelper.Install(clients);
    
    // Configure application start and stop times
    // Start at 15 microseconds to allow network setup to complete
    clientApps.Start(ns3::MicroSeconds(15));
    clientApps.Stop(ns3::Seconds(10.0));
}

} // namespace sim
} // namespace thz
