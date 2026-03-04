#include "animation_manager.h"
#include "thz/exceptions.h"
#include "thz/logger.h"
#include "ns3/animation-interface.h"
#include <cstdlib>
#include <sstream>

namespace thz {
namespace sim {

AnimationManager::AnimationManager(const config::SimulationConfig& config)
    : config_(config),
      animationInterface_(nullptr),
      outputPath_(""),
      enabled_(config.getEnableAnimation()),
      initialized_(false) {
}

AnimationManager::~AnimationManager() {
    if (initialized_ && animationInterface_) {
        finalize();
    }
}

void AnimationManager::initialize(const std::string& outputPath) {
    if (!enabled_) {
        util::Logger::getInstance().log(util::LogLevel::INFO, 
            "AnimationManager", "Animation is disabled, skipping initialization");
        return;
    }
    
    try {
        outputPath_ = outputPath;
        animationInterface_ = ns3::CreateObject<ns3::AnimationInterface>(outputPath);
        initialized_ = true;
        
        util::Logger::getInstance().log(util::LogLevel::INFO, 
            "AnimationManager", "NetAnim animation initialized: " + outputPath);
    } catch (const std::exception& e) {
        util::Logger::getInstance().log(util::LogLevel::ERROR, 
            "AnimationManager", "Failed to initialize animation: " + std::string(e.what()));
        throw util::SimulationError("Failed to initialize NetAnim animation: " + std::string(e.what()));
    }
}

void AnimationManager::finalize() {
    if (!enabled_ || !initialized_) {
        return;
    }
    
    try {
        // AnimationInterface automatically finalizes on destruction
        animationInterface_ = nullptr;
        initialized_ = false;
        
        util::Logger::getInstance().log(util::LogLevel::INFO, 
            "AnimationManager", "NetAnim animation finalized: " + outputPath_);
    } catch (const std::exception& e) {
        util::Logger::getInstance().log(util::LogLevel::WARNING, 
            "AnimationManager", "Error during animation finalization: " + std::string(e.what()));
    }
}

void AnimationManager::configureNodes(ns3::NodeContainer& servers, ns3::NodeContainer& clients) {
    if (!enabled_ || !initialized_) {
        return;
    }
    
    try {
        applyProtocolColors(servers, clients);
        applyNodeLabels(servers, clients);
        
        util::Logger::getInstance().log(util::LogLevel::INFO, 
            "AnimationManager", "Node configuration applied for animation");
    } catch (const std::exception& e) {
        util::Logger::getInstance().log(util::LogLevel::WARNING, 
            "AnimationManager", "Error configuring nodes: " + std::string(e.what()));
    }
}

void AnimationManager::setNodeDescription(uint32_t nodeId, const std::string& description) {
    if (!enabled_ || !initialized_ || !animationInterface_) {
        return;
    }
    
    try {
        animationInterface_->UpdateNodeDescription(nodeId, description);
    } catch (const std::exception& e) {
        util::Logger::getInstance().log(util::LogLevel::WARNING, 
            "AnimationManager", "Error setting node description: " + std::string(e.what()));
    }
}

void AnimationManager::setNodeColor(uint32_t nodeId, uint8_t r, uint8_t g, uint8_t b) {
    if (!enabled_ || !initialized_ || !animationInterface_) {
        return;
    }
    
    try {
        animationInterface_->UpdateNodeColor(nodeId, r, g, b);
    } catch (const std::exception& e) {
        util::Logger::getInstance().log(util::LogLevel::WARNING, 
            "AnimationManager", "Error setting node color: " + std::string(e.what()));
    }
}

void AnimationManager::enablePacketMetadata() {
    if (!enabled_ || !initialized_ || !animationInterface_) {
        return;
    }
    
    try {
        animationInterface_->EnablePacketMetadata(true);
        
        util::Logger::getInstance().log(util::LogLevel::INFO, 
            "AnimationManager", "Packet metadata enabled for animation");
    } catch (const std::exception& e) {
        util::Logger::getInstance().log(util::LogLevel::WARNING, 
            "AnimationManager", "Error enabling packet metadata: " + std::string(e.what()));
    }
}

void AnimationManager::setUpdateInterval(double interval) {
    if (!enabled_ || !initialized_ || !animationInterface_) {
        return;
    }
    
    try {
        // Note: ns-3 AnimationInterface doesn't have a direct setUpdateInterval method
        // The update interval is controlled by the simulation time step
        // This method is provided for API completeness and future extensibility
        
        util::Logger::getInstance().log(util::LogLevel::DEBUG, 
            "AnimationManager", "Animation update interval set to " + std::to_string(interval) + " seconds");
    } catch (const std::exception& e) {
        util::Logger::getInstance().log(util::LogLevel::WARNING, 
            "AnimationManager", "Error setting update interval: " + std::string(e.what()));
    }
}

bool AnimationManager::isNetAnimInstalled() {
    // Check if netanim command is available in PATH
    int result = std::system("which netanim > /dev/null 2>&1");
    return (result == 0);
}

std::string AnimationManager::getInstallInstructions() {
    return "sudo apt-get install netanim";
}

bool AnimationManager::launchViewer(const std::string& animationFile) {
    if (!isNetAnimInstalled()) {
        return false;
    }
    
    try {
        // Launch netanim in background
        std::string command = "netanim " + animationFile + " > /dev/null 2>&1 &";
        int result = std::system(command.c_str());
        return (result == 0);
    } catch (const std::exception& e) {
        util::Logger::getInstance().log(util::LogLevel::WARNING, 
            "AnimationManager", "Error launching NetAnim viewer: " + std::string(e.what()));
        return false;
    }
}

void AnimationManager::applyProtocolColors(ns3::NodeContainer& servers, ns3::NodeContainer& clients) {
    if (!enabled_ || !initialized_ || !animationInterface_) {
        return;
    }
    
    uint8_t r = 0, g = 0, b = 0;
    
    // Determine color based on protocol
    switch (config_.getProtocol()) {
        case MACProtocol::CSMA:
            // Blue for CSMA
            r = 0; g = 100; b = 255;
            break;
        case MACProtocol::ADAPT_1:
            // Green for ADAPT-1
            r = 0; g = 255; b = 100;
            break;
        case MACProtocol::CSMA_CA:
            // Orange for CSMA/CA
            r = 255; g = 165; b = 0;
            break;
        case MACProtocol::ADAPT_3:
            // Purple for ADAPT-3
            r = 200; g = 0; b = 255;
            break;
    }
    
    // Apply color to all server nodes
    for (uint32_t i = 0; i < servers.GetN(); ++i) {
        uint32_t nodeId = servers.Get(i)->GetId();
        setNodeColor(nodeId, r, g, b);
    }
    
    // Apply color to all client nodes
    for (uint32_t i = 0; i < clients.GetN(); ++i) {
        uint32_t nodeId = clients.Get(i)->GetId();
        setNodeColor(nodeId, r, g, b);
    }
}

void AnimationManager::applyNodeLabels(ns3::NodeContainer& servers, ns3::NodeContainer& clients) {
    if (!enabled_ || !initialized_ || !animationInterface_) {
        return;
    }
    
    // Build description string
    std::ostringstream desc;
    desc << "Protocol: " << toString(config_.getProtocol()) << "\\n"
         << "Modulation: " << toString(config_.getModulation()) << "\\n"
         << "Packet Size: " << config_.getPacketSize() << " bytes";
    
    std::string description = desc.str();
    
    // Apply description to all server nodes
    for (uint32_t i = 0; i < servers.GetN(); ++i) {
        uint32_t nodeId = servers.Get(i)->GetId();
        std::ostringstream serverDesc;
        serverDesc << "Server " << i << "\\n" << description;
        setNodeDescription(nodeId, serverDesc.str());
    }
    
    // Apply description to all client nodes
    for (uint32_t i = 0; i < clients.GetN(); ++i) {
        uint32_t nodeId = clients.Get(i)->GetId();
        std::ostringstream clientDesc;
        clientDesc << "Client " << i << "\\n" << description;
        setNodeDescription(nodeId, clientDesc.str());
    }
}

} // namespace sim
} // namespace thz
