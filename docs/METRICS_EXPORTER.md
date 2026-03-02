# MetricsExporter Module

## Overview

The MetricsExporter module provides functionality to export simulation metrics to standard formats (JSON and CSV) for analysis and visualization.

## Features

- Export metrics to JSON format with nested structure
- Export metrics to CSV format with headers
- Include metadata (configuration hash, timestamp, software version)
- Support both aggregate and per-node metrics
- Automatic JSON validation
- Automatic timestamp generation

## Usage

### Basic JSON Export

```cpp
#include "src/metrics/metrics_exporter.h"
#include "thz/types.h"

// Create or obtain MetricsResult
MetricsResult metrics;
metrics.throughput = 125.5;
metrics.pdr = 95.0;
// ... set other fields

// Export to JSON
MetricsExporter::exportToJSON(
    metrics,
    "output/metrics.json",
    "config_hash_abc123",
    "2024-01-15T10:30:00",
    "1.0.0"
);
```

### Basic CSV Export

```cpp
// Export to CSV
MetricsExporter::exportToCSV(
    metrics,
    "output/metrics.csv",
    "config_hash_abc123",
    "2024-01-15T10:30:00",
    "1.0.0"
);
```

### Export with Auto-Generated Timestamp

```cpp
// Omit timestamp parameter to auto-generate
MetricsExporter::exportToJSON(
    metrics,
    "output/metrics.json",
    "config_hash_abc123"  // timestamp will be auto-generated
);
```

## JSON Format

The exported JSON has the following structure:

```json
{
  "metadata": {
    "configHash": "abc123",
    "timestamp": "2024-01-15T10:30:00",
    "version": "1.0.0"
  },
  "aggregateMetrics": {
    "throughput": 125.456789,
    "spectralEfficiency": 3.141590,
    "pdr": 95.75,
    "qos": 0.875000,
    "latency": {
      "mean": 12.345000,
      "stdDev": 2.456000,
      "min": 8.123000,
      "max": 18.987000,
      "p50": 11.234000,
      "p95": 16.789000,
      "p99": 17.890000
    },
    "jitter": {
      "mean": 1.234000,
      "stdDev": 0.567000
    }
  },
  "perNodeMetrics": [
    {
      "nodeId": 1,
      "throughput": 62.500000,
      "pdr": 96.00,
      "latency": { ... },
      "jitter": { ... }
    }
  ]
}
```

## CSV Format

The exported CSV has the following structure:

```csv
# Metadata
# Config Hash: abc123
# Timestamp: 2024-01-15T10:30:00
# Version: 1.0.0
#
# Aggregate Metrics
Metric,Value,Unit
Throughput,125.456789,Mbps
Spectral Efficiency,3.141590,bits/s/Hz
PDR,95.75,%
QoS,0.875000,score
Latency Mean,12.345000,ms
Latency StdDev,2.456000,ms
...
#
# Per-Node Metrics
NodeID,Throughput(Mbps),PDR(%),Latency_Mean(ms),...
1,62.500000,96.00,11.500000,...
2,63.000000,95.50,13.200000,...
```

## Error Handling

The MetricsExporter throws `IOError` exceptions when:
- Output file cannot be created or written
- Output directory does not exist
- Insufficient permissions to write file
- Exported JSON fails validation

Example error handling:

```cpp
try {
    MetricsExporter::exportToJSON(metrics, "output/metrics.json");
} catch (const IOError& e) {
    std::cerr << "Export failed: " << e.what() << std::endl;
}
```

## Requirements Satisfied

This module satisfies the following requirements:

- **Requirement 5.10**: Export metrics to JSON and CSV formats
- **Requirement 28.1**: Support CSV format with headers
- **Requirement 28.2**: Support JSON format with nested structure
- **Requirement 28.3**: Include metadata (configuration, timestamp, version)
- **Requirement 28.4**: Support per-node and aggregate data export
- **Requirement 28.5**: Validate exported files are well-formed

## Testing

The module includes comprehensive unit tests covering:
- File creation
- Metadata inclusion
- Aggregate metrics export
- Per-node metrics export
- JSON validation
- CSV format validation
- Error handling for invalid paths
- Auto-generated timestamps

Run tests with:
```bash
cd build
ctest -R MetricsExporterTest
```

## Integration with Other Modules

The MetricsExporter integrates with:
- **MetricsCalculator**: Receives MetricsResult objects to export
- **SimulationConfig**: Uses configuration hash for metadata
- **Exception Module**: Throws IOError for file operations

## Future Enhancements

Potential future improvements:
- Support for XML format
- Compression of large export files
- Streaming export for very large datasets
- Custom formatting options
- Export to database formats
