package simulationiot.simulations;

import simulationiot.IoTSensor;
import simulationiot.Attacker;
import simulationiot.SmartGateway;
import simulationiot.Switch;
import simulationiot.CloudBackend;

//
// IoT Network Topology - Main simulation network
// Based on thesis requirements for IoT blockchain security simulation
// Supports both traditional and blockchain security scenarios
//
network IoTNetwork
{
    parameters:
        // Network configuration
        int numSensors = default(10); // Number of IoT sensors (10-50 as per thesis)
        bool blockchainEnabled = default(false); // Toggle between traditional and blockchain security
        bool attackEnabled = default(false); // Enable attack simulation
        string attackType = default("none"); // Type of attack to simulate
        
        // Simulation parameters
        double simulationTime @unit(s) = default(600s); // Simulation duration (600s as per thesis)
        double dataGenerationInterval @unit(s) = default(5s); // Sensor data generation interval
        double attackStartTime @unit(s) = default(100s); // When to start attacks
        double attackDuration @unit(s) = default(200s); // Attack duration
        
        // Security parameters
        bool tlsEnabled = default(true); // Enable TLS encryption
        bool pkiEnabled = default(true); // Enable PKI authentication
        bool firewallEnabled = default(true); // Enable firewall rules
        bool abacEnabled = default(true); // Enable ABAC authorization
        
        // Blockchain parameters
        int blockchainValidators = default(3); // Number of blockchain validators
        double blockchainValidationDelay @unit(ms) = default(100ms); // Blockchain validation delay
        double blockGenerationTime @unit(s) = default(10s); // Block generation time
        
        // Attack parameters
        double floodRate @unit(packet/s) = default(1000packet/s); // UDP flood rate
        int floodPacketSize @unit(B) = default(1024B); // Flood packet size
        string spoofedIdentity = default("sensor1"); // Identity to spoof
        
        // Gateway processing
        double gatewayProcessingDelay @unit(ms) = default(100ms); // Gateway processing delay
        double floodThreshold @unit(packet/s) = default(500packet/s); // Flood attack threshold
        
        // Cloud backend
        bool realTimeProcessing = default(true); // Enable real-time processing
        bool batchProcessing = default(true); // Enable batch processing
        double processingDelay @unit(ms) = default(50ms); // Cloud processing delay
        
        @display("bgb=800,600");
        
    submodules:
        // Network infrastructure
        switch: Switch {
            @display("p=400,300");
        }
        
        gateway: SmartGateway {
            blockchainEnabled = blockchainEnabled;
            tlsEnabled = tlsEnabled;
            pkiEnabled = pkiEnabled;
            firewallEnabled = firewallEnabled;
            abacEnabled = abacEnabled;
            blockchainValidators = blockchainValidators;
            blockchainValidationDelay = blockchainValidationDelay;
            blockGenerationTime = blockGenerationTime;
            gatewayProcessingDelay = gatewayProcessingDelay;
            floodThreshold = floodThreshold;
            @display("p=400,200");
        }
        
        cloud: CloudBackend {
            realTimeProcessing = realTimeProcessing;
            batchProcessing = batchProcessing;
            processingDelay = processingDelay;
            @display("p=400,100");
        }
        
        // IoT Sensors
        sensor[numSensors]: IoTSensor {
            sensorType = index < numSensors/3 ? "temperature" : 
                        index < 2*numSensors/3 ? "humidity" : "pressure";
            dataGenerationInterval = dataGenerationInterval;
            deviceRole = "sensor";
            securityLevel = index < numSensors/2 ? "medium" : "high";
            location = index < numSensors/2 ? "indoor" : "outdoor";
            @display("p=100,300");
        }
        
        // Attacker (if enabled)
        attacker: Attacker if attackEnabled {
            attackType = attackType;
            attackStartTime = attackStartTime;
            attackDuration = attackDuration;
            floodRate = floodRate;
            floodPacketSize = floodPacketSize;
            spoofedIdentity = spoofedIdentity;
            @display("p=700,300");
        }
        
    connections:
        // Connect sensors to switch
        for i=0..numSensors-1 {
            sensor[i].ethg++ <--> { @display("m=s"); } <--> switch.ethg[i];
        }
        
        // Connect switch to gateway
        switch.ethg[numSensors] <--> { @display("m=s"); } <--> gateway.ethg[0];
        
        // Connect gateway to cloud
        gateway.ethg[1] <--> { @display("m=s"); } <--> cloud.ethg[0];
        
        // Connect attacker to switch (if enabled)
        if attackEnabled {
            attacker.ethg[0] <--> { @display("m=s"); } <--> switch.ethg[numSensors+1];
        }
}
