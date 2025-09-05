package simulationiot;

import inet.networklayer.contract.IInterfaceTable;
import inet.linklayer.contract.IMacAddressTable;
import inet.nodes.inet.StandardHost;

//
// IoT Sensor Node - Generates periodic and event-driven data
// Based on thesis requirements for 10-50 sensor nodes
//
module IoTSensor extends StandardHost
{
    parameters:
        // Sensor configuration
        string sensorType = default("temperature"); // temperature, humidity, pressure, motion
        double dataGenerationInterval @unit(s) = default(5s); // Periodic data generation
        double eventDrivenProbability = default(0.1); // Probability of event-driven data
        int dataSize @unit(B) = default(64B); // Size of sensor data packet

        // Security attributes for ABAC
        string deviceRole = default("sensor"); // sensor, actuator, gateway
        string securityLevel = default("medium"); // low, medium, high
        string location = default("indoor"); // indoor, outdoor, critical

        // Attack simulation parameters
        bool vulnerableToSpoofing = default(true);
        bool vulnerableToSniffing = default(true);

        // Network configuration
        @display("i=device/sensor;bgb=711,685");

    gates:
        input ethg[];
        output ethg[];

    submodules:
        // Standard INET components
        interfaceTable: <default("InterfaceTable")> like IInterfaceTable {
            @display("p=349,298");
        }
        routingTable: <default("IPv4RoutingTable")> like IRoutingTable;
        networkLayer: <default("IPv4NetworkLayer")> like INetworkLayer {
            @display("p=471,317");
        }
        arp: <default("ARP")> like IARP {
            @display("p=559,282");
        }
        transportLayer: <default("TCP")> like ITransportLayer;
        application: IoTSensorApp {
            @display("p=139,193");
        }
    connections:
        // Standard INET connections
        for i=0..sizeof(ethg)-1 {
            ethg[i] <--> { @display("m=s"); } <--> networkLayer.ifOut[i];
            networkLayer.ifIn[i] <--> { @display("m=s"); } <--> ethg[i];
        }
}
