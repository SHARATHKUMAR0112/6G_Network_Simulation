#ifndef THZ_SIM_H
#define THZ_SIM_H

#include "thz/config.h"
#include "ns3/node-container.h"
#include "ns3/net-device-container.h"
#include "ns3/ipv4-interface-container.h"
#include "ns3/ptr.h"

// Include THz module headers
#include "ns3/thz-channel.h"

namespace thz {
namespace sim {

// Forward declarations
class AnimationManager;

/**
 * @brief NetworkBuilder class for setting up THz network topology
 * 
 * Extracts network setup logic from the monolithic Thz_Demo.cc into a
 * modular, testable component. Handles node creation, channel setup,
 * internet stack installation, address assignment, and ARP cache population.
 */
class NetworkBuilder {
public:
    /**
     * @brief Construct a NetworkBuilder with the given configuration
     * @param config Simulation configuration containing network parameters
     */
    explicit NetworkBuilder(const config::SimulationConfig& config);
    
    /**
     * @brief Create server and client nodes based on configuration
     * 
     * Creates 1 server node and N client nodes where N is specified
     * in the configuration's nodeCount parameter.
     */
    void createNodes();
    
    /**
     * @brief Set up the THz channel with noise floor calculation
     * 
     * Creates a THzChannel object and configures it with the calculated
     * noise floor based on temperature, bandwidth, and noise figure.
     * 
     * Noise floor calculation:
     * - noiseFloor = 10 * log10(k * T * B) + 30 [dBm]
     * - noiseTotal = noiseFloor + noiseFigure [dBm]
     * 
     * where k = Boltzmann constant, T = temperature (K), B = bandwidth (Hz)
     */
    void setupChannel();
    
    /**
     * @brief Install internet stack on all nodes
     * 
     * Installs IPv4 protocol stack on both server and client nodes,
     * enabling IP-based communication.
     */
    void installInternetStack();
    
    /**
     * @brief Assign IPv4 addresses to all network devices
     * 
     * Assigns addresses from the 10.1.2.0/23 subnet to all devices.
     * Server gets the first address, clients get subsequent addresses.
     */
    void assignAddresses();
    
    /**
     * @brief Populate ARP cache for all nodes
     * 
     * Pre-populates the ARP cache with MAC-to-IP mappings for all nodes
     * to avoid ARP resolution delays during simulation. Sets cache timeout
     * to 3600 seconds to ensure entries remain valid throughout simulation.
     */
    void populateARPCache();
    
    // Getters for accessing created network components
    ns3::NodeContainer& getServerNodes() { return serverNodes_; }
    ns3::NodeContainer& getClientNodes() { return clientNodes_; }
    ns3::NodeContainer& getAllNodes() { return allNodes_; }
    ns3::NetDeviceContainer getServerDevices() const { return serverDevices_; }
    ns3::NetDeviceContainer getClientDevices() const { return clientDevices_; }
    ns3::NetDeviceContainer getAllDevices() const { return allDevices_; }
    ns3::Ptr<ns3::THzChannel> getChannel() const { return channel_; }
    ns3::Ipv4InterfaceContainer getInterfaces() const { return interfaces_; }
    
private:
    config::SimulationConfig config_;
    
    // Network components
    ns3::NodeContainer serverNodes_;
    ns3::NodeContainer clientNodes_;
    ns3::NodeContainer allNodes_;
    ns3::NetDeviceContainer serverDevices_;
    ns3::NetDeviceContainer clientDevices_;
    ns3::NetDeviceContainer allDevices_;
    ns3::Ptr<ns3::THzChannel> channel_;
    ns3::Ipv4InterfaceContainer interfaces_;
    
    // Helper method for noise floor calculation
    double calculateNoiseFloor() const;
};

/**
 * @brief NodeConfigurator class for configuring PHY, MAC, and antenna layers
 * 
 * Extracts node configuration logic from the monolithic Thz_Demo.cc into a
 * modular, testable component. Handles PHY layer parameters (power, thresholds,
 * data rates), MAC layer configuration, and antenna setup.
 */
class NodeConfigurator {
public:
    /**
     * @brief Construct a NodeConfigurator with the given configuration
     * @param config Simulation configuration containing PHY/MAC parameters
     */
    explicit NodeConfigurator(const config::SimulationConfig& config);
    
    /**
     * @brief Configure PHY layer for all devices
     * 
     * Sets PHY layer parameters including:
     * - Carrier sense power threshold
     * - Transmit power
     * - SINR threshold
     * - Basic rate (control packets)
     * - Data rate (data packets)
     * 
     * @param devices Network devices to configure
     */
    void configurePhyLayer(ns3::NetDeviceContainer& devices);
    
    /**
     * @brief Configure MAC layer for all devices
     * 
     * Sets MAC layer parameters based on protocol type (CSMA, ADAPT-1, CSMA/CA, ADAPT-3).
     * Configuration includes protocol-specific parameters like backoff slots, RTS retry limits,
     * and handshake modes.
     * 
     * @param devices Network devices to configure
     */
    void configureMacLayer(ns3::NetDeviceContainer& devices);
    
    /**
     * @brief Configure antennas for all devices
     * 
     * Sets antenna parameters including:
     * - Maximum gain
     * - Beamwidth
     * - Turning speed (for CSMA/CSMA-CA protocols)
     * 
     * @param devices Network devices to configure
     */
    void configureAntennas(ns3::NetDeviceContainer& devices);
    
private:
    config::SimulationConfig config_;
    
    /**
     * @brief Calculate noise floor based on temperature and bandwidth
     * @return Noise floor in dBm
     */
    double calculateNoiseFloor() const;
    
    /**
     * @brief Calculate carrier sense threshold for a given modulation scheme
     * @param modulation Modulation scheme
     * @return Carrier sense threshold in dBm
     */
    double calculateCarrierSenseThreshold(ModulationScheme modulation) const;
    
    /**
     * @brief Calculate SINR threshold for a given modulation scheme
     * @param modulation Modulation scheme
     * @return SINR threshold in dB
     */
    double calculateSINRThreshold(ModulationScheme modulation) const;
    
    /**
     * @brief Get data rate for a given modulation scheme
     * @param modulation Modulation scheme
     * @return Data rate in bps
     */
    double getDataRate(ModulationScheme modulation) const;
    
    /**
     * @brief Get bit energy (Eb/N0) for a given modulation scheme
     * @param modulation Modulation scheme
     * @return Bit energy in dB
     */
    double getBitEnergy(ModulationScheme modulation) const;
    
    /**
     * @brief Get bandwidth based on configuration
     * @return Bandwidth in Hz
     */
    double getBandwidth() const;
};

/**
 * @brief MobilityManager class for configuring node positions and mobility models
 * 
 * Extracts mobility setup logic from the monolithic Thz_Demo.cc into a
 * modular, testable component. Handles server node positioning (fixed at origin)
 * and client node positioning (uniform disc distribution).
 */
class MobilityManager {
public:
    /**
     * @brief Construct a MobilityManager with the given configuration
     * @param config Simulation configuration containing mobility parameters
     */
    explicit MobilityManager(const config::SimulationConfig& config);
    
    /**
     * @brief Set up server mobility (fixed position at origin)
     * 
     * Configures server nodes with ConstantPositionMobilityModel at position (0, 0, 0).
     * Server nodes remain stationary throughout the simulation.
     * 
     * @param nodes Server node container to configure
     */
    void setupServerMobility(ns3::NodeContainer& nodes);
    
    /**
     * @brief Set up client mobility (uniform disc distribution)
     * 
     * Configures client nodes with ConstantPositionMobilityModel positioned
     * uniformly within a disc centered at (0, 0) with radius determined by
     * the configuration. Uses UniformDiscPositionAllocator for random placement.
     * 
     * The radius is determined based on the configuration number:
     * - Config 20: 18 meters
     * - Config 21: 16.7 meters
     * - Config 22: 34 meters
     * - Config 23: 35 meters
     * - Config 24: 30 meters
     * - Config 25: 48 meters
     * - Config 26: 40 meters
     * - Config 27: 64 meters
     * - Config 28: 8.4 meters
     * - Config 29: 7.5 meters
     * - Config 1: 2.7 meters
     * 
     * @param nodes Client node container to configure
     */
    void setupClientMobility(ns3::NodeContainer& nodes);
    
    /**
     * @brief Get the radius used for client node distribution
     * @return Radius in meters
     */
    double getRadius() const { return radius_; }
    
private:
    config::SimulationConfig config_;
    double radius_;  // Radius for client node distribution
    
    /**
     * @brief Calculate radius based on configuration
     * @return Radius in meters
     */
    double calculateRadius() const;
};

/**
 * @brief ProtocolConfigurator class for configuring MAC protocol-specific parameters
 * 
 * Extracts protocol configuration logic from the monolithic Thz_Demo.cc into a
 * modular, testable component. Handles protocol-specific MAC layer configuration
 * for ADAPT (1-way and 3-way handshake) and CSMA (0-way and 2-way handshake) protocols.
 */
class ProtocolConfigurator {
public:
    /**
     * @brief Construct a ProtocolConfigurator with the given configuration
     * @param config Simulation configuration containing protocol parameters
     */
    explicit ProtocolConfigurator(const config::SimulationConfig& config);
    
    /**
     * @brief Configure ADAPT protocol (ADAPT-1 or ADAPT-3)
     * 
     * Configures MAC layer for ADAPT protocols with directional antenna support.
     * ADAPT-1 uses 1-way handshake, ADAPT-3 uses 3-way handshake.
     * 
     * Configuration includes:
     * - Carrier sense thresholds for all modulation schemes (adaptive MCS)
     * - White list usage for node filtering
     * - Backoff slots for random backoff
     * - RTS retry limit for client nodes
     * - Propagation delay based on network radius
     * - Handshake mode (1-way or 3-way)
     * 
     * @param serverDevices Server node network devices
     * @param clientDevices Client node network devices
     */
    void configureADAPT(ns3::NetDeviceContainer& serverDevices,
                        ns3::NetDeviceContainer& clientDevices);
    
    /**
     * @brief Configure CSMA protocol (CSMA or CSMA/CA)
     * 
     * Configures MAC layer for CSMA-based protocols with turning directional antennas.
     * CSMA uses 0-way handshake, CSMA/CA uses 2-way handshake.
     * 
     * Configuration includes:
     * - Turning speed for directional antenna rotation
     * - Number of sectors and beamwidth
     * - Data rate and basic rate
     * - Network radius and node count
     * - Packet size and inter-arrival time
     * - Handshake mode (0-way or 2-way)
     * 
     * @param serverDevices Server node network devices
     * @param clientDevices Client node network devices
     */
    void configureCSMA(ns3::NetDeviceContainer& serverDevices,
                       ns3::NetDeviceContainer& clientDevices);
    
private:
    config::SimulationConfig config_;
    
    /**
     * @brief Calculate carrier sense threshold for a given modulation scheme
     * @param modulation Modulation scheme
     * @return Carrier sense threshold in dBm
     */
    double calculateCarrierSenseThreshold(ModulationScheme modulation) const;
    
    /**
     * @brief Calculate turning speed for CSMA protocols
     * @return Turning speed in degrees/second
     */
    double calculateTurningSpeed() const;
    
    /**
     * @brief Get number of sectors based on configuration
     * @return Number of antenna sectors
     */
    int getSectors() const;
    
    /**
     * @brief Get network radius based on configuration
     * @return Radius in meters
     */
    double getRadius() const;
    
    /**
     * @brief Get data rate for current modulation scheme
     * @return Data rate in bps
     */
    double getDataRate() const;
    
    /**
     * @brief Get bandwidth based on configuration
     * @return Bandwidth in Hz
     */
    double getBandwidth() const;
    
    /**
     * @brief Calculate noise floor
     * @return Noise floor in dBm
     */
    double calculateNoiseFloor() const;
    
    /**
     * @brief Get bit energy for a given modulation scheme
     * @param modulation Modulation scheme
     * @return Bit energy (Eb/N0) in dB
     */
    double getBitEnergy(ModulationScheme modulation) const;
    
    /**
     * @brief Get data rate for a given modulation scheme
     * @param modulation Modulation scheme
     * @return Data rate in bps
     */
    double getDataRateForModulation(ModulationScheme modulation) const;
};

/**
 * @brief ApplicationManager class for installing and configuring UDP applications
 * 
 * Extracts application setup logic from the monolithic Thz_Demo.cc into a
 * modular, testable component. Handles UDP server and client application
 * installation with traffic generator configuration.
 */
class ApplicationManager {
public:
    /**
     * @brief Construct an ApplicationManager with the given configuration
     * @param config Simulation configuration containing application parameters
     */
    explicit ApplicationManager(const config::SimulationConfig& config);
    
    /**
     * @brief Install UDP server applications on server nodes
     * 
     * Installs THzUdpServer applications on server nodes listening on port 9.
     * Server applications start at time 0.0s and stop at 10.0s.
     * 
     * @param servers Server node container
     * @param interfaces IPv4 interface container for address lookup
     */
    void installServerApplications(ns3::NodeContainer& servers,
                                   const ns3::Ipv4InterfaceContainer& interfaces);
    
    /**
     * @brief Install UDP client applications on client nodes
     * 
     * Installs THzUdpClient applications on client nodes with traffic generator.
     * Client applications:
     * - Target server at interface address 0 (first server)
     * - Use port 9
     * - Generate packets with configured packet size
     * - Use exponential inter-arrival time distribution with configured mean
     * - Start at 15 microseconds
     * - Stop at 10.0s
     * 
     * @param clients Client node container
     * @param interfaces IPv4 interface container for server address lookup
     */
    void installClientApplications(ns3::NodeContainer& clients,
                                   const ns3::Ipv4InterfaceContainer& interfaces);
    
private:
    config::SimulationConfig config_;
};

/**
 * @brief SimulationRunner class for orchestrating complete simulation execution
 * 
 * Main orchestrator that coordinates all simulation components in the correct
 * dependency order. Handles simulation setup, execution, trace file generation,
 * and cleanup. This class integrates NetworkBuilder, NodeConfigurator,
 * MobilityManager, ProtocolConfigurator, and ApplicationManager to execute
 * a complete THz network simulation.
 */
class SimulationRunner {
public:
    /**
     * @brief Construct a SimulationRunner with the given configuration
     * @param config Simulation configuration containing all parameters
     */
    explicit SimulationRunner(const config::SimulationConfig& config);
    
    /**
     * @brief Set up the simulation environment
     * 
     * Initializes all components in the correct dependency order:
     * 1. NetworkBuilder - creates nodes, channel, installs internet stack
     * 2. NodeConfigurator - configures PHY/MAC/antenna layers
     * 3. MobilityManager - sets up node positions
     * 4. ProtocolConfigurator - configures protocol-specific parameters
     * 5. ApplicationManager - installs UDP applications
     * 
     * This method must be called before run().
     * 
     * @throws SimulationError if setup fails at any stage
     */
    void setup();
    
    /**
     * @brief Run the ns-3 simulation
     * 
     * Executes the simulation using ns3::Simulator::Run().
     * Generates trace file with naming convention: trace_{config_hash}_{timestamp}.txt
     * 
     * Trace file format (5 space-delimited fields per line):
     * - client_id: Source node identifier
     * - packet_size: Packet size in bytes
     * - packet_delay: End-to-end delay in microseconds
     * - success: 1 if delivered, 0 if failed
     * - discard: 1 if discarded, 0 if not discarded
     * 
     * This method must be called after setup().
     * 
     * @throws SimulationError if simulation execution fails
     */
    void run();
    
    /**
     * @brief Clean up simulation resources
     * 
     * Calls ns3::Simulator::Destroy() to clean up all simulation objects.
     * This method should be called after run() completes.
     */
    void cleanup();
    
    /**
     * @brief Get the path to the generated trace file
     * @return Full path to the trace file
     */
    std::string getTraceFilePath() const { return traceFilePath_; }
    
    /**
     * @brief Get the path to the generated NetAnim XML file
     * @return Full path to the NetAnim XML file (empty if animation not enabled)
     */
    std::string getAnimationFilePath() const { return animationFilePath_; }
    
    /**
     * @brief Check if animation output was generated
     * @return true if animation file was generated, false otherwise
     */
    bool hasAnimationOutput() const { return hasAnimationOutput_; }
    
    /**
     * @brief Check if NetAnim viewer is installed on the system
     * @return true if NetAnim is installed, false otherwise
     */
    static bool isNetAnimInstalled();
    
    /**
     * @brief Get NetAnim installation instructions
     * @return Installation command string
     */
    static std::string getNetAnimInstallInstructions();
    
private:
    config::SimulationConfig config_;
    std::string traceFilePath_;
    std::string animationFilePath_;
    bool hasAnimationOutput_;
    
    // Component instances
    std::unique_ptr<NetworkBuilder> networkBuilder_;
    std::unique_ptr<NodeConfigurator> nodeConfigurator_;
    std::unique_ptr<MobilityManager> mobilityManager_;
    std::unique_ptr<ProtocolConfigurator> protocolConfigurator_;
    std::unique_ptr<ApplicationManager> applicationManager_;
    std::unique_ptr<AnimationManager> animationManager_;
    
    /**
     * @brief Generate trace file path with naming convention
     * @return Trace file path: trace_{config_hash}_{timestamp}.txt
     */
    std::string generateTraceFilePath() const;
    
    /**
     * @brief Generate animation file path with naming convention
     * @return Animation file path: anim_{config_hash}_{timestamp}.xml
     */
    std::string generateAnimationFilePath() const;
    
    /**
     * @brief Set up trace file generation callbacks
     * 
     * Configures ns-3 trace sinks to capture packet transmission events
     * and write them to the trace file in the required format.
     */
    void setupTraceFile();
    
    /**
     * @brief Set up NetAnim animation generation
     * 
     * Configures NetAnim to generate XML file with:
     * - Node positions and identifiers
     * - Packet transmission events with timestamps
     * - Link information between nodes
     * 
     * Only called if animation is enabled in configuration.
     */
    void setupAnimation();
};

} // namespace sim
} // namespace thz

#endif // THZ_SIM_H
