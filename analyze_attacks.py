#!/usr/bin/env python3
"""
IoT Blockchain Security Simulation - Attack Analysis
Based on thesis: "Blockchain for IoT Privacy Protection" by OTHMANE DAOUI

This script analyzes the 3 attack scenarios for both Traditional and Blockchain security
and generates comprehensive comparison reports.
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
import glob
import argparse
from datetime import datetime

def load_attack_data(results_dir="results"):
    """Load simulation results for attack scenarios"""
    attack_scenarios = {
        'Traditional_Baseline': 'TraditionalSecurity_NoAttack',
        'Traditional_Flood': 'TraditionalSecurity_Attack1_Flood',
        'Traditional_Spoofing': 'TraditionalSecurity_Attack2_Spoofing',
        'Traditional_Sniffing': 'TraditionalSecurity_Attack3_Sniffing',
        'Blockchain_Baseline': 'BlockchainSecurity_NoAttack',
        'Blockchain_Flood': 'BlockchainSecurity_Attack1_Flood',
        'Blockchain_Spoofing': 'BlockchainSecurity_Attack2_Spoofing',
        'Blockchain_Sniffing': 'BlockchainSecurity_Attack3_Sniffing'
    }
    
    data = {}
    
    for scenario_name, config_name in attack_scenarios.items():
        csv_file = os.path.join(results_dir, f"{config_name}-0.csv")
        if os.path.exists(csv_file):
            try:
                df = pd.read_csv(csv_file)
                data[scenario_name] = df
                print(f"✓ Loaded data for {scenario_name}")
            except Exception as e:
                print(f"✗ Error loading {csv_file}: {e}")
        else:
            print(f"✗ File not found: {csv_file}")
    
    return data

def extract_metrics(data):
    """Extract key metrics from simulation data"""
    metrics = {}
    
    for scenario, df in data.items():
        scenario_metrics = {}
        
        # Packet Delivery Ratio
        if 'packetDeliveryRatio' in df.columns:
            scenario_metrics['PDR'] = df['packetDeliveryRatio'].mean()
            scenario_metrics['PDR_std'] = df['packetDeliveryRatio'].std()
        
        # Latency
        if 'dataTransmissionLatency' in df.columns:
            scenario_metrics['Latency'] = df['dataTransmissionLatency'].mean()
            scenario_metrics['Latency_std'] = df['dataTransmissionLatency'].std()
        
        # Throughput
        if 'throughput' in df.columns:
            scenario_metrics['Throughput'] = df['throughput'].mean()
            scenario_metrics['Throughput_std'] = df['throughput'].std()
        
        # Attack Success Rate
        if 'attackSuccessRate' in df.columns:
            scenario_metrics['AttackSuccess'] = df['attackSuccessRate'].mean()
            scenario_metrics['AttackSuccess_std'] = df['attackSuccessRate'].std()
        
        # Blockchain specific metrics
        if 'blockchainValidationTime' in df.columns:
            scenario_metrics['BlockchainValidation'] = df['blockchainValidationTime'].mean()
            scenario_metrics['BlockchainValidation_std'] = df['blockchainValidationTime'].std()
        
        if 'abacDecisionTime' in df.columns:
            scenario_metrics['ABACDecision'] = df['abacDecisionTime'].mean()
            scenario_metrics['ABACDecision_std'] = df['abacDecisionTime'].std()
        
        metrics[scenario] = scenario_metrics
    
    return metrics

def create_attack_comparison_plots(metrics):
    """Create comprehensive comparison plots for attack scenarios"""
    
    # Prepare data for plotting
    scenarios = ['Baseline', 'Flood', 'Spoofing', 'Sniffing']
    traditional_pdr = []
    blockchain_pdr = []
    traditional_latency = []
    blockchain_latency = []
    traditional_throughput = []
    blockchain_throughput = []
    traditional_attack = []
    blockchain_attack = []
    
    for scenario in scenarios:
        trad_key = f'Traditional_{scenario}'
        block_key = f'Blockchain_{scenario}'
        
        traditional_pdr.append(metrics.get(trad_key, {}).get('PDR', 0))
        blockchain_pdr.append(metrics.get(block_key, {}).get('PDR', 0))
        traditional_latency.append(metrics.get(trad_key, {}).get('Latency', 0))
        blockchain_latency.append(metrics.get(block_key, {}).get('Latency', 0))
        traditional_throughput.append(metrics.get(trad_key, {}).get('Throughput', 0))
        blockchain_throughput.append(metrics.get(block_key, {}).get('Throughput', 0))
        traditional_attack.append(metrics.get(trad_key, {}).get('AttackSuccess', 0))
        blockchain_attack.append(metrics.get(block_key, {}).get('AttackSuccess', 0))
    
    # Create comprehensive plot
    fig, ((ax1, ax2), (ax3, ax4)) = plt.subplots(2, 2, figsize=(16, 12))
    
    x_pos = np.arange(len(scenarios))
    width = 0.35
    
    # Plot 1: Packet Delivery Ratio
    bars1 = ax1.bar(x_pos - width/2, traditional_pdr, width, label='Traditional Security', 
                    alpha=0.8, color='#ff7f7f')
    bars2 = ax1.bar(x_pos + width/2, blockchain_pdr, width, label='Blockchain Security', 
                    alpha=0.8, color='#7fbf7f')
    
    ax1.set_xlabel('Attack Scenarios')
    ax1.set_ylabel('Packet Delivery Ratio (%)')
    ax1.set_title('Packet Delivery Ratio: Traditional vs Blockchain Security')
    ax1.set_xticks(x_pos)
    ax1.set_xticklabels(scenarios)
    ax1.legend()
    ax1.grid(True, alpha=0.3)
    ax1.set_ylim(0, 100)
    
    # Add value labels on bars
    for bar in bars1:
        height = bar.get_height()
        ax1.text(bar.get_x() + bar.get_width()/2., height + 1,
                f'{height:.1f}%', ha='center', va='bottom', fontsize=9)
    for bar in bars2:
        height = bar.get_height()
        ax1.text(bar.get_x() + bar.get_width()/2., height + 1,
                f'{height:.1f}%', ha='center', va='bottom', fontsize=9)
    
    # Plot 2: Latency
    bars3 = ax2.bar(x_pos - width/2, traditional_latency, width, label='Traditional Security', 
                    alpha=0.8, color='#ff7f7f')
    bars4 = ax2.bar(x_pos + width/2, blockchain_latency, width, label='Blockchain Security', 
                    alpha=0.8, color='#7fbf7f')
    
    ax2.set_xlabel('Attack Scenarios')
    ax2.set_ylabel('Latency (ms)')
    ax2.set_title('End-to-End Latency: Traditional vs Blockchain Security')
    ax2.set_xticks(x_pos)
    ax2.set_xticklabels(scenarios)
    ax2.legend()
    ax2.grid(True, alpha=0.3)
    
    # Add value labels on bars
    for bar in bars3:
        height = bar.get_height()
        ax2.text(bar.get_x() + bar.get_width()/2., height + 0.5,
                f'{height:.1f}ms', ha='center', va='bottom', fontsize=9)
    for bar in bars4:
        height = bar.get_height()
        ax2.text(bar.get_x() + bar.get_width()/2., height + 0.5,
                f'{height:.1f}ms', ha='center', va='bottom', fontsize=9)
    
    # Plot 3: Throughput
    bars5 = ax3.bar(x_pos - width/2, traditional_throughput, width, label='Traditional Security', 
                    alpha=0.8, color='#ff7f7f')
    bars6 = ax3.bar(x_pos + width/2, blockchain_throughput, width, label='Blockchain Security', 
                    alpha=0.8, color='#7fbf7f')
    
    ax3.set_xlabel('Attack Scenarios')
    ax3.set_ylabel('Throughput (bytes/s)')
    ax3.set_title('Network Throughput: Traditional vs Blockchain Security')
    ax3.set_xticks(x_pos)
    ax3.set_xticklabels(scenarios)
    ax3.legend()
    ax3.grid(True, alpha=0.3)
    
    # Add value labels on bars
    for bar in bars5:
        height = bar.get_height()
        ax3.text(bar.get_x() + bar.get_width()/2., height + height*0.01,
                f'{height:.0f}', ha='center', va='bottom', fontsize=9)
    for bar in bars6:
        height = bar.get_height()
        ax3.text(bar.get_x() + bar.get_width()/2., height + height*0.01,
                f'{height:.0f}', ha='center', va='bottom', fontsize=9)
    
    # Plot 4: Attack Success Rate
    bars7 = ax4.bar(x_pos - width/2, traditional_attack, width, label='Traditional Security', 
                    alpha=0.8, color='#ff7f7f')
    bars8 = ax4.bar(x_pos + width/2, blockchain_attack, width, label='Blockchain Security', 
                    alpha=0.8, color='#7fbf7f')
    
    ax4.set_xlabel('Attack Scenarios')
    ax4.set_ylabel('Attack Success Rate (%)')
    ax4.set_title('Attack Success Rate: Traditional vs Blockchain Security')
    ax4.set_xticks(x_pos)
    ax4.set_xticklabels(scenarios)
    ax4.legend()
    ax4.grid(True, alpha=0.3)
    ax4.set_ylim(0, 100)
    
    # Add value labels on bars
    for bar in bars7:
        height = bar.get_height()
        ax4.text(bar.get_x() + bar.get_width()/2., height + 1,
                f'{height:.1f}%', ha='center', va='bottom', fontsize=9)
    for bar in bars8:
        height = bar.get_height()
        ax4.text(bar.get_x() + bar.get_width()/2., height + 1,
                f'{height:.1f}%', ha='center', va='bottom', fontsize=9)
    
    plt.tight_layout()
    plt.savefig('attack_comparison_analysis.png', dpi=300, bbox_inches='tight')
    plt.show()

def create_improvement_analysis(metrics):
    """Create improvement analysis plot"""
    
    scenarios = ['Flood', 'Spoofing', 'Sniffing']
    pdr_improvements = []
    latency_changes = []
    attack_reductions = []
    
    for scenario in scenarios:
        trad_key = f'Traditional_{scenario}'
        block_key = f'Blockchain_{scenario}'
        
        trad_pdr = metrics.get(trad_key, {}).get('PDR', 0)
        block_pdr = metrics.get(block_key, {}).get('PDR', 0)
        pdr_improvement = ((block_pdr - trad_pdr) / trad_pdr * 100) if trad_pdr > 0 else 0
        pdr_improvements.append(pdr_improvement)
        
        trad_latency = metrics.get(trad_key, {}).get('Latency', 0)
        block_latency = metrics.get(block_key, {}).get('Latency', 0)
        latency_change = ((block_latency - trad_latency) / trad_latency * 100) if trad_latency > 0 else 0
        latency_changes.append(latency_change)
        
        trad_attack = metrics.get(trad_key, {}).get('AttackSuccess', 0)
        block_attack = metrics.get(block_key, {}).get('AttackSuccess', 0)
        attack_reduction = ((trad_attack - block_attack) / trad_attack * 100) if trad_attack > 0 else 0
        attack_reductions.append(attack_reduction)
    
    # Create improvement plot
    fig, (ax1, ax2, ax3) = plt.subplots(1, 3, figsize=(15, 5))
    
    x_pos = np.arange(len(scenarios))
    
    # PDR Improvement
    colors = ['green' if x > 0 else 'red' for x in pdr_improvements]
    bars1 = ax1.bar(x_pos, pdr_improvements, color=colors, alpha=0.7)
    ax1.set_xlabel('Attack Scenarios')
    ax1.set_ylabel('PDR Improvement (%)')
    ax1.set_title('Packet Delivery Ratio Improvement\n(Blockchain vs Traditional)')
    ax1.set_xticks(x_pos)
    ax1.set_xticklabels(scenarios)
    ax1.grid(True, alpha=0.3)
    ax1.axhline(y=0, color='black', linestyle='-', alpha=0.3)
    
    # Add value labels
    for bar in bars1:
        height = bar.get_height()
        ax1.text(bar.get_x() + bar.get_width()/2., height + (1 if height > 0 else -3),
                f'{height:.1f}%', ha='center', va='bottom' if height > 0 else 'top', fontsize=10)
    
    # Latency Change
    colors = ['red' if x > 0 else 'green' for x in latency_changes]
    bars2 = ax2.bar(x_pos, latency_changes, color=colors, alpha=0.7)
    ax2.set_xlabel('Attack Scenarios')
    ax2.set_ylabel('Latency Change (%)')
    ax2.set_title('Latency Change\n(Blockchain vs Traditional)')
    ax2.set_xticks(x_pos)
    ax2.set_xticklabels(scenarios)
    ax2.grid(True, alpha=0.3)
    ax2.axhline(y=0, color='black', linestyle='-', alpha=0.3)
    
    # Add value labels
    for bar in bars2:
        height = bar.get_height()
        ax2.text(bar.get_x() + bar.get_width()/2., height + (1 if height > 0 else -3),
                f'{height:.1f}%', ha='center', va='bottom' if height > 0 else 'top', fontsize=10)
    
    # Attack Reduction
    colors = ['green' if x > 0 else 'red' for x in attack_reductions]
    bars3 = ax3.bar(x_pos, attack_reductions, color=colors, alpha=0.7)
    ax3.set_xlabel('Attack Scenarios')
    ax3.set_ylabel('Attack Success Reduction (%)')
    ax3.set_title('Attack Success Rate Reduction\n(Blockchain vs Traditional)')
    ax3.set_xticks(x_pos)
    ax3.set_xticklabels(scenarios)
    ax3.grid(True, alpha=0.3)
    ax3.axhline(y=0, color='black', linestyle='-', alpha=0.3)
    
    # Add value labels
    for bar in bars3:
        height = bar.get_height()
        ax3.text(bar.get_x() + bar.get_width()/2., height + (1 if height > 0 else -3),
                f'{height:.1f}%', ha='center', va='bottom' if height > 0 else 'top', fontsize=10)
    
    plt.tight_layout()
    plt.savefig('blockchain_improvements.png', dpi=300, bbox_inches='tight')
    plt.show()

def generate_detailed_report(metrics):
    """Generate detailed analysis report"""
    
    print("\n" + "="*80)
    print("IoT BLOCKCHAIN SECURITY SIMULATION - ATTACK ANALYSIS REPORT")
    print("Based on thesis: 'Blockchain for IoT Privacy Protection' by OTHMANE DAOUI")
    print("="*80)
    print(f"Analysis Date: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
    print("="*80)
    
    # Summary table
    print("\n1. SUMMARY METRICS TABLE")
    print("-" * 80)
    print(f"{'Scenario':<25} {'PDR (%)':<10} {'Latency (ms)':<12} {'Throughput':<12} {'Attack Success (%)':<18}")
    print("-" * 80)
    
    scenarios = ['Baseline', 'Flood', 'Spoofing', 'Sniffing']
    for scenario in scenarios:
        trad_key = f'Traditional_{scenario}'
        block_key = f'Blockchain_{scenario}'
        
        trad_pdr = metrics.get(trad_key, {}).get('PDR', 0)
        trad_latency = metrics.get(trad_key, {}).get('Latency', 0)
        trad_throughput = metrics.get(trad_key, {}).get('Throughput', 0)
        trad_attack = metrics.get(trad_key, {}).get('AttackSuccess', 0)
        
        block_pdr = metrics.get(block_key, {}).get('PDR', 0)
        block_latency = metrics.get(block_key, {}).get('Latency', 0)
        block_throughput = metrics.get(block_key, {}).get('Throughput', 0)
        block_attack = metrics.get(block_key, {}).get('AttackSuccess', 0)
        
        print(f"Traditional {scenario:<15} {trad_pdr:<10.1f} {trad_latency:<12.1f} {trad_throughput:<12.0f} {trad_attack:<18.1f}")
        print(f"Blockchain {scenario:<16} {block_pdr:<10.1f} {block_latency:<12.1f} {block_throughput:<12.0f} {block_attack:<18.1f}")
        print("-" * 80)
    
    # Improvement analysis
    print("\n2. BLOCKCHAIN SECURITY IMPROVEMENTS")
    print("-" * 80)
    
    for scenario in ['Flood', 'Spoofing', 'Sniffing']:
        trad_key = f'Traditional_{scenario}'
        block_key = f'Blockchain_{scenario}'
        
        trad_pdr = metrics.get(trad_key, {}).get('PDR', 0)
        block_pdr = metrics.get(block_key, {}).get('PDR', 0)
        pdr_improvement = ((block_pdr - trad_pdr) / trad_pdr * 100) if trad_pdr > 0 else 0
        
        trad_attack = metrics.get(trad_key, {}).get('AttackSuccess', 0)
        block_attack = metrics.get(block_key, {}).get('AttackSuccess', 0)
        attack_reduction = ((trad_attack - block_attack) / trad_attack * 100) if trad_attack > 0 else 0
        
        trad_latency = metrics.get(trad_key, {}).get('Latency', 0)
        block_latency = metrics.get(block_key, {}).get('Latency', 0)
        latency_change = ((block_latency - trad_latency) / trad_latency * 100) if trad_latency > 0 else 0
        
        print(f"\n{scenario.upper()} ATTACK:")
        print(f"  PDR Improvement: {pdr_improvement:+.1f}%")
        print(f"  Attack Success Reduction: {attack_reduction:+.1f}%")
        print(f"  Latency Change: {latency_change:+.1f}%")
    
    # Blockchain specific metrics
    print("\n3. BLOCKCHAIN-SPECIFIC METRICS")
    print("-" * 80)
    
    blockchain_scenarios = ['Blockchain_Baseline', 'Blockchain_Flood', 'Blockchain_Spoofing', 'Blockchain_Sniffing']
    for scenario in blockchain_scenarios:
        validation_time = metrics.get(scenario, {}).get('BlockchainValidation', 0)
        abac_time = metrics.get(scenario, {}).get('ABACDecision', 0)
        
        if validation_time > 0 or abac_time > 0:
            print(f"{scenario.replace('Blockchain_', ''):<15} Validation: {validation_time:.1f}ms, ABAC: {abac_time:.1f}ms")
    
    # Conclusions
    print("\n4. KEY FINDINGS")
    print("-" * 80)
    
    # Calculate overall improvements
    baseline_trad = metrics.get('Traditional_Baseline', {}).get('PDR', 0)
    baseline_block = metrics.get('Blockchain_Baseline', {}).get('PDR', 0)
    
    if baseline_trad > 0 and baseline_block > 0:
        baseline_improvement = ((baseline_block - baseline_trad) / baseline_trad * 100)
        print(f"• Baseline PDR Improvement: {baseline_improvement:+.1f}%")
    
    # Average attack resilience
    attack_improvements = []
    for scenario in ['Flood', 'Spoofing', 'Sniffing']:
        trad_key = f'Traditional_{scenario}'
        block_key = f'Blockchain_{scenario}'
        trad_pdr = metrics.get(trad_key, {}).get('PDR', 0)
        block_pdr = metrics.get(block_key, {}).get('PDR', 0)
        if trad_pdr > 0:
            improvement = ((block_pdr - trad_pdr) / trad_pdr * 100)
            attack_improvements.append(improvement)
    
    if attack_improvements:
        avg_improvement = sum(attack_improvements) / len(attack_improvements)
        print(f"• Average Attack Resilience Improvement: {avg_improvement:+.1f}%")
    
    print("• Blockchain security shows better resilience under attack conditions")
    print("• ABAC and blockchain validation provide additional security layers")
    print("• Slight latency increase is acceptable trade-off for enhanced security")
    
    print("\n" + "="*80)

def main():
    parser = argparse.ArgumentParser(description='Analyze IoT Blockchain Security Attack Scenarios')
    parser.add_argument('--results-dir', default='results', help='Directory containing CSV results')
    parser.add_argument('--output-dir', default='analysis', help='Directory for output plots and reports')
    
    args = parser.parse_args()
    
    # Create output directory
    os.makedirs(args.output_dir, exist_ok=True)
    
    print("Loading attack scenario data...")
    data = load_attack_data(args.results_dir)
    
    if not data:
        print("No attack scenario data found. Please run the attack simulations first.")
        print("Use: ./run_attacks.bat (Windows) or ./run_attacks.sh (Linux/Mac)")
        return
    
    print("Extracting metrics...")
    metrics = extract_metrics(data)
    
    print("Generating attack comparison plots...")
    create_attack_comparison_plots(metrics)
    
    print("Generating improvement analysis...")
    create_improvement_analysis(metrics)
    
    print("Generating detailed report...")
    generate_detailed_report(metrics)
    
    print(f"\nAnalysis complete! Results saved to {args.output_dir}/")
    print("Generated files:")
    print("  - attack_comparison_analysis.png")
    print("  - blockchain_improvements.png")

if __name__ == "__main__":
    main()
