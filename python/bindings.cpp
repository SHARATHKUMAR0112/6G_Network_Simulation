#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "thz/config.h"
#include "thz/exec.h"
#include "thz/types.h"
#include "src/metrics/metrics_calculator.h"

namespace py = pybind11;

PYBIND11_MODULE(thz_sim, m) {
    m.doc() = "Python bindings for 6G THz Network Simulation System";

    // ========================================================================
    // Enumerations
    // ========================================================================
    
    py::enum_<thz::MACProtocol>(m, "MACProtocol")
        .value("CSMA", thz::MACProtocol::CSMA, "0-way handshake")
        .value("ADAPT_1", thz::MACProtocol::ADAPT_1, "1-way handshake")
        .value("CSMA_CA", thz::MACProtocol::CSMA_CA, "2-way handshake")
        .value("ADAPT_3", thz::MACProtocol::ADAPT_3, "3-way handshake")
        .export_values();
    
    py::enum_<thz::ModulationScheme>(m, "ModulationScheme")
        .value("BPSK", thz::ModulationScheme::BPSK)
        .value("QPSK", thz::ModulationScheme::QPSK)
        .value("PSK_8", thz::ModulationScheme::PSK_8)
        .value("QAM_16", thz::ModulationScheme::QAM_16)
        .value("QAM_64", thz::ModulationScheme::QAM_64)
        .export_values();
    
    py::enum_<thz::AntennaType>(m, "AntennaType")
        .value("DIRECTIONAL", thz::AntennaType::DIRECTIONAL)
        .value("OMNIDIRECTIONAL", thz::AntennaType::OMNIDIRECTIONAL)
        .export_values();
    
    py::enum_<thz::ExecutionStatus>(m, "ExecutionStatus")
        .value("PENDING", thz::ExecutionStatus::PENDING)
        .value("RUNNING", thz::ExecutionStatus::RUNNING)
        .value("COMPLETED", thz::ExecutionStatus::COMPLETED)
        .value("FAILED", thz::ExecutionStatus::FAILED)
        .value("CACHED", thz::ExecutionStatus::CACHED)
        .export_values();

    // ========================================================================
    // Data Structures
    // ========================================================================
    
    py::class_<thz::TraceEntry>(m, "TraceEntry")
        .def(py::init<>())
        .def(py::init<int, int, double, bool, bool>(),
             py::arg("client_id"), py::arg("packet_size"), py::arg("packet_delay"),
             py::arg("success"), py::arg("discard"))
        .def_readwrite("client_id", &thz::TraceEntry::clientId)
        .def_readwrite("packet_size", &thz::TraceEntry::packetSize)
        .def_readwrite("packet_delay", &thz::TraceEntry::packetDelay)
        .def_readwrite("success", &thz::TraceEntry::success)
        .def_readwrite("discard", &thz::TraceEntry::discard);
    
    py::class_<thz::LatencyStats>(m, "LatencyStats")
        .def(py::init<>())
        .def(py::init<double, double, double, double, double, double, double>(),
             py::arg("mean"), py::arg("std_dev"), py::arg("min"), py::arg("max"),
             py::arg("p50"), py::arg("p95"), py::arg("p99"))
        .def_readwrite("mean", &thz::LatencyStats::mean)
        .def_readwrite("std_dev", &thz::LatencyStats::stdDev)
        .def_readwrite("min", &thz::LatencyStats::min)
        .def_readwrite("max", &thz::LatencyStats::max)
        .def_readwrite("p50", &thz::LatencyStats::p50)
        .def_readwrite("p95", &thz::LatencyStats::p95)
        .def_readwrite("p99", &thz::LatencyStats::p99);
    
    py::class_<thz::JitterStats>(m, "JitterStats")
        .def(py::init<>())
        .def(py::init<double, double>(),
             py::arg("mean"), py::arg("std_dev"))
        .def_readwrite("mean", &thz::JitterStats::mean)
        .def_readwrite("std_dev", &thz::JitterStats::stdDev);
    
    py::class_<thz::NodeMetrics>(m, "NodeMetrics")
        .def(py::init<>())
        .def(py::init<int, double, const thz::LatencyStats&, const thz::JitterStats&, double>(),
             py::arg("node_id"), py::arg("throughput"), py::arg("latency"),
             py::arg("jitter"), py::arg("pdr"))
        .def_readwrite("node_id", &thz::NodeMetrics::nodeId)
        .def_readwrite("throughput", &thz::NodeMetrics::throughput)
        .def_readwrite("latency", &thz::NodeMetrics::latency)
        .def_readwrite("jitter", &thz::NodeMetrics::jitter)
        .def_readwrite("pdr", &thz::NodeMetrics::pdr);
    
    py::class_<thz::MetricsResult>(m, "MetricsResult")
        .def(py::init<>())
        .def_readwrite("throughput", &thz::MetricsResult::throughput)
        .def_readwrite("spectral_efficiency", &thz::MetricsResult::spectralEfficiency)
        .def_readwrite("latency", &thz::MetricsResult::latency)
        .def_readwrite("jitter", &thz::MetricsResult::jitter)
        .def_readwrite("pdr", &thz::MetricsResult::pdr)
        .def_readwrite("qos", &thz::MetricsResult::qos)
        .def_readwrite("per_node_metrics", &thz::MetricsResult::perNodeMetrics);
    
    py::class_<thz::ExecutionResult>(m, "ExecutionResult")
        .def(py::init<>())
        .def_readwrite("status", &thz::ExecutionResult::status)
        .def_readwrite("trace_file_path", &thz::ExecutionResult::traceFilePath)
        .def_readwrite("error_message", &thz::ExecutionResult::errorMessage)
        .def_readwrite("execution_time", &thz::ExecutionResult::executionTime)
        .def_readwrite("config_hash", &thz::ExecutionResult::configHash);

    // ========================================================================
    // Configuration Module
    // ========================================================================
    
    py::class_<thz::config::SimulationConfig>(m, "SimulationConfig")
        .def(py::init<>())
        // Factory methods
        .def_static("from_json", &thz::config::SimulationConfig::fromJSON,
                   py::arg("filepath"),
                   "Load configuration from JSON file")
        .def_static("from_yaml", &thz::config::SimulationConfig::fromYAML,
                   py::arg("filepath"),
                   "Load configuration from YAML file")
        .def_static("create_nanoscale", &thz::config::SimulationConfig::createNanoscale,
                   "Create nanoscale network configuration template")
        .def_static("create_macroscale", &thz::config::SimulationConfig::createMacroscale,
                   "Create macroscale network configuration template")
        .def_static("create_high_density", &thz::config::SimulationConfig::createHighDensity,
                   "Create high-density network configuration template")
        // Validation
        .def("validate", &thz::config::SimulationConfig::validate,
             "Validate configuration parameters")
        // Getters
        .def("get_node_count", &thz::config::SimulationConfig::getNodeCount)
        .def("get_packet_size", &thz::config::SimulationConfig::getPacketSize)
        .def("get_inter_arrival_time", &thz::config::SimulationConfig::getInterArrivalTime)
        .def("get_protocol", &thz::config::SimulationConfig::getProtocol)
        .def("get_modulation", &thz::config::SimulationConfig::getModulation)
        .def("get_antenna_type", &thz::config::SimulationConfig::getAntennaType)
        .def("get_random_seed", &thz::config::SimulationConfig::getRandomSeed)
        .def("get_simulation_duration", &thz::config::SimulationConfig::getSimulationDuration)
        .def("get_configuration", &thz::config::SimulationConfig::getConfiguration)
        .def("get_enable_animation", &thz::config::SimulationConfig::getEnableAnimation)
        // Setters
        .def("set_node_count", &thz::config::SimulationConfig::setNodeCount,
             py::arg("count"))
        .def("set_packet_size", &thz::config::SimulationConfig::setPacketSize,
             py::arg("size"))
        .def("set_inter_arrival_time", &thz::config::SimulationConfig::setInterArrivalTime,
             py::arg("time"))
        .def("set_protocol", &thz::config::SimulationConfig::setProtocol,
             py::arg("protocol"))
        .def("set_modulation", &thz::config::SimulationConfig::setModulation,
             py::arg("modulation"))
        .def("set_antenna_type", &thz::config::SimulationConfig::setAntennaType,
             py::arg("type"))
        .def("set_random_seed", &thz::config::SimulationConfig::setRandomSeed,
             py::arg("seed"))
        .def("set_simulation_duration", &thz::config::SimulationConfig::setSimulationDuration,
             py::arg("duration"))
        .def("set_configuration", &thz::config::SimulationConfig::setConfiguration,
             py::arg("config"))
        .def("set_enable_animation", &thz::config::SimulationConfig::setEnableAnimation,
             py::arg("enable"))
        // Serialization
        .def("to_json", &thz::config::SimulationConfig::toJSON,
             "Serialize configuration to JSON string")
        .def("to_yaml", &thz::config::SimulationConfig::toYAML,
             "Serialize configuration to YAML string")
        .def("compute_hash", &thz::config::SimulationConfig::computeHash,
             "Compute deterministic hash for configuration identity");

    // ========================================================================
    // Execution Module
    // ========================================================================
    
    py::class_<thz::exec::SimulationExecutor>(m, "SimulationExecutor")
        .def(py::init<>())
        .def("execute", 
             py::overload_cast<const thz::config::SimulationConfig&>(
                 &thz::exec::SimulationExecutor::execute),
             py::arg("config"),
             "Execute simulation with given configuration")
        .def("execute",
             py::overload_cast<const thz::config::SimulationConfig&, thz::exec::ProgressCallback>(
                 &thz::exec::SimulationExecutor::execute),
             py::arg("config"), py::arg("progress_callback"),
             "Execute simulation with progress monitoring")
        .def("set_output_directory", &thz::exec::SimulationExecutor::setOutputDirectory,
             py::arg("directory"),
             "Set output directory for trace files")
        .def("get_output_directory", &thz::exec::SimulationExecutor::getOutputDirectory,
             "Get output directory for trace files");

    // ========================================================================
    // Metrics Module
    // ========================================================================
    
    py::class_<thz::metrics::MetricsCalculator>(m, "MetricsCalculator")
        .def_static("calculate_throughput",
                   &thz::metrics::MetricsCalculator::calculateThroughput,
                   py::arg("trace_data"), py::arg("simulation_duration"),
                   "Calculate aggregate throughput in Mbps")
        .def_static("calculate_per_node_throughput",
                   &thz::metrics::MetricsCalculator::calculatePerNodeThroughput,
                   py::arg("trace_data"), py::arg("simulation_duration"),
                   "Calculate per-node throughput grouped by client_id")
        .def_static("calculate_aggregate_throughput",
                   &thz::metrics::MetricsCalculator::calculateAggregateThroughput,
                   py::arg("per_node_throughput"),
                   "Calculate aggregate throughput from per-node values")
        .def_static("calculate_latency_stats",
                   &thz::metrics::MetricsCalculator::calculateLatencyStats,
                   py::arg("trace_data"),
                   "Calculate latency statistics")
        .def_static("calculate_per_node_latency",
                   &thz::metrics::MetricsCalculator::calculatePerNodeLatency,
                   py::arg("trace_data"),
                   "Calculate per-node latency statistics")
        .def_static("calculate_jitter",
                   &thz::metrics::MetricsCalculator::calculateJitter,
                   py::arg("trace_data"),
                   "Calculate jitter statistics")
        .def_static("calculate_per_node_jitter",
                   &thz::metrics::MetricsCalculator::calculatePerNodeJitter,
                   py::arg("trace_data"),
                   "Calculate per-node jitter statistics")
        .def_static("calculate_pdr",
                   &thz::metrics::MetricsCalculator::calculatePDR,
                   py::arg("trace_data"),
                   "Calculate Packet Delivery Ratio (PDR)")
        .def_static("calculate_per_node_pdr",
                   &thz::metrics::MetricsCalculator::calculatePerNodePDR,
                   py::arg("trace_data"),
                   "Calculate per-node PDR")
        .def_static("calculate_qos",
                   &thz::metrics::MetricsCalculator::calculateQoS,
                   py::arg("metrics_result"),
                   py::arg("throughput_weight") = 0.4,
                   py::arg("latency_weight") = 0.3,
                   py::arg("pdr_weight") = 0.3,
                   "Calculate Quality of Service composite score")
        .def_static("calculate_spectral_efficiency",
                   &thz::metrics::MetricsCalculator::calculateSpectralEfficiency,
                   py::arg("throughput"), py::arg("bandwidth"),
                   "Calculate spectral efficiency in bits/s/Hz")
        .def_static("validate_metrics",
                   &thz::metrics::MetricsCalculator::validateMetrics,
                   py::arg("metrics_result"),
                   "Validate metrics for correctness");
}
