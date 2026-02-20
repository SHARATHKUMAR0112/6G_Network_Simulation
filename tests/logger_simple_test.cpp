#include <gtest/gtest.h>
#include "thz/logger.h"
#include <fstream>
#include <filesystem>

using namespace thz::util;

TEST(LoggerSimpleTest, BasicLogging) {
    std::string testFile = "simple_test.log";
    
    // Clean up
    if (std::filesystem::exists(testFile)) {
        std::filesystem::remove(testFile);
    }
    
    Logger& logger = Logger::getInstance();
    logger.initialize(testFile);
    logger.info("Test", "Hello");
    logger.flush();
    logger.close();
    
    // Check file exists
    EXPECT_TRUE(std::filesystem::exists(testFile));
    
    // Read content
    std::ifstream file(testFile);
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    
    EXPECT_NE(content.find("Hello"), std::string::npos);
    
    // Clean up
    std::filesystem::remove(testFile);
}

TEST(LoggerSimpleTest, LogLevels) {
    std::string testFile = "levels_test.log";
    
    // Clean up
    if (std::filesystem::exists(testFile)) {
        std::filesystem::remove(testFile);
    }
    
    Logger& logger = Logger::getInstance();
    logger.initialize(testFile);
    logger.setLogLevel(LogLevel::DEBUG);
    
    logger.debug("Test", "Debug msg");
    logger.info("Test", "Info msg");
    logger.warning("Test", "Warning msg");
    logger.error("Test", "Error msg");
    
    logger.flush();
    logger.close();
    
    // Read content
    std::ifstream file(testFile);
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    
    EXPECT_NE(content.find("[DEBUG]"), std::string::npos);
    EXPECT_NE(content.find("[INFO]"), std::string::npos);
    EXPECT_NE(content.find("[WARNING]"), std::string::npos);
    EXPECT_NE(content.find("[ERROR]"), std::string::npos);
    
    // Clean up
    std::filesystem::remove(testFile);
}
