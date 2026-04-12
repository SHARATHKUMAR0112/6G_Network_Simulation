#ifndef THZ_ANIMATION_MANAGER_H
#define THZ_ANIMATION_MANAGER_H

#include "thz/config.h"
#include "ns3/node-container.h"
#include "ns3/animation-interface.h"
#include "ns3/ptr.h"
#include <string>
#include <memory>

namespace thz {
namespace sim {

/**
 * @brief AnimationManager class for managing NetAnim visualization output
 * 
 * Encapsulates all NetAnim functionality including initialization, node configuration,
 * packet metadata, and viewer utilities. NetAnim is the primary showcase mechanism
 * for simulation results, providing visual representation of network topology,
 * node mobility, and packet transmission dynamics.
 */
class AnimationManager {
public:
    /**
     * @brief Construct an AnimationManager with the given configuration
     * @param config Simulation configuration containing animation parameters
     */
    explicit AnimationManager(const config::SimulationConfig& config);
    
    /**
     * @brief Destructor
     */
    ~AnimationManager();
    
    /**
     * @brief Initialize NetAnim animation interface
     * 
     * Creates AnimationInterface object and configures output path.
     * Must be called before any other animation methods.
     * 
     * @param outputPath Path to NetAnim XML output file
     * @throws SimulationError if initialization fails
     */
    void initialize(const std::string& outputPath);
    
    /**
     * @brief Check if animation is enabled
     * @return true if animation is enabled, false otherwise
     */
    bool isEnabled() const { return enabled_; }
    
    /**
     * @brief Get the output file path for the animation
     * @return Path to NetAnim XML file
     */
    std::string getOutputFilePath() const { return outputPath_; }
    
    /**
     * @brief Finalize animation output
     * 
     * Closes the animation interface and ensures all data is written to file.
     * Should be called after simulation completes.
     */
    void finalize();
    
    /**
     * @brief Configure nodes for animation
     * 
     * Sets up node descriptions, colors, and labels for both server and client nodes.
     * Applies protocol-specific color coding and descriptive labels.
     * 
     * @param servers Server node container
     * @param clients Client node container
     */
    void configureNodes(ns3::NodeContainer& servers, ns3::NodeContainer& clients);
    
    /**
     * @brief Set description for a specific node
     * 
     * @param nodeId Node identifier
     * @param description Descriptive text to display for the node
     */
    void setNodeDescription(uint32_t nodeId, const std::string& description);
    
    /**
     * @brief Set color for a specific node
     * 
     * @param nodeId Node identifier
     * @param r Red component (0-255)
     * @param g Green component (0-255)
     * @param b Blue component (0-255)
     */
    void setNodeColor(uint32_t nodeId, uint8_t r, uint8_t g, uint8_t b);
    
    /**
     * @brief Enable packet metadata in animation
     * 
     * Configures packet metadata to show success/failure status.
     * Packets are color-coded: green for success, red for failure.
     */
    void enablePacketMetadata();
    
    /**
     * @brief Set animation update interval
     * 
     * @param interval Update interval in seconds (default: 0.01)
     */
    void setUpdateInterval(double interval);
    
    /**
     * @brief Check if NetAnim viewer is installed on the system
     * 
     * Checks for the presence of the 'netanim' command in the system PATH.
     * 
     * @return true if NetAnim viewer is installed, false otherwise
     */
    static bool isNetAnimInstalled();
    
    /**
     * @brief Get installation instructions for NetAnim
     * 
     * @return Installation command string for Ubuntu/Debian systems
     */
    static std::string getInstallInstructions();
    
    /**
     * @brief Launch NetAnim viewer with the specified animation file
     * 
     * Attempts to open the NetAnim viewer in the background with the given file.
     * 
     * @param animationFile Path to NetAnim XML file
     * @return true if launch successful, false otherwise
     */
    static bool launchViewer(const std::string& animationFile);
    
    /**
     * @brief Validate NetAnim animation file
     * 
     * Checks if the animation file exists, is readable, and is well-formed XML
     * with required NetAnim elements (topology, nodes, packets).
     * 
     * @param filepath Path to NetAnim XML file to validate
     * @return Validation result with descriptive error messages
     */
    struct ValidationResult {
        bool isValid;
        std::string errorMessage;
        
        ValidationResult(bool valid = true, const std::string& error = "")
            : isValid(valid), errorMessage(error) {}
    };
    
    static ValidationResult validateAnimationFile(const std::string& filepath);
    
private:
    config::SimulationConfig config_;
    ns3::Ptr<ns3::AnimationInterface> animationInterface_;
    std::string outputPath_;
    bool enabled_;
    bool initialized_;
    
    /**
     * @brief Apply protocol-specific colors to nodes
     * 
     * Color scheme:
     * - CSMA: Blue (0, 100, 255)
     * - ADAPT-1: Green (0, 255, 100)
     * - CSMA/CA: Orange (255, 165, 0)
     * - ADAPT-3: Purple (200, 0, 255)
     */
    void applyProtocolColors(ns3::NodeContainer& servers, ns3::NodeContainer& clients);
    
    /**
     * @brief Apply descriptive labels to nodes
     * 
     * Labels include:
     * - Protocol type
     * - Modulation scheme
     * - Packet size
     */
    void applyNodeLabels(ns3::NodeContainer& servers, ns3::NodeContainer& clients);
};

} // namespace sim
} // namespace thz

#endif // THZ_ANIMATION_MANAGER_H
