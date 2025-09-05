//
// IoT Sensor Application Implementation
// Based on thesis requirements for IoT sensor communication
//

#include "IoTSensorApp.h"
#include "inet/common/ModuleAccess.h"
#include "inet/networklayer/common/L3AddressResolver.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"
#include "inet/transportlayer/contract/tcp/TcpSocket.h"

Define_Module(IoTSensorApp);

IoTSensorApp::IoTSensorApp() : 
    messageId(0), 
    sequenceNumber(0), 
    dataGenerationTimer(nullptr), 
    eventDrivenTimer(nullptr),
    rng(std::random_device{}()),
    eventDistribution(0.0, 1.0),
    sensorValueDistribution(0.0, 1.0)
{
}

IoTSensorApp::~IoTSensorApp()
{
    cancelAndDelete(dataGenerationTimer);
    cancelAndDelete(eventDrivenTimer);
}

void IoTSensorApp::initialize()
{
    // Get configuration parameters
    sensorType = par("sensorType").stringValue();
    dataGenerationInterval = par("dataGenerationInterval").doubleValue();
    eventDrivenProbability = par("eventDrivenProbability").doubleValue();
    dataSize = par("dataSize").intValue();
    deviceRole = par("deviceRole").stringValue();
    securityLevel = par("securityLevel").stringValue();
    location = par("location").stringValue();
    vulnerableToSpoofing = par("vulnerableToSpoofing").boolValue();
    vulnerableToSniffing = par("vulnerableToSniffing").boolValue();
    
    // Get network configuration
    gatewayAddress = par("gatewayAddress").stringValue();
    gatewayPort = par("gatewayPort").intValue();
    cloudAddress = par("cloudAddress").stringValue();
    cloudPort = par("cloudPort").intValue();
    
    // Initialize statistics
    dataGenerationRate.setName("dataGenerationRate");
    dataTransmissionLatency.setName("dataTransmissionLatency");
    packetDeliveryRatio.setName("packetDeliveryRatio");
    throughput.setName("throughput");
    totalDataGenerated.setName("totalDataGenerated");
    totalDataTransmitted.setName("totalDataTransmitted");
    totalDataLost.setName("totalDataLost");
    
    // Schedule initial data generation
    dataGenerationTimer = new cMessage("dataGenerationTimer");
    scheduleAt(simTime() + dataGenerationInterval, dataGenerationTimer);
    
    // Schedule event-driven data generation
    eventDrivenTimer = new cMessage("eventDrivenTimer");
    scheduleAt(simTime() + uniform(1.0, 10.0), eventDrivenTimer);
    
    EV << "IoT Sensor " << getFullName() << " initialized with type: " << sensorType << endl;
}

void IoTSensorApp::handleMessage(cMessage* msg)
{
    if (msg == dataGenerationTimer) {
        handleDataGenerationTimer();
    }
    else if (msg == eventDrivenTimer) {
        handleEventDrivenTimer();
    }
    else if (dynamic_cast<IoTData*>(msg)) {
        // Handle received IoT data (for multi-hop scenarios)
        IoTData* receivedData = check_and_cast<IoTData*>(msg);
        EV << "Received IoT data from: " << receivedData->getSourceId() << endl;
        delete receivedData;
    }
    else {
        delete msg;
    }
}

void IoTSensorApp::handleDataGenerationTimer()
{
    // Generate periodic sensor data
    IoTData* data = createSensorData();
    data->setDataType("periodic");
    
    simtime_t transmissionTime = simTime();
    sendSensorData(data);
    recordStatistics(data, transmissionTime);
    
    // Schedule next data generation
    scheduleAt(simTime() + dataGenerationInterval, dataGenerationTimer);
}

void IoTSensorApp::handleEventDrivenTimer()
{
    // Check if event-driven data should be generated
    if (eventDistribution(rng) < eventDrivenProbability) {
        IoTData* data = createSensorData();
        data->setDataType("event-driven");
        
        simtime_t transmissionTime = simTime();
        sendSensorData(data);
        recordStatistics(data, transmissionTime);
        
        EV << "Generated event-driven data at " << simTime() << endl;
    }
    
    // Schedule next event check
    scheduleAt(simTime() + uniform(1.0, 10.0), eventDrivenTimer);
}

double IoTSensorApp::generateSensorValue()
{
    double value = 0.0;
    
    if (sensorType == "temperature") {
        // Temperature in Celsius (20-30 degrees)
        value = 20.0 + sensorValueDistribution(rng) * 10.0;
    }
    else if (sensorType == "humidity") {
        // Humidity percentage (30-80%)
        value = 30.0 + sensorValueDistribution(rng) * 50.0;
    }
    else if (sensorType == "pressure") {
        // Pressure in hPa (1000-1020)
        value = 1000.0 + sensorValueDistribution(rng) * 20.0;
    }
    else if (sensorType == "motion") {
        // Motion detection (0 or 1)
        value = (sensorValueDistribution(rng) > 0.5) ? 1.0 : 0.0;
    }
    else {
        // Default random value
        value = sensorValueDistribution(rng) * 100.0;
    }
    
    return value;
}

IoTData* IoTSensorApp::createSensorData()
{
    IoTData* data = new IoTData();
    
    // Set message identification
    data->setMessageId(messageId++);
    data->setSequenceNumber(sequenceNumber++);
    data->setTimestamp(simTime());
    
    // Set source information
    data->setSourceId(getFullName());
    data->setSensorType(sensorType.c_str());
    data->setDeviceRole(deviceRole.c_str());
    data->setLocation(location.c_str());
    
    // Set data payload
    data->setSensorValue(generateSensorValue());
    data->setDataSize(dataSize);
    
    // Set security attributes
    data->setSecurityLevel(securityLevel.c_str());
    data->setEncrypted(true); // Assume data is encrypted
    
    // Set network information
    data->setSourceIP(getParentModule()->getSubmodule("networkLayer")->par("ip").stringValue());
    data->setSourcePort(8080);
    
    // Set Quality of Service
    data->setPriority(5); // Medium priority
    data->setReliability(0.95); // 95% reliability
    
    return data;
}

void IoTSensorApp::sendSensorData(IoTData* data)
{
    // Send to gateway first
    send(data, "out", 0);
    
    EV << "Sent sensor data: " << data->getSensorType() << " = " << data->getSensorValue() << endl;
}

void IoTSensorApp::recordStatistics(IoTData* data, simtime_t transmissionTime)
{
    // Record data generation rate
    dataGenerationRate.record(1.0 / dataGenerationInterval);
    
    // Record transmission latency (simplified)
    simtime_t latency = simTime() - transmissionTime;
    dataTransmissionLatency.record(latency.dbl() * 1000); // Convert to ms
    
    // Record throughput
    double throughputValue = (double)dataSize / latency.dbl();
    throughput.record(throughputValue);
    
    // Update scalar statistics
    totalDataGenerated.record(1);
    totalDataTransmitted.record(1);
}

void IoTSensorApp::finish()
{
    // Calculate final statistics
    double pdr = (totalDataTransmitted.dbl() / totalDataGenerated.dbl()) * 100.0;
    packetDeliveryRatio.record(pdr);
    
    EV << "IoT Sensor " << getFullName() << " finished:" << endl;
    EV << "  Total data generated: " << totalDataGenerated.dbl() << endl;
    EV << "  Total data transmitted: " << totalDataTransmitted.dbl() << endl;
    EV << "  Packet delivery ratio: " << pdr << "%" << endl;
}
