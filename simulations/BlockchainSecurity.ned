package simulationiot.simulations;

import simulationiot.IoTSensor;
import simulationiot.Attacker;
import simulationiot.SmartGateway;
import simulationiot.Switch;
import simulationiot.CloudBackend;

//
// Blockchain Security Scenario - Decentralized security with blockchain
// Based on thesis requirements for blockchain-integrated security
//
network BlockchainSecurity
{
    parameters:
        // Network configuration
        int numSensors = default(10);
        bool attackEnabled = default(false);
        string attackType = default("none");
        
        // Simulation parameters
        double simulationTime @unit(s) = default(600s);
        double dataGenerationInterval @unit(s) = default(5s);
        double attackStartTime @unit(s) = default(100s);
        double attackDuration @unit(s) = default(200s);
        
        // Blockchain security parameters
        bool tlsEnabled = default(true);
        bool pkiEnabled = default(true);
        bool firewallEnabled = default(true);
        bool abacEnabled = default(true); // Enabled for blockchain scenario
        bool blockchainEnabled = default(true); // Enabled for blockchain scenario
        
        // Blockchain parameters
        int blockchainValidators = default(3);
        double blockchainValidationDelay @unit(ms) = default(100ms);
        double blockGenerationTime @unit(s) = default(10s);
        
        // Attack parameters
        double floodRate @unit(packet/s) = default(1000packet/s);
        int floodPacketSize @unit(B) = default(1024B);
        string spoofedIdentity = default("sensor1");
        
        // Gateway processing
        double gatewayProcessingDelay @unit(ms) = default(100ms);
        double floodThreshold @unit(packet/s) = default(500packet/s);
        
        // Cloud backend
        bool realTimeProcessing = default(true);
        bool batchProcessing = default(true);
        double processingDelay @unit(ms) = default(50ms);
        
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
