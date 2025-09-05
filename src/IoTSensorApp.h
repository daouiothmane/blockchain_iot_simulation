//
// IoT Sensor Application - Generates and sends sensor data
// Based on thesis requirements for IoT sensor communication
// Implements periodic and event-driven data generation
//

#ifndef __SIMULATIONIOT_IOTSENSORAPP_H_
#define __SIMULATIONIOT_IOTSENSORAPP_H_

#include <omnetpp.h>
#include <string>
#include <random>
#include "IoTData_m.h"

using namespace omnetpp;

class IoTSensorApp : public cSimpleModule
{
private:
    // Configuration parameters
    std::string sensorType;
    double dataGenerationInterval;
    double eventDrivenProbability;
    int dataSize;
    std::string deviceRole;
    std::string securityLevel;
    std::string location;
    bool vulnerableToSpoofing;
    bool vulnerableToSniffing;
    
    // Network configuration
    std::string gatewayAddress;
    int gatewayPort;
    std::string cloudAddress;
    int cloudPort;
    
    // State variables
    int messageId;
    int sequenceNumber;
    cMessage* dataGenerationTimer;
    cMessage* eventDrivenTimer;
    
    // Statistics
    cOutVector dataGenerationRate;
    cOutVector dataTransmissionLatency;
    cOutVector packetDeliveryRatio;
    cOutVector throughput;
    cScalar totalDataGenerated;
    cScalar totalDataTransmitted;
    cScalar totalDataLost;
    
    // Random number generation
    std::mt19937 rng;
    std::uniform_real_distribution<double> eventDistribution;
    std::normal_distribution<double> sensorValueDistribution;
    
    // Sensor data generation
    double generateSensorValue();
    IoTData* createSensorData();
    void sendSensorData(IoTData* data);
    
    // Event handling
    void handleDataGenerationTimer();
    void handleEventDrivenTimer();
    void handleMessage(cMessage* msg) override;
    
    // Statistics collection
    void recordStatistics(IoTData* data, simtime_t transmissionTime);
    
public:
    IoTSensorApp();
    virtual ~IoTSensorApp();
    
protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage* msg) override;
    virtual void finish() override;
};

#endif // __SIMULATIONIOT_IOTSENSORAPP_H_
