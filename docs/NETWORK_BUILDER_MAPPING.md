# NetworkBuilder Mapping to Original Thz_Demo.cc

This document describes how the `NetworkBuilder` class maps to the original monolithic `Thz_Demo.cc` implementation.

## Overview

The `NetworkBuilder` class extracts network setup logic from `Thz_Demo.cc` into a modular, testable component. It handles:
- Node creation
- Channel setup with noise floor calculation
- Internet stack installation
- IP address assignment
- ARP cache population

## Method Mapping

### 1. createNodes()

**Original Code (Thz_Demo.cc lines ~300-310):**
```cpp
uint8_t SNodes = 1;
uint16_t CNodes = nodeNum;
NodeContainer Servernodes;
Servernodes.Create(SNodes);
NodeContainer Clientnodes;
Clientnodes.Create(CNodes);
NodeContainer nodes;
nodes.Add(Servernodes);
nodes.Add(Clientnodes);
```

**NetworkBuilder Implementation:**
```cpp
void NetworkBuilder::createNodes() {
    serverNodes_.Create(1);
    clientNodes_.Create(config_.getNodeCount());
    allNodes_.Add(serverNodes_);
    allNodes_.Add(clientNodes_);
}
```

**Verification:**
- Server nodes: Always 1 (matches `SNodes = 1`)
- Client nodes: Matches configuration's `nodeCount` (matches `CNodes = nodeNum`)
- Combined container: Matches `nodes.Add()` pattern

---

### 2. setupChannel()

**Original Code (Thz_Demo.cc lines ~400-410):**
```cpp
// Calculate noise floor
noiseFloor = 10 * log10(BOLTZMANN_CONSTANT * temperature * bandwidth) + 30;
noiseTotal = noiseFloor + noiseFigure;

// Create channel
Ptr<THzChannel> thzChan = CreateObjectWithAttributes<THzChannel>(
    "NoiseFloor", DoubleValue(noiseTotal)
);
```

**NetworkBuilder Implementation:**
```cpp
void NetworkBuilder::setupChannel() {
    double noiseTotal = calculateNoiseFloor();
    channel_ = ns3::CreateObjectWithAttributes<ns3::THzChannel>(
        "NoiseFloor", ns3::DoubleValue(noiseTotal)
    );
}

double NetworkBuilder::calculateNoiseFloor() const {
    double bandwidth = (config_.getConfiguration() == 1) ? 90e9 : 69.12e9;
    double noiseFloor = 10.0 * std::log10(BOLTZMANN_CONSTANT * DEFAULT_TEMPERATURE * bandwidth) + 30.0;
    return noiseFloor + DEFAULT_NOISE_FIGURE;
}
```

**Verification:**
- Noise floor calculation: Identical formula
- Channel creation: Same `CreateObjectWithAttributes` pattern
- Bandwidth selection: Configuration 1 = 90 GHz, others = 69.12 GHz

---

### 3. installInternetStack()

**Original Code (Thz_Demo.cc lines ~500-510):**
```cpp
InternetStackHelper internet;
internet.Install(nodes);
```

**NetworkBuilder Implementation:**
```cpp
void NetworkBuilder::installInternetStack() {
    ns3::InternetStackHelper internet;
    internet.Install(allNodes_);
}
```

**Verification:**
- Identical implementation
- Installs IPv4 protocol stack on all nodes

---

### 4. assignAddresses()

**Original Code (Thz_Demo.cc lines ~520-530):**
```cpp
Ipv4AddressHelper ipv4;
ipv4.SetBase("10.1.2.0", "255.255.254.0");
Ipv4InterfaceContainer iface = ipv4.Assign(devices);
```

**NetworkBuilder Implementation:**
```cpp
void NetworkBuilder::assignAddresses() {
    ns3::Ipv4AddressHelper ipv4;
    ipv4.SetBase("10.1.2.0", "255.255.254.0");
    interfaces_ = ipv4.Assign(allDevices_);
}
```

**Verification:**
- Identical subnet: 10.1.2.0/23
- Same address assignment pattern
- Note: Requires devices to be created first (happens in NodeConfigurator)

---

### 5. populateARPCache()

**Original Code (Thz_Demo.cc lines ~540-600):**
```cpp
Ptr<ArpCache> arp = CreateObject<ArpCache>();
arp->SetAliveTimeout(Seconds(3600.0));

// First pass: populate ARP cache
for (uint16_t i = 0; i < nodes.GetN(); i++) {
    Ptr<Ipv4L3Protocol> ip = nodes.Get(i)->GetObject<Ipv4L3Protocol>();
    // ... iterate through interfaces and addresses
    ArpCache::Entry* entry = arp->Add(ipAddr);
    entry->MarkWaitReply(...);
    entry->MarkAlive(addr);
}

// Second pass: assign cache to all interfaces
for (uint16_t i = 0; i < nodes.GetN(); i++) {
    // ... assign arp cache to each interface
    ipIface->SetArpCache(arp);
}
```

**NetworkBuilder Implementation:**
```cpp
void NetworkBuilder::populateARPCache() {
    ns3::Ptr<ns3::ArpCache> arp = ns3::CreateObject<ns3::ArpCache>();
    arp->SetAliveTimeout(ns3::Seconds(3600.0));
    
    // First pass: populate cache
    for (uint16_t i = 0; i < allNodes_.GetN(); i++) {
        // ... identical logic
    }
    
    // Second pass: assign cache
    for (uint16_t i = 0; i < allNodes_.GetN(); i++) {
        // ... identical logic
    }
}
```

**Verification:**
- Identical two-pass algorithm
- Same 3600 second timeout
- Same ARP entry creation and marking logic

---

## Configuration Parameters

### Bandwidth Selection

| Configuration | Bandwidth | Central Frequency |
|--------------|-----------|-------------------|
| 1            | 90 GHz    | 1.0345 THz       |
| 20-29        | 69.12 GHz | 287.28 GHz       |

### Noise Floor Calculation

**Formula (identical in both implementations):**
```
noiseFloor = 10 * log10(k * T * B) + 30  [dBm]
noiseTotal = noiseFloor + noiseFigure    [dBm]
```

Where:
- k = Boltzmann constant (1.380649e-23 J/K)
- T = Temperature (300 K)
- B = Bandwidth (Hz)
- noiseFigure = 7 dB

---

## Testing Strategy

### Unit Tests (`network_builder_test.cpp`)
- Test individual methods in isolation
- Verify node creation with various counts
- Verify channel setup for different configurations
- Verify internet stack installation

### Verification Tests (`network_builder_verification_test.cpp`)
- Compare NetworkBuilder output with original Thz_Demo.cc behavior
- Verify node counts match (1 server + N clients)
- Verify channel noise floor calculation
- Verify internet stack installation
- Test with various node counts (1-100)
- Test with different configurations (1, 20-29)

### Integration Tests (to be added after Task 7)
- Complete network setup with PHY/MAC layers
- Address assignment verification
- ARP cache population verification
- End-to-end comparison with original Thz_Demo.cc

---

## Differences from Original

### Improvements
1. **Modularity**: Network setup logic is encapsulated in a class
2. **Testability**: Each method can be tested independently
3. **Error Handling**: Throws descriptive exceptions on errors
4. **Configuration-Driven**: Uses SimulationConfig instead of command-line args
5. **Reusability**: Can be used by different simulation runners

### Preserved Behavior
1. **Node Creation**: Identical (1 server + N clients)
2. **Channel Setup**: Identical noise floor calculation
3. **Internet Stack**: Identical installation
4. **Address Assignment**: Identical subnet (10.1.2.0/23)
5. **ARP Cache**: Identical two-pass population algorithm

---

## Dependencies

### Required for Full Functionality
- **ns-3**: Core network simulator
- **THz Module**: Custom THz band communication models
- **SimulationConfig**: Configuration management (Task 4)
- **NodeConfigurator**: PHY/MAC setup (Task 7) - required for address assignment

### Testing Dependencies
- **Google Test**: Unit testing framework
- **SimulationConfig**: For creating test configurations

---

## Future Work

After Task 7 (NodeConfigurator) is complete:
1. Add integration tests for complete network setup
2. Verify address assignment with actual devices
3. Verify ARP cache population with actual MAC addresses
4. Compare full simulation results with original Thz_Demo.cc

---

## References

- Original implementation: `source_code.md` (Thz_Demo.cc)
- Requirements: `.kiro/specs/6g-thz-simulation-setup/requirements.md` (Requirements 3.1, 3.8, 3.9)
- Design: `.kiro/specs/6g-thz-simulation-setup/design.md` (NetworkBuilder section)
