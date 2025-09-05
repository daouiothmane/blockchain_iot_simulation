#!/usr/bin/env python3
"""
IoT Blockchain Security Simulation Results Analysis
Based on thesis: "Blockchain for IoT Privacy Protection" by OTHMANE DAOUI

This script analyzes simulation results and generates comparison plots
for traditional vs blockchain security scenarios.
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
import glob
import argparse

def load_simulation_data(results_dir="results"):
    """Load simulation results from CSV files"""
    data = {}
    
    # Find all CSV files in results directory
    csv_files = glob.glob(os.path.join(results_dir, "*.csv"))
    
    for csv_file in csv_files:
        filename = os.path.basename(csv_file)
        scenario = filename.replace('.csv', '')
        
        try:
            df = pd.read_csv(csv_file)
            data[scenario] = df
            print(f"Loaded data for scenario: {scenario}")
        except Exception as e:
            print(f"Error loading {csv_file}: {e}")
    
    return data

def analyze_packet_delivery_ratio(data):
    """Analyze packet delivery ratio across scenarios"""
    pdr_data = {}
    
    for scenario, df in data.items():
        if 'packetDeliveryRatio' in df.columns:
            pdr_data[scenario] = df['packetDeliveryRatio'].mean()
    
    return pdr_data

def analyze_latency(data):
    """Analyze latency across scenarios"""
    latency_data = {}
    
    for scenario, df in data.items():
        if 'dataTransmissionLatency' in df.columns:
            latency_data[scenario] = df['dataTransmissionLatency'].mean()
    
    return latency_data

def analyze_throughput(data):
    """Analyze throughput across scenarios"""
    throughput_data = {}
    
    for scenario, df in data.items():
        if 'throughput' in df.columns:
            throughput_data[scenario] = df['throughput'].mean()
    
    return throughput_data

def analyze_attack_success_rate(data):
    """Analyze attack success rate across scenarios"""
    attack_data = {}
    
    for scenario, df in data.items():
        if 'attackSuccessRate' in df.columns:
            attack_data[scenario] = df['attackSuccessRate'].mean()
    
    return attack_data

def create_comparison_plots(pdr_data, latency_data, throughput_data, attack_data):
    """Create comparison plots for different metrics"""
    
    # Separate traditional and blockchain scenarios
    traditional_scenarios = [s for s in pdr_data.keys() if 'Traditional' in s]
    blockchain_scenarios = [s for s in pdr_data.keys() if 'Blockchain' in s]
    
    # Create subplots
    fig, ((ax1, ax2), (ax3, ax4)) = plt.subplots(2, 2, figsize=(15, 12))
    
    # Plot 1: Packet Delivery Ratio
    traditional_pdr = [pdr_data[s] for s in traditional_scenarios if s in pdr_data]
    blockchain_pdr = [pdr_data[s] for s in blockchain_scenarios if s in pdr_data]
    
    x_pos = np.arange(len(traditional_scenarios))
    width = 0.35
    
    ax1.bar(x_pos - width/2, traditional_pdr, width, label='Traditional', alpha=0.8)
    ax1.bar(x_pos + width/2, blockchain_pdr, width, label='Blockchain', alpha=0.8)
    ax1.set_xlabel('Attack Scenarios')
    ax1.set_ylabel('Packet Delivery Ratio (%)')
    ax1.set_title('Packet Delivery Ratio Comparison')
    ax1.set_xticks(x_pos)
    ax1.set_xticklabels([s.replace('TraditionalSecurity_', '').replace('BlockchainSecurity_', '') 
                        for s in traditional_scenarios], rotation=45)
    ax1.legend()
    ax1.grid(True, alpha=0.3)
    
    # Plot 2: Latency
    traditional_latency = [latency_data[s] for s in traditional_scenarios if s in latency_data]
    blockchain_latency = [latency_data[s] for s in blockchain_scenarios if s in latency_data]
    
    ax2.bar(x_pos - width/2, traditional_latency, width, label='Traditional', alpha=0.8)
    ax2.bar(x_pos + width/2, blockchain_latency, width, label='Blockchain', alpha=0.8)
    ax2.set_xlabel('Attack Scenarios')
    ax2.set_ylabel('Latency (ms)')
    ax2.set_title('Latency Comparison')
    ax2.set_xticks(x_pos)
    ax2.set_xticklabels([s.replace('TraditionalSecurity_', '').replace('BlockchainSecurity_', '') 
                        for s in traditional_scenarios], rotation=45)
    ax2.legend()
    ax2.grid(True, alpha=0.3)
    
    # Plot 3: Throughput
    traditional_throughput = [throughput_data[s] for s in traditional_scenarios if s in throughput_data]
    blockchain_throughput = [throughput_data[s] for s in blockchain_scenarios if s in throughput_data]
    
    ax3.bar(x_pos - width/2, traditional_throughput, width, label='Traditional', alpha=0.8)
    ax3.bar(x_pos + width/2, blockchain_throughput, width, label='Blockchain', alpha=0.8)
    ax3.set_xlabel('Attack Scenarios')
    ax3.set_ylabel('Throughput (bytes/s)')
    ax3.set_title('Throughput Comparison')
    ax3.set_xticks(x_pos)
    ax3.set_xticklabels([s.replace('TraditionalSecurity_', '').replace('BlockchainSecurity_', '') 
                        for s in traditional_scenarios], rotation=45)
    ax3.legend()
    ax3.grid(True, alpha=0.3)
    
    # Plot 4: Attack Success Rate
    traditional_attack = [attack_data[s] for s in traditional_scenarios if s in attack_data]
    blockchain_attack = [attack_data[s] for s in blockchain_scenarios if s in attack_data]
    
    ax4.bar(x_pos - width/2, traditional_attack, width, label='Traditional', alpha=0.8)
    ax4.bar(x_pos + width/2, blockchain_attack, width, label='Blockchain', alpha=0.8)
    ax4.set_xlabel('Attack Scenarios')
    ax4.set_ylabel('Attack Success Rate (%)')
    ax4.set_title('Attack Success Rate Comparison')
    ax4.set_xticks(x_pos)
    ax4.set_xticklabels([s.replace('TraditionalSecurity_', '').replace('BlockchainSecurity_', '') 
                        for s in traditional_scenarios], rotation=45)
    ax4.legend()
    ax4.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('security_comparison.png', dpi=300, bbox_inches='tight')
    plt.show()

def create_scalability_plot(data):
    """Create scalability analysis plot"""
    scalability_data = {}
    
    # Extract scalability scenarios
    for scenario in data.keys():
        if 'Sensors' in scenario:
            num_sensors = int(scenario.split('_')[-1].replace('Sensors', ''))
            security_type = 'Traditional' if 'Traditional' in scenario else 'Blockchain'
            
            if security_type not in scalability_data:
                scalability_data[security_type] = {}
            
            if 'packetDeliveryRatio' in data[scenario].columns:
                pdr = data[scenario]['packetDeliveryRatio'].mean()
                scalability_data[security_type][num_sensors] = pdr
    
    # Create scalability plot
    plt.figure(figsize=(10, 6))
    
    for security_type, sensor_data in scalability_data.items():
        sensors = sorted(sensor_data.keys())
        pdr_values = [sensor_data[s] for s in sensors]
        plt.plot(sensors, pdr_values, marker='o', label=security_type, linewidth=2)
    
    plt.xlabel('Number of Sensors')
    plt.ylabel('Packet Delivery Ratio (%)')
    plt.title('Scalability Analysis: PDR vs Number of Sensors')
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.savefig('scalability_analysis.png', dpi=300, bbox_inches='tight')
    plt.show()

def generate_summary_report(pdr_data, latency_data, throughput_data, attack_data):
    """Generate a summary report of the analysis"""
    
    print("\n" + "="*60)
    print("IoT BLOCKCHAIN SECURITY SIMULATION ANALYSIS REPORT")
    print("="*60)
    
    print("\n1. PACKET DELIVERY RATIO ANALYSIS")
    print("-" * 40)
    for scenario, pdr in pdr_data.items():
        print(f"{scenario:30} {pdr:8.2f}%")
    
    print("\n2. LATENCY ANALYSIS")
    print("-" * 40)
    for scenario, latency in latency_data.items():
        print(f"{scenario:30} {latency:8.2f} ms")
    
    print("\n3. THROUGHPUT ANALYSIS")
    print("-" * 40)
    for scenario, throughput in throughput_data.items():
        print(f"{scenario:30} {throughput:8.2f} bytes/s")
    
    print("\n4. ATTACK SUCCESS RATE ANALYSIS")
    print("-" * 40)
    for scenario, attack_rate in attack_data.items():
        print(f"{scenario:30} {attack_rate:8.2f}%")
    
    # Calculate improvements
    print("\n5. BLOCKCHAIN vs TRADITIONAL SECURITY IMPROVEMENTS")
    print("-" * 40)
    
    traditional_baseline = pdr_data.get('TraditionalSecurity_NoAttack', 0)
    blockchain_baseline = pdr_data.get('BlockchainSecurity_NoAttack', 0)
    
    if traditional_baseline > 0 and blockchain_baseline > 0:
        pdr_improvement = ((blockchain_baseline - traditional_baseline) / traditional_baseline) * 100
        print(f"PDR Improvement (No Attack): {pdr_improvement:6.2f}%")
    
    # Attack resilience comparison
    traditional_attack = pdr_data.get('TraditionalSecurity_FloodAttack', 0)
    blockchain_attack = pdr_data.get('BlockchainSecurity_FloodAttack', 0)
    
    if traditional_attack > 0 and blockchain_attack > 0:
        attack_resilience = ((blockchain_attack - traditional_attack) / traditional_attack) * 100
        print(f"Attack Resilience (Flood): {attack_resilience:6.2f}%")
    
    print("\n" + "="*60)

def main():
    parser = argparse.ArgumentParser(description='Analyze IoT Blockchain Security Simulation Results')
    parser.add_argument('--results-dir', default='results', help='Directory containing CSV results')
    parser.add_argument('--output-dir', default='analysis', help='Directory for output plots and reports')
    
    args = parser.parse_args()
    
    # Create output directory
    os.makedirs(args.output_dir, exist_ok=True)
    
    # Load simulation data
    print("Loading simulation data...")
    data = load_simulation_data(args.results_dir)
    
    if not data:
        print("No simulation data found. Please run simulations first.")
        return
    
    # Analyze metrics
    print("Analyzing metrics...")
    pdr_data = analyze_packet_delivery_ratio(data)
    latency_data = analyze_latency(data)
    throughput_data = analyze_throughput(data)
    attack_data = analyze_attack_success_rate(data)
    
    # Generate plots
    print("Generating comparison plots...")
    create_comparison_plots(pdr_data, latency_data, throughput_data, attack_data)
    
    print("Generating scalability analysis...")
    create_scalability_plot(data)
    
    # Generate summary report
    generate_summary_report(pdr_data, latency_data, throughput_data, attack_data)
    
    print(f"\nAnalysis complete! Results saved to {args.output_dir}/")

if __name__ == "__main__":
    main()
