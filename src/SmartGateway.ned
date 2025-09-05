package simulationiot;

import inet.networklayer.contract.IInterfaceTable;
import inet.linklayer.contract.IMacAddressTable;
import inet.nodes.inet.Router;

//
// Smart Gateway - Handles security, filtering, and blockchain integration
// Implements both traditional (TLS/PKI) and blockchain-based security
// Based on thesis requirements for centralized vs decentralized security
//
module SmartGateway extends Router
{
    parameters:
        // Security mode configuration
        bool blockchainEnabled = default(false); // Toggle between traditional and blockchain security
        bool tlsEnabled = default(true); // Enable TLS encryption
        bool pkiEnabled = default(true); // Enable PKI authentication
        bool firewallEnabled = default(true); // Enable firewall rules
        
        // Processing delays
        double gatewayProcessingDelay @unit(ms) = default(100ms); // Gateway processing time
        double blockchainValidationDelay @unit(ms) = default(100ms); // Blockchain transaction validation
        
        // ABAC (Attribute-Based Access Control) configuration
        string abacPolicyFile = default("abac_policy.xml"); // ABAC policy file
        bool abacEnabled = default(true); // Enable ABAC enforcement
        
        // Blockchain configuration
        int blockchainValidators = default(3); // Number of blockchain validators
        string consensusAlgorithm = default("PBFT"); // Consensus algorithm (PBFT for thesis)
        double blockGenerationTime @unit(s) = default(10s); // Block generation interval
        
        // Attack detection
        bool attackDetectionEnabled = default(true); // Enable attack detection
        double floodThreshold @unit(packet/s) = default(500packet/s); // Flood attack threshold
        bool spoofingDetectionEnabled = default(true); // Enable spoofing detection
        
        // Network configuration
        @display("i=device/gateway");
        
    gates:
        input ethg[];
        output ethg[];
        
    submodules:
        // Standard INET components
        interfaceTable: <default("InterfaceTable")> like IInterfaceTable;
        routingTable: <default("IPv4RoutingTable")> like IRoutingTable;
        networkLayer: <default("IPv4NetworkLayer")> like INetworkLayer;
        arp: <default("ARP")> like IARP;
        transportLayer: <default("TCP")> like ITransportLayer;
        application: SmartGatewayApp;
        
        // Blockchain validators (if blockchain enabled)
        validator[blockchainValidators]: BlockchainValidator if blockchainEnabled;
        
    connections:
        // Standard INET connections
        for i=0..sizeof(ethg)-1 {
            ethg[i] <--> { @display("m=s"); } <--> networkLayer.ifOut[i];
            networkLayer.ifIn[i] <--> { @display("m=s"); } <--> ethg[i];
        }
        
        // Blockchain validator connections (if enabled)
        if blockchainEnabled {
            for i=0..blockchainValidators-1 {
                application.validatorOut[i] <--> validator[i].gateIn;
                validator[i].gateOut <--> application.validatorIn[i];
            }
        }
}
