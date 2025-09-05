# IoT Blockchain Security - Attack Scenarios Setup

This guide explains how to run the 3 attack scenarios for both Traditional and Blockchain security methods.

## 🎯 Attack Scenarios Overview

### **Traditional Security Scenarios:**
1. **Baseline** - No attacks (25 sensors)
2. **Attack 1** - UDP Flood Attack (1500 packets/s)
3. **Attack 2** - Spoofing Attack (impersonating sensor1)
4. **Attack 3** - Sniffing Attack (passive + active)
5. **Attack 4** - Eavesdropping Attack (targeting sensor data)
6. **Attack 5** - Man-in-the-Middle Attack (intercepting gateway)
7. **Attack 6** - Replay Attack (replaying sensor1 packets)

### **Blockchain Security Scenarios:**
1. **Baseline** - No attacks (25 sensors)
2. **Attack 1** - UDP Flood Attack (1500 packets/s)
3. **Attack 2** - Spoofing Attack (impersonating sensor1)
4. **Attack 3** - Sniffing Attack (passive + active)
5. **Attack 4** - Eavesdropping Attack (targeting sensor data)
6. **Attack 5** - Man-in-the-Middle Attack (intercepting gateway)
7. **Attack 6** - Replay Attack (replaying sensor1 packets)

## 🚀 Quick Start

### **Step 1: Build the Project**
```bash
cd simulationiot
make makefiles
make
```

### **Step 2: Run All Attack Scenarios**

**Windows:**
```bash
run_attacks.bat
```

**Linux/Mac:**
```bash
chmod +x run_attacks.sh
./run_attacks.sh
```

### **Step 3: Analyze Results**
```bash
python analyze_attacks.py --results-dir results
```

## 📊 What Gets Tested

### **Attack 1: UDP Flood**
- **Rate**: 1500 packets/second
- **Duration**: 200 seconds (starts at 100s)
- **Target**: Gateway
- **Purpose**: Test DoS resilience

### **Attack 2: Spoofing**
- **Target Identity**: sensor1
- **Interval**: Every 5 seconds
- **Type**: Active spoofing with packet modification
- **Purpose**: Test identity authentication

### **Attack 3: Sniffing**
- **Type**: Both passive and active sniffing
- **Duration**: 200 seconds
- **Purpose**: Test data confidentiality

### **Attack 4: Eavesdropping** (Literature-based)
- **Target**: Sensor data
- **Interval**: Every 2 seconds
- **Type**: Passive interception
- **Purpose**: Test data privacy and confidentiality

### **Attack 5: Man-in-the-Middle** (Literature-based)
- **Target**: Gateway communications
- **Type**: Intercept, modify, and relay packets
- **Duration**: 200 seconds
- **Purpose**: Test communication integrity

### **Attack 6: Replay** (Literature-based)
- **Target**: sensor1 packets
- **Delay**: 10 seconds before replay
- **Count**: 5 replay attempts
- **Purpose**: Test authentication and freshness

## 📈 Expected Results

Based on the thesis findings:

### **Packet Delivery Ratio (PDR)**
- **Traditional**: Lower PDR under attacks
- **Blockchain**: Higher PDR, better resilience

### **Attack Success Rate**
- **Traditional**: Higher success rate for attacks
- **Blockchain**: Lower success rate, better detection

### **Latency**
- **Traditional**: Lower baseline latency
- **Blockchain**: Slightly higher due to validation

### **Throughput**
- **Both**: Similar throughput under normal conditions
- **Blockchain**: Better maintained under attacks

## 🔧 Manual Execution

If you want to run scenarios individually:

```bash
# Traditional Security
./run -c TraditionalSecurity_NoAttack
./run -c TraditionalSecurity_Attack1_Flood
./run -c TraditionalSecurity_Attack2_Spoofing
./run -c TraditionalSecurity_Attack3_Sniffing
./run -c TraditionalSecurity_Attack4_Eavesdropping
./run -c TraditionalSecurity_Attack5_MITM
./run -c TraditionalSecurity_Attack6_Replay

# Blockchain Security
./run -c BlockchainSecurity_NoAttack
./run -c BlockchainSecurity_Attack1_Flood
./run -c BlockchainSecurity_Attack2_Spoofing
./run -c BlockchainSecurity_Attack3_Sniffing
./run -c BlockchainSecurity_Attack4_Eavesdropping
./run -c BlockchainSecurity_Attack5_MITM
./run -c BlockchainSecurity_Attack6_Replay
```

## 📁 Output Files

After running all scenarios, you'll have:

```
results/
├── TraditionalSecurity_NoAttack-0.vec
├── TraditionalSecurity_NoAttack-0.sca
├── TraditionalSecurity_Attack1_Flood-0.vec
├── TraditionalSecurity_Attack1_Flood-0.sca
├── TraditionalSecurity_Attack2_Spoofing-0.vec
├── TraditionalSecurity_Attack2_Spoofing-0.sca
├── TraditionalSecurity_Attack3_Sniffing-0.vec
├── TraditionalSecurity_Attack3_Sniffing-0.sca
├── BlockchainSecurity_NoAttack-0.vec
├── BlockchainSecurity_NoAttack-0.sca
├── BlockchainSecurity_Attack1_Flood-0.vec
├── BlockchainSecurity_Attack1_Flood-0.sca
├── BlockchainSecurity_Attack2_Spoofing-0.vec
├── BlockchainSecurity_Attack2_Spoofing-0.sca
├── BlockchainSecurity_Attack3_Sniffing-0.vec
└── BlockchainSecurity_Attack3_Sniffing-0.sca
```

## 📊 Analysis Output

The analysis script generates:

1. **attack_comparison_analysis.png** - Comprehensive comparison plots
2. **blockchain_improvements.png** - Improvement analysis
3. **Console report** - Detailed metrics and findings

## ⚙️ Customization

### **Change Number of Sensors**
Edit the configurations in `omnetpp.ini`:
```ini
**.numSensors = 50  # Change from 25 to 50
```

### **Modify Attack Parameters**
```ini
**.attacker.floodRate = 2000packet/s  # Increase flood rate
**.attacker.attackDuration = 300s     # Longer attacks
```

### **Adjust Security Parameters**
```ini
**.gateway.blockchainValidationDelay = 50ms  # Faster validation
**.gateway.floodThreshold = 1000packet/s     # Higher threshold
```

## 🐛 Troubleshooting

### **Build Issues**
- Ensure INET framework is installed
- Check OMNeT++ version compatibility
- Verify C++ compiler is available

### **Runtime Issues**
- Check parameter values in omnetpp.ini
- Ensure sufficient memory for 25 sensors
- Verify network topology is correct

### **Analysis Issues**
- Install required Python packages: `pip install pandas matplotlib numpy`
- Check CSV file format and headers
- Verify results directory contains expected files

## 📚 References

This simulation is based on:
- **DAOUI, OTHMANE**: "Blockchain for IoT Privacy Protection" (Master's Thesis)
- **YANG et al. (2024)**: ABAC implementation for IoT
- **WEN et al. (2023)**: Blockchain security applications

## 🎯 Key Metrics to Watch

1. **Packet Delivery Ratio** - Should be higher for blockchain under attacks
2. **Attack Success Rate** - Should be lower for blockchain
3. **Latency** - Slight increase acceptable for blockchain
4. **Throughput** - Should be maintained for both methods
5. **Blockchain Validation Time** - Should be reasonable (< 200ms)
6. **ABAC Decision Time** - Should be fast (< 100ms)

## 📞 Support

For issues:
1. Check the main README.md
2. Review simulation logs
3. Verify all dependencies are installed
4. Check OMNeT++ and INET documentation
