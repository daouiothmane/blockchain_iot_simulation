//
// Cloud Backend Application Implementation
// Based on thesis requirements for cloud backend services
//

#include "CloudBackendApp.h"

Define_Module(CloudBackendApp);

CloudBackendApp::CloudBackendApp() : 
    analyticsTimer(nullptr)
{
}

CloudBackendApp::~CloudBackendApp()
{
    cancelAndDelete(analyticsTimer);
    
    // Clean up received data
    for (auto data : receivedData) {
        delete data;
    }
    for (auto& pair : dataByType) {
        for (auto data : pair.second) {
            delete data;
        }
    }
}

void CloudBackendApp::initialize()
{
    // Get configuration parameters
    cloudProvider = par("cloudProvider").stringValue();
    storageCapacity = par("storageCapacity").intValue();
    processingPower = par("processingPower").doubleValue();
    realTimeProcessing = par("realTimeProcessing").boolValue();
    batchProcessing = par("batchProcessing").boolValue();
    processingDelay = par("processingDelay").doubleValue();
    analyticsEnabled = par("analyticsEnabled").boolValue();
    analyticsType = par("analyticsType").stringValue();
    analyticsInterval = par("analyticsInterval").doubleValue();
    dataEncryption = par("dataEncryption").boolValue();
    accessLogging = par("accessLogging").boolValue();
    encryptionAlgorithm = par("encryptionAlgorithm").stringValue();
    
    // Initialize statistics
    dataProcessingLatency.setName("dataProcessingLatency");
    dataStorageRate.setName("dataStorageRate");
    analyticsProcessingTime.setName("analyticsProcessingTime");
    cloudThroughput.setName("cloudThroughput");
    totalDataReceived.setName("totalDataReceived");
    totalDataProcessed.setName("totalDataProcessed");
    totalDataStored.setName("totalDataStored");
    totalAnalyticsRuns.setName("totalAnalyticsRuns");
    
    // Schedule analytics timer
    if (analyticsEnabled) {
        analyticsTimer = new cMessage("analyticsTimer");
        scheduleAt(simTime() + analyticsInterval, analyticsTimer);
    }
    
    EV << "Cloud Backend " << getFullName() << " initialized with provider: " << cloudProvider << endl;
}

void CloudBackendApp::handleMessage(cMessage* msg)
{
    if (msg == analyticsTimer) {
        handleAnalyticsTimer();
    }
    else if (dynamic_cast<IoTData*>(msg)) {
        // Process IoT data
        IoTData* data = check_and_cast<IoTData*>(msg);
        simtime_t processingStart = simTime();
        
        processIoTData(data);
        
        simtime_t processingTime = simTime() - processingStart;
        recordProcessingStatistics(data, processingTime);
        
        totalDataReceived.record(1);
    }
    else {
        delete msg;
    }
}

void CloudBackendApp::handleAnalyticsTimer()
{
    if (analyticsEnabled) {
        runAnalytics();
        scheduleAt(simTime() + analyticsInterval, analyticsTimer);
    }
}

void CloudBackendApp::processIoTData(IoTData* data)
{
    totalDataProcessed.record(1);
    
    // Encrypt data if required
    if (dataEncryption) {
        encryptData(data);
    }
    
    // Log data access if required
    if (accessLogging) {
        logDataAccess(data);
    }
    
    // Store data
    storeData(data);
    
    // Real-time processing
    if (realTimeProcessing) {
        // Simulate real-time processing delay
        simtime_t realTimeDelay = processingDelay * 0.001;
        dataProcessingLatency.record(realTimeDelay * 1000);
    }
    
    // Batch processing
    if (batchProcessing) {
        // Add to batch for later processing
        receivedData.push_back(data->dup());
    }
    
    EV << "Processed IoT data from: " << data->getSourceId() << 
        " type: " << data->getSensorType() << " value: " << data->getSensorValue() << endl;
}

void CloudBackendApp::storeData(IoTData* data)
{
    // Store data by type
    std::string dataType = data->getSensorType();
    if (dataByType.find(dataType) == dataByType.end()) {
        dataByType[dataType] = std::vector<IoTData*>();
    }
    dataByType[dataType].push_back(data->dup());
    
    totalDataStored.record(1);
    dataStorageRate.record(1.0);
    
    EV << "Stored data of type: " << dataType << endl;
}

void CloudBackendApp::runAnalytics()
{
    if (!analyticsEnabled) {
        return;
    }
    
    simtime_t analyticsStart = simTime();
    
    // Run analytics on stored data
    for (auto& pair : dataByType) {
        std::string dataType = pair.first;
        std::vector<IoTData*>& data = pair.second;
        
        if (data.empty()) {
            continue;
        }
        
        // Calculate statistics
        double sum = 0.0;
        double min = data[0]->getSensorValue();
        double max = data[0]->getSensorValue();
        
        for (auto d : data) {
            double value = d->getSensorValue();
            sum += value;
            min = std::min(min, value);
            max = std::max(max, value);
        }
        
        double average = sum / data.size();
        
        EV << "Analytics for " << dataType << ": avg=" << average << 
            " min=" << min << " max=" << max << " count=" << data.size() << endl;
    }
    
    simtime_t analyticsTime = simTime() - analyticsStart;
    analyticsProcessingTime.record(analyticsTime.dbl() * 1000);
    totalAnalyticsRuns.record(1);
}

void CloudBackendApp::encryptData(IoTData* data)
{
    // Simulate data encryption
    data->setEncrypted(true);
    EV << "Encrypted data from: " << data->getSourceId() << endl;
}

void CloudBackendApp::logDataAccess(IoTData* data)
{
    // Simulate access logging
    EV << "Logged access to data from: " << data->getSourceId() << 
        " at " << simTime() << endl;
}

void CloudBackendApp::recordProcessingStatistics(IoTData* data, simtime_t processingTime)
{
    dataProcessingLatency.record(processingTime.dbl() * 1000);
    
    // Record throughput
    double throughput = (double)data->getDataSize() / processingTime.dbl();
    cloudThroughput.record(throughput);
}

void CloudBackendApp::finish()
{
    EV << "Cloud Backend " << getFullName() << " finished:" << endl;
    EV << "  Total data received: " << totalDataReceived.dbl() << endl;
    EV << "  Total data processed: " << totalDataProcessed.dbl() << endl;
    EV << "  Total data stored: " << totalDataStored.dbl() << endl;
    EV << "  Total analytics runs: " << totalAnalyticsRuns.dbl() << endl;
    EV << "  Data types stored: " << dataByType.size() << endl;
}
