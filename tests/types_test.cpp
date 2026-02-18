#include <gtest/gtest.h>
#include "thz/types.h"
#include <stdexcept>

using namespace thz;

// MACProtocol Tests
TEST(MACProtocolTest, ToStringConversion) {
    EXPECT_EQ(toString(MACProtocol::CSMA), "CSMA");
    EXPECT_EQ(toString(MACProtocol::ADAPT_1), "ADAPT_1");
    EXPECT_EQ(toString(MACProtocol::CSMA_CA), "CSMA_CA");
    EXPECT_EQ(toString(MACProtocol::ADAPT_3), "ADAPT_3");
}

TEST(MACProtocolTest, FromStringConversion) {
    EXPECT_EQ(macProtocolFromString("CSMA"), MACProtocol::CSMA);
    EXPECT_EQ(macProtocolFromString("csma"), MACProtocol::CSMA);
    EXPECT_EQ(macProtocolFromString("ADAPT_1"), MACProtocol::ADAPT_1);
    EXPECT_EQ(macProtocolFromString("ADAPT-1"), MACProtocol::ADAPT_1);
    EXPECT_EQ(macProtocolFromString("adapt1"), MACProtocol::ADAPT_1);
    EXPECT_EQ(macProtocolFromString("CSMA_CA"), MACProtocol::CSMA_CA);
    EXPECT_EQ(macProtocolFromString("CSMA/CA"), MACProtocol::CSMA_CA);
    EXPECT_EQ(macProtocolFromString("csmaca"), MACProtocol::CSMA_CA);
    EXPECT_EQ(macProtocolFromString("ADAPT_3"), MACProtocol::ADAPT_3);
    EXPECT_EQ(macProtocolFromString("ADAPT-3"), MACProtocol::ADAPT_3);
    EXPECT_EQ(macProtocolFromString("adapt3"), MACProtocol::ADAPT_3);
}

TEST(MACProtocolTest, FromStringInvalid) {
    EXPECT_THROW(macProtocolFromString("INVALID"), std::invalid_argument);
    EXPECT_THROW(macProtocolFromString(""), std::invalid_argument);
    EXPECT_THROW(macProtocolFromString("TDMA"), std::invalid_argument);
}

TEST(MACProtocolTest, RoundTrip) {
    EXPECT_EQ(macProtocolFromString(toString(MACProtocol::CSMA)), MACProtocol::CSMA);
    EXPECT_EQ(macProtocolFromString(toString(MACProtocol::ADAPT_1)), MACProtocol::ADAPT_1);
    EXPECT_EQ(macProtocolFromString(toString(MACProtocol::CSMA_CA)), MACProtocol::CSMA_CA);
    EXPECT_EQ(macProtocolFromString(toString(MACProtocol::ADAPT_3)), MACProtocol::ADAPT_3);
}

// ModulationScheme Tests
TEST(ModulationSchemeTest, ToStringConversion) {
    EXPECT_EQ(toString(ModulationScheme::BPSK), "BPSK");
    EXPECT_EQ(toString(ModulationScheme::QPSK), "QPSK");
    EXPECT_EQ(toString(ModulationScheme::PSK_8), "PSK_8");
    EXPECT_EQ(toString(ModulationScheme::QAM_16), "QAM_16");
    EXPECT_EQ(toString(ModulationScheme::QAM_64), "QAM_64");
}

TEST(ModulationSchemeTest, FromStringConversion) {
    EXPECT_EQ(modulationSchemeFromString("BPSK"), ModulationScheme::BPSK);
    EXPECT_EQ(modulationSchemeFromString("bpsk"), ModulationScheme::BPSK);
    EXPECT_EQ(modulationSchemeFromString("QPSK"), ModulationScheme::QPSK);
    EXPECT_EQ(modulationSchemeFromString("qpsk"), ModulationScheme::QPSK);
    EXPECT_EQ(modulationSchemeFromString("PSK_8"), ModulationScheme::PSK_8);
    EXPECT_EQ(modulationSchemeFromString("PSK-8"), ModulationScheme::PSK_8);
    EXPECT_EQ(modulationSchemeFromString("8PSK"), ModulationScheme::PSK_8);
    EXPECT_EQ(modulationSchemeFromString("8-psk"), ModulationScheme::PSK_8);
    EXPECT_EQ(modulationSchemeFromString("QAM_16"), ModulationScheme::QAM_16);
    EXPECT_EQ(modulationSchemeFromString("QAM-16"), ModulationScheme::QAM_16);
    EXPECT_EQ(modulationSchemeFromString("16QAM"), ModulationScheme::QAM_16);
    EXPECT_EQ(modulationSchemeFromString("16-qam"), ModulationScheme::QAM_16);
    EXPECT_EQ(modulationSchemeFromString("QAM_64"), ModulationScheme::QAM_64);
    EXPECT_EQ(modulationSchemeFromString("QAM-64"), ModulationScheme::QAM_64);
    EXPECT_EQ(modulationSchemeFromString("64QAM"), ModulationScheme::QAM_64);
    EXPECT_EQ(modulationSchemeFromString("64-qam"), ModulationScheme::QAM_64);
}

TEST(ModulationSchemeTest, FromStringInvalid) {
    EXPECT_THROW(modulationSchemeFromString("INVALID"), std::invalid_argument);
    EXPECT_THROW(modulationSchemeFromString(""), std::invalid_argument);
    EXPECT_THROW(modulationSchemeFromString("QAM_128"), std::invalid_argument);
}

TEST(ModulationSchemeTest, RoundTrip) {
    EXPECT_EQ(modulationSchemeFromString(toString(ModulationScheme::BPSK)), ModulationScheme::BPSK);
    EXPECT_EQ(modulationSchemeFromString(toString(ModulationScheme::QPSK)), ModulationScheme::QPSK);
    EXPECT_EQ(modulationSchemeFromString(toString(ModulationScheme::PSK_8)), ModulationScheme::PSK_8);
    EXPECT_EQ(modulationSchemeFromString(toString(ModulationScheme::QAM_16)), ModulationScheme::QAM_16);
    EXPECT_EQ(modulationSchemeFromString(toString(ModulationScheme::QAM_64)), ModulationScheme::QAM_64);
}

// AntennaType Tests
TEST(AntennaTypeTest, ToStringConversion) {
    EXPECT_EQ(toString(AntennaType::DIRECTIONAL), "DIRECTIONAL");
    EXPECT_EQ(toString(AntennaType::OMNIDIRECTIONAL), "OMNIDIRECTIONAL");
}

TEST(AntennaTypeTest, FromStringConversion) {
    EXPECT_EQ(antennaTypeFromString("DIRECTIONAL"), AntennaType::DIRECTIONAL);
    EXPECT_EQ(antennaTypeFromString("directional"), AntennaType::DIRECTIONAL);
    EXPECT_EQ(antennaTypeFromString("OMNIDIRECTIONAL"), AntennaType::OMNIDIRECTIONAL);
    EXPECT_EQ(antennaTypeFromString("omnidirectional"), AntennaType::OMNIDIRECTIONAL);
}

TEST(AntennaTypeTest, FromStringInvalid) {
    EXPECT_THROW(antennaTypeFromString("INVALID"), std::invalid_argument);
    EXPECT_THROW(antennaTypeFromString(""), std::invalid_argument);
    EXPECT_THROW(antennaTypeFromString("BIDIRECTIONAL"), std::invalid_argument);
}

TEST(AntennaTypeTest, RoundTrip) {
    EXPECT_EQ(antennaTypeFromString(toString(AntennaType::DIRECTIONAL)), AntennaType::DIRECTIONAL);
    EXPECT_EQ(antennaTypeFromString(toString(AntennaType::OMNIDIRECTIONAL)), AntennaType::OMNIDIRECTIONAL);
}

// ExecutionStatus Tests
TEST(ExecutionStatusTest, ToStringConversion) {
    EXPECT_EQ(toString(ExecutionStatus::PENDING), "PENDING");
    EXPECT_EQ(toString(ExecutionStatus::RUNNING), "RUNNING");
    EXPECT_EQ(toString(ExecutionStatus::COMPLETED), "COMPLETED");
    EXPECT_EQ(toString(ExecutionStatus::FAILED), "FAILED");
    EXPECT_EQ(toString(ExecutionStatus::CACHED), "CACHED");
}

TEST(ExecutionStatusTest, FromStringConversion) {
    EXPECT_EQ(executionStatusFromString("PENDING"), ExecutionStatus::PENDING);
    EXPECT_EQ(executionStatusFromString("pending"), ExecutionStatus::PENDING);
    EXPECT_EQ(executionStatusFromString("RUNNING"), ExecutionStatus::RUNNING);
    EXPECT_EQ(executionStatusFromString("running"), ExecutionStatus::RUNNING);
    EXPECT_EQ(executionStatusFromString("COMPLETED"), ExecutionStatus::COMPLETED);
    EXPECT_EQ(executionStatusFromString("completed"), ExecutionStatus::COMPLETED);
    EXPECT_EQ(executionStatusFromString("FAILED"), ExecutionStatus::FAILED);
    EXPECT_EQ(executionStatusFromString("failed"), ExecutionStatus::FAILED);
    EXPECT_EQ(executionStatusFromString("CACHED"), ExecutionStatus::CACHED);
    EXPECT_EQ(executionStatusFromString("cached"), ExecutionStatus::CACHED);
}

TEST(ExecutionStatusTest, FromStringInvalid) {
    EXPECT_THROW(executionStatusFromString("INVALID"), std::invalid_argument);
    EXPECT_THROW(executionStatusFromString(""), std::invalid_argument);
    EXPECT_THROW(executionStatusFromString("QUEUED"), std::invalid_argument);
}

TEST(ExecutionStatusTest, RoundTrip) {
    EXPECT_EQ(executionStatusFromString(toString(ExecutionStatus::PENDING)), ExecutionStatus::PENDING);
    EXPECT_EQ(executionStatusFromString(toString(ExecutionStatus::RUNNING)), ExecutionStatus::RUNNING);
    EXPECT_EQ(executionStatusFromString(toString(ExecutionStatus::COMPLETED)), ExecutionStatus::COMPLETED);
    EXPECT_EQ(executionStatusFromString(toString(ExecutionStatus::FAILED)), ExecutionStatus::FAILED);
    EXPECT_EQ(executionStatusFromString(toString(ExecutionStatus::CACHED)), ExecutionStatus::CACHED);
}
