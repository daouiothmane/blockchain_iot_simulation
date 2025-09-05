#!/bin/bash
# IoT Blockchain Security Simulation - Attack Scenarios Runner
# Based on thesis: "Blockchain for IoT Privacy Protection" by OTHMANE DAOUI
# Runs 3 attack scenarios for both Traditional and Blockchain security

echo "================================================================"
echo "IoT Blockchain Security Simulation - Attack Scenarios"
echo "================================================================"
echo

# Create results directory
mkdir -p results

echo "Starting Traditional Security Attack Scenarios..."
echo

# Traditional Security Scenarios
echo "[1/8] Running Traditional Security - No Attack (Baseline)..."
./run -c TraditionalSecurity_NoAttack -r 1
if [ -f "results/TraditionalSecurity_NoAttack-0.vec" ]; then
    echo "   ✓ Traditional Security Baseline completed"
else
    echo "   ✗ Traditional Security Baseline failed"
fi

echo "[2/8] Running Traditional Security - Attack 1 (UDP Flood)..."
./run -c TraditionalSecurity_Attack1_Flood -r 1
if [ -f "results/TraditionalSecurity_Attack1_Flood-0.vec" ]; then
    echo "   ✓ Traditional Security Flood Attack completed"
else
    echo "   ✗ Traditional Security Flood Attack failed"
fi

echo "[3/8] Running Traditional Security - Attack 2 (Spoofing)..."
./run -c TraditionalSecurity_Attack2_Spoofing -r 1
if [ -f "results/TraditionalSecurity_Attack2_Spoofing-0.vec" ]; then
    echo "   ✓ Traditional Security Spoofing Attack completed"
else
    echo "   ✗ Traditional Security Spoofing Attack failed"
fi

echo "[4/14] Running Traditional Security - Attack 3 (Sniffing)..."
./run -c TraditionalSecurity_Attack3_Sniffing -r 1
if [ -f "results/TraditionalSecurity_Attack3_Sniffing-0.vec" ]; then
    echo "   ✓ Traditional Security Sniffing Attack completed"
else
    echo "   ✗ Traditional Security Sniffing Attack failed"
fi

echo "[5/14] Running Traditional Security - Attack 4 (Eavesdropping)..."
./run -c TraditionalSecurity_Attack4_Eavesdropping -r 1
if [ -f "results/TraditionalSecurity_Attack4_Eavesdropping-0.vec" ]; then
    echo "   ✓ Traditional Security Eavesdropping Attack completed"
else
    echo "   ✗ Traditional Security Eavesdropping Attack failed"
fi

echo "[6/14] Running Traditional Security - Attack 5 (MITM)..."
./run -c TraditionalSecurity_Attack5_MITM -r 1
if [ -f "results/TraditionalSecurity_Attack5_MITM-0.vec" ]; then
    echo "   ✓ Traditional Security MITM Attack completed"
else
    echo "   ✗ Traditional Security MITM Attack failed"
fi

echo "[7/14] Running Traditional Security - Attack 6 (Replay)..."
./run -c TraditionalSecurity_Attack6_Replay -r 1
if [ -f "results/TraditionalSecurity_Attack6_Replay-0.vec" ]; then
    echo "   ✓ Traditional Security Replay Attack completed"
else
    echo "   ✗ Traditional Security Replay Attack failed"
fi

echo
echo "Starting Blockchain Security Attack Scenarios..."
echo

# Blockchain Security Scenarios
echo "[8/14] Running Blockchain Security - No Attack (Baseline)..."
./run -c BlockchainSecurity_NoAttack -r 1
if [ -f "results/BlockchainSecurity_NoAttack-0.vec" ]; then
    echo "   ✓ Blockchain Security Baseline completed"
else
    echo "   ✗ Blockchain Security Baseline failed"
fi

echo "[9/14] Running Blockchain Security - Attack 1 (UDP Flood)..."
./run -c BlockchainSecurity_Attack1_Flood -r 1
if [ -f "results/BlockchainSecurity_Attack1_Flood-0.vec" ]; then
    echo "   ✓ Blockchain Security Flood Attack completed"
else
    echo "   ✗ Blockchain Security Flood Attack failed"
fi

echo "[10/14] Running Blockchain Security - Attack 2 (Spoofing)..."
./run -c BlockchainSecurity_Attack2_Spoofing -r 1
if [ -f "results/BlockchainSecurity_Attack2_Spoofing-0.vec" ]; then
    echo "   ✓ Blockchain Security Spoofing Attack completed"
else
    echo "   ✗ Blockchain Security Spoofing Attack failed"
fi

echo "[11/14] Running Blockchain Security - Attack 3 (Sniffing)..."
./run -c BlockchainSecurity_Attack3_Sniffing -r 1
if [ -f "results/BlockchainSecurity_Attack3_Sniffing-0.vec" ]; then
    echo "   ✓ Blockchain Security Sniffing Attack completed"
else
    echo "   ✗ Blockchain Security Sniffing Attack failed"
fi

echo "[12/14] Running Blockchain Security - Attack 4 (Eavesdropping)..."
./run -c BlockchainSecurity_Attack4_Eavesdropping -r 1
if [ -f "results/BlockchainSecurity_Attack4_Eavesdropping-0.vec" ]; then
    echo "   ✓ Blockchain Security Eavesdropping Attack completed"
else
    echo "   ✗ Blockchain Security Eavesdropping Attack failed"
fi

echo "[13/14] Running Blockchain Security - Attack 5 (MITM)..."
./run -c BlockchainSecurity_Attack5_MITM -r 1
if [ -f "results/BlockchainSecurity_Attack5_MITM-0.vec" ]; then
    echo "   ✓ Blockchain Security MITM Attack completed"
else
    echo "   ✗ Blockchain Security MITM Attack failed"
fi

echo "[14/14] Running Blockchain Security - Attack 6 (Replay)..."
./run -c BlockchainSecurity_Attack6_Replay -r 1
if [ -f "results/BlockchainSecurity_Attack6_Replay-0.vec" ]; then
    echo "   ✓ Blockchain Security Replay Attack completed"
else
    echo "   ✗ Blockchain Security Replay Attack failed"
fi

echo
echo "================================================================"
echo "All Attack Scenarios Completed!"
echo "================================================================"
echo
echo "Results saved in 'results/' directory:"
echo "  - Traditional Security: 7 scenarios (baseline + 6 attacks)"
echo "  - Blockchain Security: 7 scenarios (baseline + 6 attacks)"
echo "  - Total: 14 simulation runs"
echo
echo "To analyze results, run:"
echo "  python analyze_results.py --results-dir results"
echo
