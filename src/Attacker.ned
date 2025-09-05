package simulationiot;

import inet.networklayer.contract.IInterfaceTable;
import inet.linklayer.contract.IMacAddressTable;
import inet.nodes.inet.StandardHost;

//
// Attacker Node - Launches various attacks on IoT network
// Implements UDP flood, spoofing, and packet sniffing attacks
// Based on thesis attack models
//
module Attacker extends StandardHost
{
    parameters:
        // Attack configuration
        string attackType = default("none"); // none, flood, spoofing, sniffing, combined
        double attackStartTime @unit(s) = default(100s); // When to start attacks
        double attackDuration @unit(s) = default(200s); // How long to attack

        // UDP Flood parameters
        double floodRate @unit(packet/s) = default(1000packet/s); // Packets per second
        int floodPacketSize @unit(B) = default(1024B); // Size of flood packets
        string floodTarget = default("gateway"); // Target for flood attack

        // Spoofing parameters
        string spoofedIdentity = default("sensor1"); // Identity to impersonate
        double spoofingInterval @unit(s) = default(10s); // Interval between spoofing attempts

        // Sniffing parameters
        bool passiveSniffing = default(true); // Only intercept, don't modify
        bool activeSniffing = default(false); // Intercept and modify packets

        // Network configuration
        @display("i=device/attacker;bgb=704,427");

    gates:
        input ethg[];
        output ethg[];

    submodules:
        // Standard INET components
        interfaceTable: <default("InterfaceTable")> like IInterfaceTable {
            @display("p=31,250");
        }
        routingTable: <default("IPv4RoutingTable")> like IRoutingTable {
            @display("p=210,227");
        }
        networkLayer: <default("IPv4NetworkLayer")> like INetworkLayer {
            @display("p=510,47");
        }
        arp: <default("ARP")> like IARP;
        transportLayer: <default("UDP")> like ITransportLayer {
            @display("p=380,227");
        }
        application: AttackerApp {
            @display("p=79,109");
        }
    connections:
        // Standard INET connections
        for i=0..sizeof(ethg)-1 {
            ethg[i] <--> { @display("m=s"); } <--> networkLayer.ifOut[i];
            networkLayer.ifIn[i] <--> { @display("m=s"); } <--> ethg[i];
        }
}
