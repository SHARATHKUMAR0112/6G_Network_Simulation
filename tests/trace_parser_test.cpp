#include <gtest/gtest.h>
#include "thz/types.h"
#include "thz/exceptions.h"
#include "thz/logger.h"
#include "../src/metrics/trace_parser.h"
#include <fstream>
#include <filesystem>

using namespace thz;
using namespace thz::metrics;
using namespace thz::util;

class TraceParserTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize logger for tests
        Logger::getInstance().initialize("trace_parser_test.log", 10 * 1024 * 1024, false);
        
        // Create test directory
        testDir_ = "test_traces";
        std::filesystem::create_directories(testDir_);
    }
    
    void TearDown() override {
        // Clean up test files
        if (std::filesystem::exists(testDir_)) {
            std::filesystem::remove_all(testDir_);
        }
        
        // Clean up log file
        Logger::getInstance().close();
        if (std::filesystem::exists("trace_parser_test.log")) {
            std::filesystem::remove("trace_parser_test.log");
        }
    }
    
    // Helper function to create a test trace file
    void createTraceFile(const std::string& filename, const std::vector<std::string>& lines) {
        std::string filepath = testDir_ + "/" + filename;
        std::ofstream file(filepath);
        for (const auto& line : lines) {
            file << line << "\n";
        }
        file.close();
    }
    
    std::string testDir_;
};

// Test: Parse valid trace file with multiple entries
TEST_F(TraceParserTest, ParseValidTraceFile) {
    // Create a valid trace file
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0",
        "2 512 200.3 1 0",
        "1 1024 180.7 0 1",
        "3 2048 120.1 1 0"
    };
    createTraceFile("valid_trace.txt", lines);
    
    // Parse the file
    std::string filepath = testDir_ + "/valid_trace.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    // Verify the number of entries
    ASSERT_EQ(entries.size(), 4);
    
    // Verify first entry
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[0].packetSize, 1024);
    EXPECT_DOUBLE_EQ(entries[0].packetDelay, 150.5);
    EXPECT_TRUE(entries[0].success);
    EXPECT_FALSE(entries[0].discard);
    
    // Verify second entry
    EXPECT_EQ(entries[1].clientId, 2);
    EXPECT_EQ(entries[1].packetSize, 512);
    EXPECT_DOUBLE_EQ(entries[1].packetDelay, 200.3);
    EXPECT_TRUE(entries[1].success);
    EXPECT_FALSE(entries[1].discard);
    
    // Verify third entry
    EXPECT_EQ(entries[2].clientId, 1);
    EXPECT_EQ(entries[2].packetSize, 1024);
    EXPECT_DOUBLE_EQ(entries[2].packetDelay, 180.7);
    EXPECT_FALSE(entries[2].success);
    EXPECT_TRUE(entries[2].discard);
    
    // Verify fourth entry
    EXPECT_EQ(entries[3].clientId, 3);
    EXPECT_EQ(entries[3].packetSize, 2048);
    EXPECT_DOUBLE_EQ(entries[3].packetDelay, 120.1);
    EXPECT_TRUE(entries[3].success);
    EXPECT_FALSE(entries[3].discard);
}

// Test: Parse trace file with exactly 5 space-delimited fields
TEST_F(TraceParserTest, ParseExactlyFiveFields) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0"
    };
    createTraceFile("five_fields.txt", lines);
    
    std::string filepath = testDir_ + "/five_fields.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    ASSERT_EQ(entries.size(), 1);
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[0].packetSize, 1024);
    EXPECT_DOUBLE_EQ(entries[0].packetDelay, 150.5);
    EXPECT_TRUE(entries[0].success);
    EXPECT_FALSE(entries[0].discard);
}

// Test: Handle malformed lines (too few fields)
TEST_F(TraceParserTest, HandleMalformedLinesTooFewFields) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0",  // Valid
        "2 512 200.3",       // Malformed: only 3 fields
        "3 2048 120.1 1 0"   // Valid
    };
    createTraceFile("malformed_few.txt", lines);
    
    std::string filepath = testDir_ + "/malformed_few.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    // Should skip the malformed line and parse only valid ones
    ASSERT_EQ(entries.size(), 2);
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[1].clientId, 3);
}

// Test: Handle malformed lines (too many fields)
TEST_F(TraceParserTest, HandleMalformedLinesTooManyFields) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0",        // Valid
        "2 512 200.3 1 0 extra",   // Malformed: 6 fields
        "3 2048 120.1 1 0"         // Valid
    };
    createTraceFile("malformed_many.txt", lines);
    
    std::string filepath = testDir_ + "/malformed_many.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    // Should skip the malformed line
    ASSERT_EQ(entries.size(), 2);
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[1].clientId, 3);
}

// Test: Handle malformed lines (invalid types)
TEST_F(TraceParserTest, HandleMalformedLinesInvalidTypes) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0",      // Valid
        "abc 512 200.3 1 0",     // Malformed: non-integer client_id
        "2 xyz 200.3 1 0",       // Malformed: non-integer packet_size
        "3 2048 abc 1 0",        // Malformed: non-double packet_delay
        "4 1024 150.5 1 0"       // Valid
    };
    createTraceFile("malformed_types.txt", lines);
    
    std::string filepath = testDir_ + "/malformed_types.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    // Should skip all malformed lines
    ASSERT_EQ(entries.size(), 2);
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[1].clientId, 4);
}

// Test: Handle malformed lines (invalid boolean values)
TEST_F(TraceParserTest, HandleMalformedLinesInvalidBooleans) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0",      // Valid
        "2 512 200.3 2 0",       // Malformed: success not 0 or 1
        "3 2048 120.1 1 5",      // Malformed: discard not 0 or 1
        "4 1024 150.5 1 0"       // Valid
    };
    createTraceFile("malformed_bools.txt", lines);
    
    std::string filepath = testDir_ + "/malformed_bools.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    // Should skip malformed lines
    ASSERT_EQ(entries.size(), 2);
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[1].clientId, 4);
}

// Test: Handle empty lines
TEST_F(TraceParserTest, HandleEmptyLines) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0",
        "",                      // Empty line
        "2 512 200.3 1 0",
        "   ",                   // Whitespace only
        "3 2048 120.1 1 0"
    };
    createTraceFile("empty_lines.txt", lines);
    
    std::string filepath = testDir_ + "/empty_lines.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    // Should skip empty lines
    ASSERT_EQ(entries.size(), 3);
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[1].clientId, 2);
    EXPECT_EQ(entries[2].clientId, 3);
}

// Test: Throw ParseError for empty file
TEST_F(TraceParserTest, ThrowParseErrorForEmptyFile) {
    // Create an empty file
    createTraceFile("empty.txt", {});
    
    std::string filepath = testDir_ + "/empty.txt";
    
    // Should throw ParseError
    EXPECT_THROW({
        try {
            TraceParser::parseTraceFile(filepath);
        } catch (const ParseError& e) {
            // Verify error message contains filepath
            std::string msg = e.what();
            EXPECT_NE(msg.find(filepath), std::string::npos);
            EXPECT_NE(msg.find("empty"), std::string::npos);
            throw;
        }
    }, ParseError);
}

// Test: Throw ParseError for file with only empty lines
TEST_F(TraceParserTest, ThrowParseErrorForOnlyEmptyLines) {
    std::vector<std::string> lines = {
        "",
        "   ",
        "\t",
        ""
    };
    createTraceFile("only_empty.txt", lines);
    
    std::string filepath = testDir_ + "/only_empty.txt";
    
    // Should throw ParseError
    EXPECT_THROW({
        try {
            TraceParser::parseTraceFile(filepath);
        } catch (const ParseError& e) {
            std::string msg = e.what();
            EXPECT_NE(msg.find(filepath), std::string::npos);
            throw;
        }
    }, ParseError);
}

// Test: Throw IOError for missing file
TEST_F(TraceParserTest, ThrowIOErrorForMissingFile) {
    std::string filepath = testDir_ + "/nonexistent.txt";
    
    // Should throw IOError
    EXPECT_THROW({
        try {
            TraceParser::parseTraceFile(filepath);
        } catch (const IOError& e) {
            // Verify error message contains filepath
            std::string msg = e.what();
            EXPECT_NE(msg.find(filepath), std::string::npos);
            EXPECT_EQ(e.getFilePath(), filepath);
            throw;
        }
    }, IOError);
}

// Test: Parse file with single entry
TEST_F(TraceParserTest, ParseSingleEntry) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0"
    };
    createTraceFile("single.txt", lines);
    
    std::string filepath = testDir_ + "/single.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    ASSERT_EQ(entries.size(), 1);
    EXPECT_EQ(entries[0].clientId, 1);
}

// Test: Parse file with large packet delay values
TEST_F(TraceParserTest, ParseLargePacketDelay) {
    std::vector<std::string> lines = {
        "1 1024 999999.999 1 0"
    };
    createTraceFile("large_delay.txt", lines);
    
    std::string filepath = testDir_ + "/large_delay.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    ASSERT_EQ(entries.size(), 1);
    EXPECT_DOUBLE_EQ(entries[0].packetDelay, 999999.999);
}

// Test: Parse file with zero values
TEST_F(TraceParserTest, ParseZeroValues) {
    std::vector<std::string> lines = {
        "0 0 0.0 0 0"
    };
    createTraceFile("zeros.txt", lines);
    
    std::string filepath = testDir_ + "/zeros.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    ASSERT_EQ(entries.size(), 1);
    EXPECT_EQ(entries[0].clientId, 0);
    EXPECT_EQ(entries[0].packetSize, 0);
    EXPECT_DOUBLE_EQ(entries[0].packetDelay, 0.0);
    EXPECT_FALSE(entries[0].success);
    EXPECT_FALSE(entries[0].discard);
}

// Test: Reject negative packet size
TEST_F(TraceParserTest, RejectNegativePacketSize) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0",      // Valid
        "2 -512 200.3 1 0",      // Invalid: negative packet size
        "3 2048 120.1 1 0"       // Valid
    };
    createTraceFile("negative_size.txt", lines);
    
    std::string filepath = testDir_ + "/negative_size.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    // Should skip the line with negative packet size
    ASSERT_EQ(entries.size(), 2);
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[1].clientId, 3);
}

// Test: Reject negative packet delay
TEST_F(TraceParserTest, RejectNegativePacketDelay) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0",      // Valid
        "2 512 -200.3 1 0",      // Invalid: negative packet delay
        "3 2048 120.1 1 0"       // Valid
    };
    createTraceFile("negative_delay.txt", lines);
    
    std::string filepath = testDir_ + "/negative_delay.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    // Should skip the line with negative packet delay
    ASSERT_EQ(entries.size(), 2);
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[1].clientId, 3);
}

// Test: Parse file with mixed valid and invalid lines
TEST_F(TraceParserTest, ParseMixedValidInvalid) {
    std::vector<std::string> lines = {
        "1 1024 150.5 1 0",      // Valid
        "invalid line",          // Invalid
        "2 512 200.3 1 0",       // Valid
        "",                      // Empty
        "3 2048 120.1 1 0",      // Valid
        "4 abc 100.0 1 0",       // Invalid
        "5 1024 180.5 1 0"       // Valid
    };
    createTraceFile("mixed.txt", lines);
    
    std::string filepath = testDir_ + "/mixed.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    // Should parse only valid lines
    ASSERT_EQ(entries.size(), 4);
    EXPECT_EQ(entries[0].clientId, 1);
    EXPECT_EQ(entries[1].clientId, 2);
    EXPECT_EQ(entries[2].clientId, 3);
    EXPECT_EQ(entries[3].clientId, 5);
}

// Test: Verify correct type extraction
TEST_F(TraceParserTest, VerifyCorrectTypeExtraction) {
    std::vector<std::string> lines = {
        "42 2048 12345.6789 1 0"
    };
    createTraceFile("types.txt", lines);
    
    std::string filepath = testDir_ + "/types.txt";
    auto entries = TraceParser::parseTraceFile(filepath);
    
    ASSERT_EQ(entries.size(), 1);
    
    // Verify types
    EXPECT_EQ(typeid(entries[0].clientId), typeid(int));
    EXPECT_EQ(typeid(entries[0].packetSize), typeid(int));
    EXPECT_EQ(typeid(entries[0].packetDelay), typeid(double));
    EXPECT_EQ(typeid(entries[0].success), typeid(bool));
    EXPECT_EQ(typeid(entries[0].discard), typeid(bool));
    
    // Verify values
    EXPECT_EQ(entries[0].clientId, 42);
    EXPECT_EQ(entries[0].packetSize, 2048);
    EXPECT_DOUBLE_EQ(entries[0].packetDelay, 12345.6789);
    EXPECT_TRUE(entries[0].success);
    EXPECT_FALSE(entries[0].discard);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
