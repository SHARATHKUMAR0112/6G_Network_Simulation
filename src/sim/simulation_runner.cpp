#include "thz/sim.h"
#include "thz/exceptions.h"
#include "thz/logger.h"
#include "animation_manager.h"
#include "ns3/simulator.h"
#include "ns3/core-module.h"
#include "ns3/netanim-module.h"
#include "ns3/thz-helper.h"
#include "ns3/thz-phy-macro-helper.h"
#include "ns3/thz-mac-macro-ap-helper.h"
#include "ns3/thz-mac-macro-client-helper.h"
#include "ns3/thz-mac-macro-helper.h"
#include "ns3/thz-directional-antenna-helper.h"
#include <chrono>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <cmath>

namespace thz {
namespace sim {

// Physical constants
const double BOLTZMANN_CONSTANT = 1.380649e-23;  // [J/K]
const double DEFAULT_TEMPERATURE = 300.0;         // [K]
const double DEFAULT_NOISE_FIGURE = 7.0;          // [dB]

// Modulation scheme parameters
struct ModulationParams {
    double dataRate;    // bps
    double bitEnergy;   // dB (Eb/N0)
};

const ModulationParams MODULATION_TABLE[] = {
    {52.4e9, 10.6},    // BPSK
    {105.28e9, 10.6},  // QPSK
    {157.44e9, 14.0},  // PSK_8
    {210.24e9, 14.4},  // QAM_16
    {315.52e9, 18.8}   // QAM_64
};

// Global trace file stream
static std::ofstream g_traceFile;

// Trace callback function for packet transmission events
static void PacketTraceCallback(int clientId, int packetSize, double packetDelay, 
                               bool success, bool discard) {
    if (g_traceFile.is_open()) {
        g_traceFile << clientId << " " 
                   << packetSize << " " 
                   << packetDelay << " " 
                   << (success ? 1 : 0) << " " 
                   << (discard ? 1 : 0) << std::endl;
    }
}

SimulationRunner::SimulationRunner(const config::SimulationConfig& config)
    : config_(config), hasAnimationOutput_(false) {
    // Initialize AnimationManager if animation is enabled
    if (config_.getEnableAnimation()) {
        animationManager_ = std::make_unique<AnimationManager>(config_);
        util::Logger::getInstance().info("SimulationRunner", 
                                        "AnimationManager initialized");
    }
}

std::string SimulationRunner::generateTraceFilePath() const {
    // Generate config hash
    std::string configHash = config_.computeHash();
    
    // Generate timestamp
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    std::tm tm_now;
    
#ifdef _WIN32
    localtime_s(&tm_now, &time_t_now);
#else
    localtime_r(&time_t_now, &tm_now);
#endif
    
    std::ostringstream oss;
    oss << "trace_" << configHash << "_" 
        << std::put_time(&tm_now, "%Y%m%d_%H%M%S") << ".txt";
    
    return oss.str();
}

std::string SimulationRunner::generateAnimationFilePath() const {
    // Generate config hash
    std::string configHash = config_.computeHash();
    
    // Generate timestamp
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    std::tm tm_now;
    
#ifdef _WIN32
    localtime_s(&tm_now, &time_t_now);
#else
    localtime_r(&time_t_now, &tm_now);
#endif
    
    std::ostringstream oss;
    oss << "anim_" << configHash << "_" 
        << std::put_time(&tm_now, "%Y%m%d_%H%M%S") << ".xml";
    
    return oss.str();
}

void SimulationRunner::setup() {
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Starting simulation setup");
    
    // Set random seed for reproducibility
    ns3::RngSeedManager::SetSeed(config_.getRandomSeed());
    ns3::RngSeedManager::SetRun(1);
    
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Random seed set to " + std::to_string(config_.getRandomSeed()));
    
    // Step 1: Create NetworkBuilder and set up network
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Step 1: Creating network topology");
    networkBuilder_ = std::make_unique<NetworkBuilder>(config_);
    networkBuilder_->createNodes();
    networkBuilder_->setupChannel();
    
    // Step 2: Create NodeConfigurator and configure PHY/MAC/Antenna layers
    // Note: In ns-3, device creation and configuration must happen together
    // We need to create devices using helpers that configure them during creation
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Step 2: Configuring PHY/MAC/Antenna layers and creating devices");
    
    nodeConfigurator_ = std::make_unique<NodeConfigurator>(config_);
    
    // Get configuration parameters
    MACProtocol protocol = config_.getProtocol();
    ModulationScheme modulation = config_.getModulation();
    int configuration = config_.getConfiguration();
    
    // Calculate PHY parameters
    double bandwidth = (configuration == 1) ? 90e9 : 69.12e9;
    double noiseFloor = 10.0 * std::log10(BOLTZMANN_CONSTANT * DEFAULT_TEMPERATURE * bandwidth) + 30.0;
    double noiseTotal = noiseFloor + DEFAULT_NOISE_FIGURE;
    
    int modIndex = static_cast<int>(modulation);
    double dataRate = MODULATION_TABLE[modIndex].dataRate;
    double bitEnergy = MODULATION_TABLE[modIndex].bitEnergy;
    double sinrTh = bitEnergy + 10.0 * std::log10(dataRate / bandwidth);
    double carrierSenseTh = noiseTotal + sinrTh;
    
    double txPower = (configuration == 1) ? 0.0 : 20.0;
    
    // Calculate antenna parameters
    int sectors;
    switch (configuration) {
        case 20: sectors = 30; break;
        case 21: sectors = 45; break;
        case 22: sectors = 30; break;
        case 23: sectors = 45; break;
        case 24: sectors = 60; break;
        case 25: sectors = 30; break;
        case 26: sectors = 45; break;
        case 27: sectors = 60; break;
        case 28: sectors = 15; break;
        case 29: sectors = 30; break;
        default: sectors = 30; break;
    }
    
    double beamwidth = 360.0 / sectors;
    double maxGain = 20.0 * std::log10(sectors) - 4.971498726941338;
    
    // Create devices based on protocol type
    ns3::NetDeviceContainer serverDevices, clientDevices, allDevices;
    
    if (protocol == MACProtocol::ADAPT_1 || protocol == MACProtocol::ADAPT_3) {
        // ADAPT protocols use directional antennas without turning
        util::Logger::getInstance().info("SimulationRunner", 
                                        "Configuring ADAPT protocol devices");
        
        // Create PHY helper
        ns3::THzPhyMacroHelper phyHelper;
        phyHelper.SetChannel(networkBuilder_->getChannel());
        phyHelper.Set("TxPower", ns3::DoubleValue(txPower));
        phyHelper.Set("CSTH", ns3::DoubleValue(carrierSenseTh));
        phyHelper.Set("SinrTh", ns3::DoubleValue(sinrTh));
        phyHelper.Set("BasicRate", ns3::DoubleValue(dataRate));
        phyHelper.Set("DataRate", ns3::DoubleValue(dataRate));
        
        // Create MAC helpers for AP (server) and Client
        ns3::THzMacMacroApHelper macApHelper;
        ns3::THzMacMacroClientHelper macClientHelper;
        
        // Create directional antenna helper
        ns3::THzDirectionalAntennaHelper dirAntennaHelper;
        dirAntennaHelper.SetAttribute("MaxGain", ns3::DoubleValue(maxGain));
        dirAntennaHelper.SetAttribute("BeamWidth", ns3::DoubleValue(beamwidth));
        
        // Create THz helper
        ns3::THzHelper thzHelper;
        
        // Install devices on server nodes (AP)
        serverDevices = thzHelper.Install(networkBuilder_->getServerNodes(), 
                                         phyHelper, macApHelper, dirAntennaHelper);
        
        // Install devices on client nodes
        clientDevices = thzHelper.Install(networkBuilder_->getClientNodes(), 
                                         phyHelper, macClientHelper, dirAntennaHelper);
        
    } else {
        // CSMA protocols use directional antennas with turning
        util::Logger::getInstance().info("SimulationRunner", 
                                        "Configuring CSMA protocol devices");
        
        // Create PHY helper
        ns3::THzPhyMacroHelper phyHelper;
        phyHelper.SetChannel(networkBuilder_->getChannel());
        phyHelper.Set("TxPower", ns3::DoubleValue(txPower));
        phyHelper.Set("CSTH", ns3::DoubleValue(carrierSenseTh));
        phyHelper.Set("SinrTh", ns3::DoubleValue(sinrTh));
        phyHelper.Set("BasicRate", ns3::DoubleValue(dataRate));
        phyHelper.Set("DataRate", ns3::DoubleValue(dataRate));
        
        // Create MAC helper (same for all nodes in CSMA)
        ns3::THzMacMacroHelper macHelper;
        
        // Create directional antenna helper with turning
        ns3::THzDirectionalAntennaHelper dirAntennaHelper;
        dirAntennaHelper.SetAttribute("MaxGain", ns3::DoubleValue(maxGain));
        dirAntennaHelper.SetAttribute("BeamWidth", ns3::DoubleValue(beamwidth));
        dirAntennaHelper.SetAttribute("TurningSpeed", ns3::DoubleValue(
            (configuration == 20) ? 9000.0 : (configuration == 29) ? 19000.0 : 9000.0));
        
        // Create THz helper
        ns3::THzHelper thzHelper;
        
        // Install devices on all nodes
        allDevices = thzHelper.Install(networkBuilder_->getAllNodes(), 
                                      phyHelper, macHelper, dirAntennaHelper);
        
        // Split into server and client devices
        serverDevices.Add(allDevices.Get(0));
        for (uint32_t i = 1; i < allDevices.GetN(); ++i) {
            clientDevices.Add(allDevices.Get(i));
        }
    }
    
    // Combine all devices
    allDevices.Add(serverDevices);
    allDevices.Add(clientDevices);
    
    // Store devices in NetworkBuilder for later use
    // Note: This is a workaround since devices are created here but NetworkBuilder needs them
    // In a cleaner design, device creation would be part of NetworkBuilder
    
    // Step 3: Install internet stack and assign addresses
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Step 3: Installing internet stack and assigning addresses");
    networkBuilder_->installInternetStack();
    
    // We need to manually set the devices in NetworkBuilder since they were created here
    // This is a limitation of the current design
    // For now, we'll work around it by directly assigning addresses to the devices we created
    ns3::Ipv4AddressHelper ipv4;
    ipv4.SetBase("10.1.2.0", "255.255.254.0");
    ns3::Ipv4InterfaceContainer interfaces = ipv4.Assign(allDevices);
    
    networkBuilder_->populateARPCache();
    
    // Step 4: Set up mobility
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Step 4: Setting up node mobility");
    mobilityManager_ = std::make_unique<MobilityManager>(config_);
    mobilityManager_->setupServerMobility(networkBuilder_->getServerNodes());
    mobilityManager_->setupClientMobility(networkBuilder_->getClientNodes());
    
    // Step 5: Configure protocol-specific parameters
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Step 5: Configuring protocol-specific parameters");
    protocolConfigurator_ = std::make_unique<ProtocolConfigurator>(config_);
    
    if (protocol == MACProtocol::ADAPT_1 || protocol == MACProtocol::ADAPT_3) {
        protocolConfigurator_->configureADAPT(serverDevices, clientDevices);
    } else {
        protocolConfigurator_->configureCSMA(serverDevices, clientDevices);
    }
    
    // Step 6: Install applications
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Step 6: Installing applications");
    applicationManager_ = std::make_unique<ApplicationManager>(config_);
    applicationManager_->installServerApplications(networkBuilder_->getServerNodes(), interfaces);
    applicationManager_->installClientApplications(networkBuilder_->getClientNodes(), interfaces);
    
    // Step 7: Configure animation if enabled
    if (config_.getEnableAnimation() && animationManager_) {
        util::Logger::getInstance().info("SimulationRunner", 
                                        "Step 7: Configuring NetAnim animation");
        
        try {
            // Generate animation file path
            animationFilePath_ = generateAnimationFilePath();
            
            // Initialize animation with output path
            animationManager_->initialize(animationFilePath_);
            
            // Configure nodes for animation
            animationManager_->configureNodes(networkBuilder_->getServerNodes(), 
                                             networkBuilder_->getClientNodes());
            
            // Enable packet metadata
            animationManager_->enablePacketMetadata();
            
            // Set update interval
            animationManager_->setUpdateInterval(config_.getAnimationUpdateInterval());
            
            // Mark that animation output will be generated
            hasAnimationOutput_ = true;
            
            util::Logger::getInstance().info("SimulationRunner", 
                                            "NetAnim animation configured: " + animationFilePath_);
        } catch (const std::exception& e) {
            // Log error but allow simulation to continue
            util::Logger::getInstance().error("SimulationRunner", 
                                             "Failed to configure NetAnim animation: " + std::string(e.what()));
            util::Logger::getInstance().warning("SimulationRunner", 
                                               "Simulation will continue without animation output");
            
            // Mark that animation failed
            hasAnimationOutput_ = false;
            animationFilePath_ = "";
            
            // Don't throw - allow simulation to proceed without animation
        }
    }
    
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Simulation setup completed successfully");
}

void SimulationRunner::setupTraceFile() {
    // Generate trace file path
    traceFilePath_ = generateTraceFilePath();
    
    // Open trace file for writing
    g_traceFile.open(traceFilePath_);
    if (!g_traceFile.is_open()) {
        throw util::IOError(traceFilePath_, "Failed to open trace file for writing");
    }
    
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Trace file created: " + traceFilePath_);
    
    // Note: In the actual implementation, we would connect trace sources here
    // to capture packet transmission events and write them to the trace file.
    // This requires access to the THz module's trace sources, which would be
    // connected using ns-3's Config::Connect mechanism.
    // For now, we'll leave this as a placeholder for the actual trace connection.
}

void SimulationRunner::setupAnimation() {
    // Only set up animation if enabled in configuration
    if (!config_.getEnableAnimation()) {
        return;
    }
    
    // Generate animation file path
    animationFilePath_ = generateAnimationFilePath();
    
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Setting up NetAnim animation: " + animationFilePath_);
    
    // Create AnimationInterface
    // Note: AnimationInterface must be created after all nodes are positioned
    // and before Simulator::Run() is called
    ns3::AnimationInterface anim(animationFilePath_);
    
    // Set node descriptions for better visualization
    ns3::NodeContainer serverNodes = networkBuilder_->getServerNodes();
    ns3::NodeContainer clientNodes = networkBuilder_->getClientNodes();
    
    // Set server node description
    for (uint32_t i = 0; i < serverNodes.GetN(); ++i) {
        uint32_t nodeId = serverNodes.Get(i)->GetId();
        anim.UpdateNodeDescription(nodeId, "Server");
        anim.UpdateNodeColor(nodeId, 255, 0, 0);  // Red for server
        anim.UpdateNodeSize(nodeId, 5.0, 5.0);    // Larger size for server
    }
    
    // Set client node descriptions
    for (uint32_t i = 0; i < clientNodes.GetN(); ++i) {
        uint32_t nodeId = clientNodes.Get(i)->GetId();
        anim.UpdateNodeDescription(nodeId, "Client_" + std::to_string(i));
        anim.UpdateNodeColor(nodeId, 0, 0, 255);  // Blue for clients
        anim.UpdateNodeSize(nodeId, 3.0, 3.0);    // Smaller size for clients
    }
    
    // Enable packet metadata for packet transmission visualization
    anim.EnablePacketMetadata(true);
    
    // Enable IP addresses display
    anim.EnableIpv4RouteTracking("routes.xml", ns3::Seconds(0), ns3::Seconds(config_.getSimulationDuration()), 
                                 ns3::Seconds(0.25));
    
    util::Logger::getInstance().info("SimulationRunner", 
                                    "NetAnim animation configured successfully");
    
    // Note: The AnimationInterface object must persist for the duration of the simulation
    // In this implementation, we create it as a local variable which will be destroyed
    // after this method returns. In a production implementation, we would need to store
    // it as a member variable or use a different approach to ensure it persists.
    // For now, this serves as a demonstration of the NetAnim integration approach.
}

void SimulationRunner::run() {
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Starting simulation execution");
    
    // Set up trace file
    setupTraceFile();
    
    // Set up animation if enabled
    if (config_.getEnableAnimation()) {
        setupAnimation();
    }
    
    // Set simulation stop time
    double duration = config_.getSimulationDuration();
    ns3::Simulator::Stop(ns3::Seconds(duration));
    
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Running simulation for " + std::to_string(duration) + " seconds");
    
    // Run simulation
    ns3::Simulator::Run();
    
    // Close trace file
    if (g_traceFile.is_open()) {
        g_traceFile.close();
    }
    
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Simulation execution completed");
    
    if (config_.getEnableAnimation()) {
        util::Logger::getInstance().info("SimulationRunner", 
                                        "Animation file generated: " + animationFilePath_);
    }
}

void SimulationRunner::cleanup() {
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Cleaning up simulation resources");
    
    // Finalize animation if it was enabled
    if (config_.getEnableAnimation() && animationManager_) {
        try {
            animationManager_->finalize();
            util::Logger::getInstance().info("SimulationRunner", 
                                            "Animation finalized");
        } catch (const std::exception& e) {
            // Log error but continue cleanup
            util::Logger::getInstance().warning("SimulationRunner", 
                                               "Error during animation finalization: " + std::string(e.what()));
        }
    }
    
    // Destroy all simulation objects
    ns3::Simulator::Destroy();
    
    util::Logger::getInstance().info("SimulationRunner", 
                                    "Cleanup completed");
}

} // namespace sim
} // namespace thz

bool SimulationRunner::isNetAnimInstalled() {
    return AnimationManager::isNetAnimInstalled();
}

std::string SimulationRunner::getNetAnimInstallInstructions() {
    return AnimationManager::getInstallInstructions();
}
