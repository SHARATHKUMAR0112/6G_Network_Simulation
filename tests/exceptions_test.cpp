#include <gtest/gtest.h>
#include "thz/exceptions.h"

using namespace thz::util;

TEST(ExceptionsTest, THzExceptionBasic) {
    try {
        throw THzException("Test error message");
    } catch (const THzException& e) {
        EXPECT_STREQ(e.what(), "Test error message");
    } catch (...) {
        FAIL() << "Wrong exception type caught";
    }
}

TEST(ExceptionsTest, ConfigurationErrorWithParamName) {
    try {
        throw ConfigurationError("node_count", "Value must be between 1 and 100");
    } catch (const ConfigurationError& e) {
        EXPECT_EQ(e.getParameterName(), "node_count");
        std::string msg = e.what();
        EXPECT_NE(msg.find("node_count"), std::string::npos);
        EXPECT_NE(msg.find("Value must be between 1 and 100"), std::string::npos);
    } catch (...) {
        FAIL() << "Wrong exception type caught";
    }
}

TEST(ExceptionsTest, ConfigurationErrorInheritance) {
    try {
        throw ConfigurationError("packet_size", "Invalid size");
    } catch (const THzException& e) {
        // Should be catchable as base class
        EXPECT_TRUE(true);
    } catch (...) {
        FAIL() << "Should be catchable as THzException";
    }
}

TEST(ExceptionsTest, SimulationErrorBasic) {
    try {
        throw SimulationError("Simulation failed to initialize");
    } catch (const SimulationError& e) {
        std::string msg = e.what();
        EXPECT_NE(msg.find("Simulation error"), std::string::npos);
        EXPECT_NE(msg.find("failed to initialize"), std::string::npos);
    } catch (...) {
        FAIL() << "Wrong exception type caught";
    }
}

TEST(ExceptionsTest, IOErrorWithFilePath) {
    try {
        throw IOError("/path/to/config.json", "File not found");
    } catch (const IOError& e) {
        EXPECT_EQ(e.getFilePath(), "/path/to/config.json");
        std::string msg = e.what();
        EXPECT_NE(msg.find("/path/to/config.json"), std::string::npos);
        EXPECT_NE(msg.find("File not found"), std::string::npos);
    } catch (...) {
        FAIL() << "Wrong exception type caught";
    }
}

TEST(ExceptionsTest, ParseErrorWithLineNumber) {
    try {
        throw ParseError("trace.txt", 42, "Invalid format");
    } catch (const ParseError& e) {
        EXPECT_EQ(e.getFilePath(), "trace.txt");
        EXPECT_EQ(e.getLineNumber(), 42);
        std::string msg = e.what();
        EXPECT_NE(msg.find("trace.txt"), std::string::npos);
        EXPECT_NE(msg.find("42"), std::string::npos);
        EXPECT_NE(msg.find("Invalid format"), std::string::npos);
    } catch (...) {
        FAIL() << "Wrong exception type caught";
    }
}

TEST(ExceptionsTest, ExceptionHierarchy) {
    // Test that all custom exceptions inherit from THzException
    EXPECT_TRUE((std::is_base_of<THzException, ConfigurationError>::value));
    EXPECT_TRUE((std::is_base_of<THzException, SimulationError>::value));
    EXPECT_TRUE((std::is_base_of<THzException, IOError>::value));
    EXPECT_TRUE((std::is_base_of<THzException, ParseError>::value));
    
    // Test that THzException inherits from std::runtime_error
    EXPECT_TRUE((std::is_base_of<std::runtime_error, THzException>::value));
}
