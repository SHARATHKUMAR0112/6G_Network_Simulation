#include "thz/sim.h"
#include "thz/exceptions.h"
#include "ns3/internet-stack-helper.h"
#include "ns3/ipv4-address-helper.h"
#include "ns3/arp-cache.h"
#include "ns3/ipv4-l3-protocol.h"
#include "ns3/ipv4-interface.h"
#include "ns3/ipv4-header.h"
#include "ns3/packet.h"
#include "ns3/thz-channel.h"
#include <cmath>

namespace thz {
namespace sim {

// Boltzmann constant [J/K]
const double BOLTZMANN_CONSTANT = 1.380649e-23;

// Default temperature and noise figure
const double DEFAULT_TEMPERATURE = 300.0;  // K
const double DEFAULT_NOISE_FIGURE = 7.0;   // dB

NetworkBuilder::NetworkBuilder(const config::SimulationConfig& config)
    : config_(config) {
}

void NetworkBuilder::createNodes() {
    // Create 1 server node
    serverNodes_.Create(1);
    
    // Create N client nodes based on configuration
    int nodeCount = config_.getNodeCount();
    clientNodes_.Create(nodeCount);
    
    // Combine into a single container for convenience
    allNodes_.Add(serverNodes_);
    allNodes_.Add(clientNodes_);
}

double NetworkBuilder::calculateNoiseFloor() const {
    // Get bandwidth from configuration
    // For configuration 1: 90 GHz
    // For configurations 20-29: 69.12 GHz
    double bandwidth;
    int configuration = config_.getConfiguration();
    
    if (configuration == 1) {
        bandwidth = 90e9;  // Hz
    } else {
        bandwidth = 69.12e9;  // Hz
    }
    
    // Calculate noise floor: 10 * log10(k * T * B) + 30 [dBm]
    double noiseFloor = 10.0 * std::log10(BOLTZMANN_CONSTANT * DEFAULT_TEMPERATURE * bandwidth) + 30.0;
    
    // Add noise figure to get total noise
    double noiseTotal = noiseFloor + DEFAULT_NOISE_FIGURE;
    
    return noiseTotal;
}

void NetworkBuilder::setupChannel() {
    // Calculate noise floor
    double noiseTotal = calculateNoiseFloor();
    
    // Create THz channel with calculated noise floor
    channel_ = ns3::CreateObjectWithAttributes<ns3::THzChannel>(
        "NoiseFloor", ns3::DoubleValue(noiseTotal)
    );
    
    if (!channel_) {
        throw util::SimulationError("Failed to create THzChannel");
    }
}

void NetworkBuilder::installInternetStack() {
    // Install internet stack on all nodes
    ns3::InternetStackHelper internet;
    internet.Install(allNodes_);
}

void NetworkBuilder::assignAddresses() {
    // Check that devices have been created
    if (allDevices_.GetN() == 0) {
        throw util::SimulationError("Cannot assign addresses: no devices created. "
                                   "Ensure PHY/MAC layers are configured before calling assignAddresses()");
    }
    
    // Assign IPv4 addresses from 10.1.2.0/23 subnet
    ns3::Ipv4AddressHelper ipv4;
    ipv4.SetBase("10.1.2.0", "255.255.254.0");
    interfaces_ = ipv4.Assign(allDevices_);
}

void NetworkBuilder::populateARPCache() {
    // Create a shared ARP cache for all nodes
    ns3::Ptr<ns3::ArpCache> arp = ns3::CreateObject<ns3::ArpCache>();
    arp->SetAliveTimeout(ns3::Seconds(3600.0));  // 1 hour timeout
    
    // First pass: populate ARP cache with all MAC-to-IP mappings
    for (uint16_t i = 0; i < allNodes_.GetN(); i++) {
        ns3::Ptr<ns3::Ipv4L3Protocol> ip = allNodes_.Get(i)->GetObject<ns3::Ipv4L3Protocol>();
        if (!ip) {
            throw util::SimulationError("Node " + std::to_string(i) + " does not have IPv4 protocol installed");
        }
        
        int ninter = static_cast<int>(ip->GetNInterfaces());
        for (int j = 0; j < ninter; j++) {
            ns3::Ptr<ns3::Ipv4Interface> ipIface = ip->GetInterface(j);
            if (!ipIface) {
                continue;
            }
            
            ns3::Ptr<ns3::NetDevice> device = ipIface->GetDevice();
            if (!device) {
                continue;
            }
            
            ns3::Mac48Address addr = ns3::Mac48Address::ConvertFrom(device->GetAddress());
            
            for (uint32_t k = 0; k < ipIface->GetNAddresses(); k++) {
                ns3::Ipv4Address ipAddr = ipIface->GetAddress(k).GetLocal();
                
                // Skip loopback addresses
                if (ipAddr == ns3::Ipv4Address::GetLoopback()) {
                    continue;
                }
                
                // Add entry to ARP cache
                ns3::ArpCache::Entry* entry = arp->Add(ipAddr);
                
                // Create a dummy packet for the ARP entry
                ns3::Ipv4Header ipHeader;
                ns3::Ptr<ns3::Packet> packet = ns3::Create<ns3::Packet>();
                packet->AddHeader(ipHeader);
                
                // Mark entry as waiting for reply, then mark as alive
                entry->MarkWaitReply(ns3::ArpCache::Ipv4PayloadHeaderPair(packet, ipHeader));
                entry->MarkAlive(addr);
            }
        }
    }
    
    // Second pass: assign the shared ARP cache to all interfaces
    for (uint16_t i = 0; i < allNodes_.GetN(); i++) {
        ns3::Ptr<ns3::Ipv4L3Protocol> ip = allNodes_.Get(i)->GetObject<ns3::Ipv4L3Protocol>();
        if (!ip) {
            continue;
        }
        
        int ninter = static_cast<int>(ip->GetNInterfaces());
        for (int j = 0; j < ninter; j++) {
            ns3::Ptr<ns3::Ipv4Interface> ipIface = ip->GetInterface(j);
            if (ipIface) {
                ipIface->SetArpCache(arp);
            }
        }
    }
}

} // namespace sim
} // namespace thz
