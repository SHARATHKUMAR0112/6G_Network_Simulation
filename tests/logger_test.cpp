#include <gtest/gtest.h>
#include "thz/logger.h"
#include <fstream>
#include <filesystem>
#include <thread>
#include <vector>

using namespace thz::util;

class LoggerTest : public ::testing::Test {
protected:
    void SetUp() override {
        testLogFile_ = "test_log.txt";
        // Clean up any existing test log files
        cleanupTestFiles();
    }
    
    void TearDown() override {
        Logger::getInstance().close();
        cleanupTestFiles();
    }
    
    void cleanupTestFiles() {
        try {
            if (std::filesystem::exists(testLogFile_)) {
                std::filesystem::remove(testLogFile_);
            }
        } catch (const std::exception& e) {
            // Ignore cleanup errors
        }
    }
    
    std::string readLogFile() {
        std::ifstream file(testLogFile_);
        if (!file.is_open()) {
            return "";
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    
    size_t countLines(const std::string& content) {
        size_t count = 0;
        for (char c : content) {
            if (c == '\n') {
                count++;
            }
        }
        return count;
    }
    
    std::string testLogFile_;
};

TEST_F(LoggerTest, InitializeLogger) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_);
    
    EXPECT_TRUE(std::filesystem::exists(testLogFile_));
}

TEST_F(LoggerTest, LogInfoMessage) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_);
    
    logger.info("TestComponent", "Test info message");
    logger.flush();
    
    std::string content = readLogFile();
    EXPECT_NE(content.find("[INFO]"), std::string::npos);
    EXPECT_NE(content.find("[TestComponent]"), std::string::npos);
    EXPECT_NE(content.find("Test info message"), std::string::npos);
}

TEST_F(LoggerTest, LogMultipleLevels) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_);
    logger.setLogLevel(LogLevel::DEBUG);
    
    logger.debug("Component", "Debug message");
    logger.info("Component", "Info message");
    logger.warning("Component", "Warning message");
    logger.error("Component", "Error message");
    logger.flush();
    
    std::string content = readLogFile();
    EXPECT_NE(content.find("[DEBUG]"), std::string::npos);
    EXPECT_NE(content.find("[INFO]"), std::string::npos);
    EXPECT_NE(content.find("[WARNING]"), std::string::npos);
    EXPECT_NE(content.find("[ERROR]"), std::string::npos);
}

TEST_F(LoggerTest, LogLevelFiltering) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_);
    logger.setLogLevel(LogLevel::WARNING);
    
    logger.debug("Component", "Debug message");
    logger.info("Component", "Info message");
    logger.warning("Component", "Warning message");
    logger.error("Component", "Error message");
    logger.flush();
    
    std::string content = readLogFile();
    // Should not contain DEBUG or INFO (except from initialization)
    size_t debugPos = content.find("Debug message");
    size_t infoPos = content.find("Info message");
    EXPECT_EQ(debugPos, std::string::npos);
    EXPECT_EQ(infoPos, std::string::npos);
    EXPECT_NE(content.find("[WARNING]"), std::string::npos);
    EXPECT_NE(content.find("[ERROR]"), std::string::npos);
}

TEST_F(LoggerTest, TimestampPresent) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_);
    
    logger.info("Component", "Test message");
    logger.flush();
    
    std::string content = readLogFile();
    // Check for timestamp format (YYYY-MM-DD HH:MM:SS.mmm)
    EXPECT_TRUE(content.find("-") != std::string::npos);
    EXPECT_TRUE(content.find(":") != std::string::npos);
}

TEST_F(LoggerTest, ComponentNamePresent) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_);
    
    logger.info("MyComponent", "Test message");
    logger.flush();
    logger.close();
    
    std::string content = readLogFile();
    EXPECT_NE(content.find("MyComponent"), std::string::npos);
}

TEST_F(LoggerTest, ThreadSafety) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_);
    
    const int numThreads = 10;
    const int messagesPerThread = 100;
    
    std::vector<std::thread> threads;
    for (int i = 0; i < numThreads; ++i) {
        threads.emplace_back([&logger, i, messagesPerThread]() {
            for (int j = 0; j < messagesPerThread; ++j) {
                logger.info("Thread" + std::to_string(i), 
                           "Message " + std::to_string(j));
            }
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
    
    logger.flush();
    logger.close();
    
    std::string content = readLogFile();
    size_t lineCount = countLines(content);
    
    // Should have at least numThreads * messagesPerThread messages
    // (initialization message adds 1, but we're checking >= so it's fine)
    EXPECT_GE(lineCount, numThreads * messagesPerThread);
}

TEST_F(LoggerTest, LogRotation) {
    Logger& logger = Logger::getInstance();
    // Set small max file size for testing (1 KB)
    logger.initialize(testLogFile_, 1024);
    
    // Write enough messages to trigger rotation
    for (int i = 0; i < 100; ++i) {
        logger.info("Component", "This is a test message that will fill up the log file");
    }
    logger.flush();
    logger.close();
    
    // After rotation, the current log file should exist and be smaller than max size
    EXPECT_TRUE(std::filesystem::exists(testLogFile_));
    size_t fileSize = std::filesystem::file_size(testLogFile_);
    EXPECT_LT(fileSize, 10000); // Should be much smaller after rotation
}

TEST_F(LoggerTest, VerboseModeDisabled) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_, 10 * 1024 * 1024, false);
    
    // Capture cout
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    logger.info("Component", "Test message for verbose");
    logger.flush();
    logger.close();
    
    std::cout.rdbuf(old);
    
    // Console should be empty (no "Test message for verbose")
    EXPECT_EQ(buffer.str().find("Test message for verbose"), std::string::npos);
    
    // But file should have the message
    std::string content = readLogFile();
    EXPECT_NE(content.find("Test message for verbose"), std::string::npos);
}

TEST_F(LoggerTest, VerboseModeEnabled) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_, 10 * 1024 * 1024, true);
    
    // Capture cout
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    logger.info("Component", "Verbose test message");
    logger.flush();
    logger.close();
    
    std::cout.rdbuf(old);
    
    // Console should have the message
    EXPECT_NE(buffer.str().find("Verbose test message"), std::string::npos);
    
    // File should also have the message
    std::string content = readLogFile();
    EXPECT_NE(content.find("Verbose test message"), std::string::npos);
}

TEST_F(LoggerTest, MultipleComponents) {
    Logger& logger = Logger::getInstance();
    logger.initialize(testLogFile_);
    
    logger.info("ComponentA", "Message from A");
    logger.info("ComponentB", "Message from B");
    logger.info("ComponentC", "Message from C");
    logger.flush();
    logger.close();
    
    std::string content = readLogFile();
    EXPECT_NE(content.find("ComponentA"), std::string::npos);
    EXPECT_NE(content.find("ComponentB"), std::string::npos);
    EXPECT_NE(content.find("ComponentC"), std::string::npos);
}
