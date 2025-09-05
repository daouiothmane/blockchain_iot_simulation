//
// Cloud Backend Application - Receives and processes IoT data
// Based on thesis requirements for cloud backend services
//

#ifndef __SIMULATIONIOT_CLOUDBACKENDAPP_H_
#define __SIMULATIONIOT_CLOUDBACKENDAPP_H_

#include <omnetpp.h>
#include <string>
#include <vector>
#include <map>
#include "IoTData_m.h"

using namespace omnetpp;

class CloudBackendApp : public cSimpleModule
{
private:
    // Cloud configuration
    std::string cloudProvider;
    int storageCapacity;
    double processingPower;
    bool realTimeProcessing;
    bool batchProcessing;
    double processingDelay;
    bool analyticsEnabled;
    std::string analyticsType;
    double analyticsInterval;
    bool dataEncryption;
    bool accessLogging;
    std::string encryptionAlgorithm;
    
    // State variables
    cMessage* analyticsTimer;
    std::vector<IoTData*> receivedData;
    std::map<std::string, std::vector<IoTData*>> dataByType;
    
    // Statistics
    cOutVector dataProcessingLatency;
    cOutVector dataStorageRate;
    cOutVector analyticsProcessingTime;
    cOutVector cloudThroughput;
    cScalar totalDataReceived;
    cScalar totalDataProcessed;
    cScalar totalDataStored;
    cScalar totalAnalyticsRuns;
    
    // Data processing methods
    void processIoTData(IoTData* data);
    void storeData(IoTData* data);
    void runAnalytics();
    void encryptData(IoTData* data);
    void logDataAccess(IoTData* data);
    
    // Event handling
    void handleAnalyticsTimer();
    void handleMessage(cMessage* msg) override;
    
    // Statistics collection
    void recordProcessingStatistics(IoTData* data, simtime_t processingTime);
    
public:
    CloudBackendApp();
    virtual ~CloudBackendApp();
    
protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage* msg) override;
    virtual void finish() override;
};

#endif // __SIMULATIONIOT_CLOUDBACKENDAPP_H_
