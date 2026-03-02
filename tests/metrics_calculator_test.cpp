#include <gtest/gtest.h>
#include "../src/metrics/metrics_calculator.h"
#include "thz/types.h"
#include <vector>
#include <cmath>

using namespace thz;
using namespace thz::metrics;

/**
 * @brief Test suite for MetricsCalculator
 * 
 * Tests all calculation methods in the MetricsCalculator class:
 * - Throughput calculation (aggregate and per-node)
 * - Latency statistics (mean, std dev, min, max, percentiles)
 * - Jitter calculation
 * - PDR calculation
 * - QoS and spectral efficiency
 * - Metrics validation
 */

// ============================================================================
// Throughput Tests