# IoT Blockchain Security Simulation

This project implements a comprehensive OMNeT++ simulation for IoT blockchain security based on the master's thesis "Blockchain for IoT Privacy Protection" by OTHMANE DAOUI. The simulation compares traditional centralized security with blockchain-integrated security under various attack scenarios.

## Project Overview

The simulation implements two main security scenarios:

1. **Traditional Security**: Centralized gateway with TLS encryption, PKI authentication, and firewall rules
2. **Blockchain Security**: Decentralized security using lightweight permissioned blockchain with PBFT consensus, ABAC (Attribute-Based Access Control), and tamper-proof logging

## Key Features

### Security Components
- **TLS Encryption**: End-to-end encryption for data confidentiality
- **PKI Authentication**: Public key infrastructure for device authentication
- **Firewall Rules**: Network-level packet filtering and access control
- **ABAC Authorization**: Attribute-based access control using smart contracts
- **Blockchain Integration**: Permissioned blockchain with PBFT consensus
- **Smart Contracts**: ABAC policy enforcement and event logging

### Attack Models
- **UDP Flood**: High-rate packet flooding to test DoS resilience
- **Spoofing**: Identity impersonation attacks
- **Packet Sniffing**: Traffic interception and analysis
- **Combined Attacks**: Multiple attack types simultaneously

### Network Components
- **IoT Sensors**: Generate periodic and event-driven data
- **Smart Gateway**: Security processing and blockchain integration
- **Blockchain Validators**: PBFT consensus implementation
- **Network Switch**: Traffic aggregation and routing
- **Cloud Backend**: Data storage, processing, and analytics
- **Attacker Node**: Launches various attack scenarios

## Project Structure

```
simulationiot/
├── src/                          # Source code directory
│   ├── *.ned                     # Network component definitions
│   ├── *.msg                     # Message definitions
│   ├── *.h                       # Header files
│   ├── *.cc                      # Implementation files
│   └── Makefile                  # Build configuration
├── simulations/                  # Simulation configurations
│   ├── *.ned                     # Network topologies
│   ├── omnetpp.ini              # Simulation parameters
│   └── run                      # Execution script
└── README.md                    # This file
```

## Prerequisites

- OMNeT++ 6.x
- INET Framework 4.x
- C++ compiler (GCC, Clang, or MSVC)
- Make utility

## Installation and Setup

1. **Clone or extract the project** to your OMNeT++ workspace
2. **Ensure INET framework is installed** and properly configured
3. **Navigate to the project directory**:
   ```bash
   cd simulationiot
   ```

4. **Generate Makefiles**:
   ```bash
   make makefiles
   ```

5. **Build the project**:
   ```bash
   make
   ```

## Running Simulations

### Basic Usage

1. **Run a specific configuration**:
   ```bash
   ./run -c TraditionalSecurity_NoAttack
   ./run -c BlockchainSecurity_FloodAttack
   ```

2. **Run with custom parameters**:
   ```bash
   ./run -c TraditionalSecurity --numSensors=25 --attackEnabled=true
   ```

### Available Configurations

#### Traditional Security Scenarios
- `TraditionalSecurity_NoAttack`: Baseline without attacks
- `TraditionalSecurity_FloodAttack`: UDP flood attack
- `TraditionalSecurity_SpoofingAttack`: Identity spoofing
- `TraditionalSecurity_SniffingAttack`: Packet sniffing
- `TraditionalSecurity_CombinedAttack`: Multiple attacks

#### Blockchain Security Scenarios
- `BlockchainSecurity_NoAttack`: Baseline without attacks
- `BlockchainSecurity_FloodAttack`: UDP flood attack
- `BlockchainSecurity_SpoofingAttack`: Identity spoofing
- `BlockchainSecurity_SniffingAttack`: Packet sniffing
- `BlockchainSecurity_CombinedAttack`: Multiple attacks

#### Scalability Scenarios
- `TraditionalSecurity_10Sensors`: 10 IoT sensors
- `TraditionalSecurity_25Sensors`: 25 IoT sensors
- `TraditionalSecurity_50Sensors`: 50 IoT sensors
- `BlockchainSecurity_10Sensors`: 10 IoT sensors
- `BlockchainSecurity_25Sensors`: 25 IoT sensors
- `BlockchainSecurity_50Sensors`: 50 IoT sensors

#### Parameter Variation Scenarios
- `TraditionalSecurity_LowProcessingDelay`: 50ms processing delay
- `TraditionalSecurity_HighProcessingDelay`: 200ms processing delay
- `BlockchainSecurity_LowValidationDelay`: 50ms validation delay
- `BlockchainSecurity_HighValidationDelay`: 200ms validation delay

#### Attack Intensity Scenarios
- `TraditionalSecurity_LowFloodRate`: 500 packets/s
- `TraditionalSecurity_HighFloodRate`: 2000 packets/s
- `BlockchainSecurity_LowFloodRate`: 500 packets/s
- `BlockchainSecurity_HighFloodRate`: 2000 packets/s

## Configuration Parameters

### Network Parameters
- `numSensors`: Number of IoT sensors (10-50)
- `simulationTime`: Simulation duration (default: 600s)
- `dataGenerationInterval`: Sensor data generation interval (default: 5s)

### Security Parameters
- `blockchainEnabled`: Enable/disable blockchain integration
- `tlsEnabled`: Enable/disable TLS encryption
- `pkiEnabled`: Enable/disable PKI authentication
- `firewallEnabled`: Enable/disable firewall rules
- `abacEnabled`: Enable/disable ABAC authorization

### Blockchain Parameters
- `blockchainValidators`: Number of blockchain validators (default: 3)
- `blockchainValidationDelay`: Validation delay (default: 100ms)
- `blockGenerationTime`: Block generation interval (default: 10s)
- `consensusAlgorithm`: Consensus algorithm (default: "PBFT")

### Attack Parameters
- `attackEnabled`: Enable/disable attack simulation
- `attackType`: Type of attack ("flood", "spoofing", "sniffing", "combined")
- `attackStartTime`: When to start attacks (default: 100s)
- `attackDuration`: Attack duration (default: 200s)
- `floodRate`: UDP flood rate (default: 1000 packets/s)
- `spoofedIdentity`: Identity to spoof (default: "sensor1")

## Results Analysis

### Key Metrics

1. **Packet Delivery Ratio (PDR)**: Percentage of successfully delivered packets
2. **Throughput**: Data transmission rate (bytes/second)
3. **Latency**: End-to-end packet delay (milliseconds)
4. **Attack Success Rate**: Percentage of successful attacks
5. **Consensus Latency**: Blockchain consensus time (milliseconds)
6. **ABAC Decision Time**: Access control decision time (milliseconds)

### Analyzing Results

1. **View results in OMNeT++ IDE**:
   - Open the `.vec` and `.sca` files in the IDE
   - Use the Analysis Tool to create plots and statistics

2. **Export to CSV**:
   ```bash
   opp_scavetool export -f CSV -o results.csv results.vec results.sca
   ```

3. **Generate plots**:
   ```bash
   opp_scavetool export -f CSV -o pdr.csv -F "name(packetDeliveryRatio)"
   opp_scavetool export -f CSV -o latency.csv -F "name(dataTransmissionLatency)"
   ```

### Expected Results

Based on the thesis findings:

- **Blockchain security** reduces attack success rates compared to traditional security
- **Packet delivery ratio** is higher under blockchain security during attacks
- **Latency** increases slightly with blockchain (acceptable trade-off)
- **Throughput** impact is minimal with blockchain integration
- **Scalability** shows blockchain performs well with 10-50 sensors

## Customization

### Adding New Attack Types

1. **Modify `AttackerApp.cc`** to implement new attack logic
2. **Update `AttackMessage.msg`** to include new attack parameters
3. **Add new configurations** in `omnetpp.ini`

### Modifying ABAC Policies

1. **Edit `SmartContracts.cc`** to implement new ABAC rules
2. **Update subject/resource attributes** in the `initializeABACPolicies()` method
3. **Modify policy evaluation logic** in `evaluateABACPolicy()`

### Changing Consensus Algorithm

1. **Modify `PBFTConsensus.cc`** to implement different consensus
2. **Update validator configuration** in NED files
3. **Adjust consensus parameters** in `omnetpp.ini`

## Troubleshooting

### Common Issues

1. **Build errors**: Ensure INET framework is properly installed
2. **Runtime errors**: Check parameter values in `omnetpp.ini`
3. **Memory issues**: Reduce simulation time or number of sensors
4. **Performance**: Use release mode for faster execution

### Debug Mode

Run in debug mode for detailed logging:
```bash
./run -c TraditionalSecurity --debug
```

## References

This simulation is based on the following research:

1. **WEN et al. (2023)**: Security and privacy in blockchain applications
2. **YANG et al. (2024)**: Attribute-based access control using blockchain for IoT data protection
3. **DHAR et al. (2024)**: Blockchain and quantum cryptography for securing IoT devices
4. **DAOUI, OTHMANE**: "Blockchain for IoT Privacy Protection" (Master's Thesis)

## License

This project is licensed under the LGPL license as specified in the package declarations.

## Support

For issues and questions:
1. Check the OMNeT++ documentation
2. Review the INET framework documentation
3. Consult the thesis for implementation details
4. Check the simulation logs for error messages

## Contributing

To contribute to this project:
1. Follow the existing code structure and naming conventions
2. Add comprehensive comments for new features
3. Update documentation for any changes
4. Test thoroughly with different configurations
