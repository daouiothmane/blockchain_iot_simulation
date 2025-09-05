package simulationiot;

import inet.networklayer.contract.IInterfaceTable;
import inet.linklayer.contract.IMacAddressTable;
import inet.nodes.inet.StandardHost;

//
// Cloud Backend - Receives and stores IoT data, performs analytics
// Handles data storage, processing, and provides services to IoT network
//
module CloudBackend extends StandardHost
{
    parameters:
        // Cloud configuration
        string cloudProvider = default("aws"); // Cloud provider (aws, azure, gcp)
        int storageCapacity @unit(GB) = default(1000GB); // Storage capacity
        double processingPower @unit(GHz) = default(2.4GHz); // Processing power

        // Data processing
        bool realTimeProcessing = default(true); // Enable real-time data processing
        bool batchProcessing = default(true); // Enable batch data processing
        double processingDelay @unit(ms) = default(50ms); // Data processing delay

        // Analytics
        bool analyticsEnabled = default(true); // Enable data analytics
        string analyticsType = default("basic"); // basic, advanced, ml
        double analyticsInterval @unit(s) = default(60s); // Analytics processing interval

        // Security
        bool dataEncryption = default(true); // Encrypt stored data
        bool accessLogging = default(true); // Log data access
        string encryptionAlgorithm = default("AES-256"); // Encryption algorithm

        // Network configuration
        @display("i=device/cloud;bgb=564,343");

    gates:
        input ethg[];
        output ethg[];

    submodules:
        // Standard INET components
        interfaceTable: <default("InterfaceTable")> like IInterfaceTable {
            @display("p=311,159");
        }
        routingTable: <default("IPv4RoutingTable")> like IRoutingTable {
            @display("p=249,23");
        }
        networkLayer: <default("IPv4NetworkLayer")> like INetworkLayer {
            @display("p=418,149");
        }
        arp: <default("ARP")> like IARP {
            @display("p=540,89");
        }
        transportLayer: <default("TCP")> like ITransportLayer {
            @display("p=301,236");
        }
        application: CloudBackendApp {

            @display("p=117,110");
        }
        // Cloud services
        dataStorage: DataStorage {
            @display("p=26,198");
        }
        analytics: Analytics {
            @display("p=117,216");
        }
        security: CloudSecurity {

            @display("p=197,198");
        }
    connections:
        // Standard INET connections
        for i=0..sizeof(ethg)-1 {
            ethg[i] <--> { @display("m=s"); } <--> networkLayer.ifOut[i];
            networkLayer.ifIn[i] <--> { @display("m=s"); } <--> ethg[i];
        }

        // Cloud service connections
        application.storageOut <--> dataStorage.storageIn;
        dataStorage.storageOut <--> application.storageIn;
        application.analyticsOut <--> analytics.analyticsIn;
        analytics.analyticsOut <--> application.analyticsIn;
        application.securityOut <--> security.securityIn;
        security.securityOut <--> application.securityIn;
}
