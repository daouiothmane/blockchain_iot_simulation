package simulationiot;

import inet.networklayer.contract.IInterfaceTable;
import inet.linklayer.contract.IMacAddressTable;
import inet.nodes.ethernet.EtherSwitch;

//
// Network Switch - Aggregates traffic from IoT sensors
// Standard Ethernet switch for network connectivity
//
module Switch extends EtherSwitch
{
    parameters:
        // Switch configuration
        int numPorts = default(16); // Number of switch ports
        double switchingDelay @unit(ms) = default(0.1ms); // Switching delay
        bool learningEnabled = default(true); // Enable MAC address learning
        
        // Traffic aggregation
        bool trafficAggregationEnabled = default(true); // Enable traffic aggregation
        double aggregationInterval @unit(ms) = default(100ms); // Aggregation interval
        
        // Network configuration
        @display("i=device/switch");
        
    gates:
        input ethg[numPorts];
        output ethg[numPorts];
        
    submodules:
        // Standard INET components
        interfaceTable: <default("InterfaceTable")> like IInterfaceTable;
        macTable: <default("MacAddressTable")> like IMacAddressTable;
        relayUnit: <default("EtherMacRelayUnit")> like IEtherMacRelayUnit;
        
    connections:
        // Standard INET connections
        for i=0..numPorts-1 {
            ethg[i] <--> { @display("m=s"); } <--> relayUnit.ifIn[i];
            relayUnit.ifOut[i] <--> { @display("m=s"); } <--> ethg[i];
        }
}
