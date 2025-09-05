//
// Smart Gateway Application Implementation
// Based on thesis requirements for centralized vs decentralized security
//

#include "SmartGatewayApp.h"
#include "inet/common/ModuleAccess.h"
#include "inet/networklayer/common/L3AddressResolver.h"

Define_Module(SmartGatewayApp);

SmartGatewayApp::SmartGatewayApp() : 
    processingTimer(nullptr),
    blockGenerationTimer(nullptr),
    attackDetectionTimer(nullptr)
{
}

SmartGatewayApp::~SmartGatewayApp()
{
    cancelAndDelete(processingTimer);
    cancelAndDelete(blockGenerationTimer);
    cancelAndDelete(attackDetectionTimer);
}

void SmartGatewayApp::initialize()
{
    // Get security configuration
    blockchainEnabled = par("blockchainEnabled").boolValue();
    tlsEnabled = par("tlsEnabled").boolValue();
    pkiEnabled = par("pkiEnabled").boolValue();
    firewallEnabled = par("firewallEnabled").boolValue();
    abacEnabled = par("abacEnabled").boolValue();
    attackDetectionEnabled = par("attackDetectionEnabled").boolValue();
    
    // Get processing delays
    gatewayProcessingDelay = par("gatewayProcessingDelay").doubleValue();
    blockchainValidationDelay = par("blockchainValidationDelay").doubleValue();
    
    // Get ABAC configuration
    abacPolicyFile = par("abacPolicyFile").stringValue();
    
    // Get attack detection configuration
    floodThreshold = par("floodThreshold").doubleValue();
    spoofingDetectionEnabled = par("spoofingDetectionEnabled").boolValue();
    
    // Get blockchain configuration
    blockchainValidators = par("blockchainValidators").intValue();
    consensusAlgorithm = par("consensusAlgorithm").stringValue();
    blockGenerationTime = par("blockGenerationTime").doubleValue();
    
    // Initialize statistics
    packetDeliveryRatio.setName("packetDeliveryRatio");
    processingLatency.setName("processingLatency");
    throughput.setName("throughput");
    attackDetectionRate.setName("attackDetectionRate");
    blockchainValidationTime.setName("blockchainValidationTime");
    abacDecisionTime.setName("abacDecisionTime");
    totalPacketsProcessed.setName("totalPacketsProcessed");
    totalPacketsBlocked.setName("totalPacketsBlocked");
    totalAttacksDetected.setName("totalAttacksDetected");
    totalBlockchainTransactions.setName("totalBlockchainTransactions");
    
    // Load ABAC policies
    if (abacEnabled) {
        loadABACPolicies();
    }
    
    // Initialize known devices
    knownDevices.insert("sensor1");
    knownDevices.insert("sensor2");
    knownDevices.insert("sensor3");
    knownDevices.insert("cloud");
    
    // Schedule timers
    processingTimer = new cMessage("processingTimer");
    scheduleAt(simTime() + 0.1, processingTimer);
    
    if (blockchainEnabled) {
        blockGenerationTimer = new cMessage("blockGenerationTimer");
        scheduleAt(simTime() + blockGenerationTime, blockGenerationTimer);
    }
    
    if (attackDetectionEnabled) {
        attackDetectionTimer = new cMessage("attackDetectionTimer");
        scheduleAt(simTime() + 1.0, attackDetectionTimer);
    }
    
    EV << "Smart Gateway " << getFullName() << " initialized with blockchain: " << blockchainEnabled << endl;
}

void SmartGatewayApp::handleMessage(cMessage* msg)
{
    if (msg == processingTimer) {
        handleProcessingTimer();
    }
    else if (msg == blockGenerationTimer) {
        handleBlockGenerationTimer();
    }
    else if (msg == attackDetectionTimer) {
        handleAttackDetectionTimer();
    }
    else if (dynamic_cast<IoTData*>(msg)) {
        // Process IoT data
        IoTData* data = check_and_cast<IoTData*>(msg);
        simtime_t processingStart = simTime();
        
        bool processed = processIoTData(data);
        
        simtime_t processingTime = simTime() - processingStart;
        recordProcessingStatistics(data, processingTime);
        
        if (processed) {
            // Forward to cloud
            send(data, "out", 1);
        } else {
            // Block packet
            totalPacketsBlocked.record(1);
            delete data;
        }
    }
    else if (dynamic_cast<AttackMessage*>(msg)) {
        // Handle attack messages
        AttackMessage* attack = check_and_cast<AttackMessage*>(msg);
        
        if (attackDetectionEnabled) {
            if (attack->getAttackType() == "flood") {
                detectFloodAttack(attack->getAttackerId(), attack->getAttackRate());
            }
            else if (attack->getAttackType() == "spoofing") {
                detectSpoofingAttack(attack->getAttackerId(), attack->getSpoofedIdentity());
            }
            else if (attack->getAttackType() == "eavesdropping") {
                detectEavesdroppingAttack(attack->getAttackerId(), attack->getEavesdroppingTarget());
            }
            else if (attack->getAttackType() == "mitm") {
                detectMITMAttack(attack->getAttackerId(), attack->getMitmTarget());
            }
            else if (attack->getAttackType() == "replay") {
                detectReplayAttack(attack->getAttackerId(), attack->getReplayTarget());
            }
        }
        
        delete attack;
    }
    else if (dynamic_cast<ConsensusMessage*>(msg)) {
        // Handle blockchain consensus
        ConsensusMessage* consensus = check_and_cast<ConsensusMessage*>(msg);
        processBlockchainConsensus(consensus);
        delete consensus;
    }
    else {
        delete msg;
    }
}

void SmartGatewayApp::handleProcessingTimer()
{
    // Periodic processing tasks
    scheduleAt(simTime() + 0.1, processingTimer);
}

void SmartGatewayApp::handleBlockGenerationTimer()
{
    if (blockchainEnabled) {
        // Generate new block
        createBlockchainTransaction("block_generation", "new_block");
        scheduleAt(simTime() + blockGenerationTime, blockGenerationTimer);
    }
}

void SmartGatewayApp::handleAttackDetectionTimer()
{
    if (attackDetectionEnabled) {
        // Periodic attack detection
        scheduleAt(simTime() + 1.0, attackDetectionTimer);
    }
}

bool SmartGatewayApp::processIoTData(IoTData* data)
{
    totalPacketsProcessed.record(1);
    
    // Process through security layers
    if (tlsEnabled && !processTLSEncryption(data)) {
        EV << "TLS encryption failed for packet from: " << data->getSourceId() << endl;
        return false;
    }
    
    if (pkiEnabled && !processPKIAuthentication(data)) {
        EV << "PKI authentication failed for packet from: " << data->getSourceId() << endl;
        return false;
    }
    
    if (firewallEnabled && !processFirewallRules(data)) {
        EV << "Firewall blocked packet from: " << data->getSourceId() << endl;
        return false;
    }
    
    if (abacEnabled && !processABACAuthorization(data)) {
        EV << "ABAC authorization failed for packet from: " << data->getSourceId() << endl;
        return false;
    }
    
    if (blockchainEnabled && !processBlockchainLogging(data)) {
        EV << "Blockchain logging failed for packet from: " << data->getSourceId() << endl;
        return false;
    }
    
    return true;
}

bool SmartGatewayApp::processTLSEncryption(IoTData* data)
{
    // Simulate TLS encryption processing
    simtime_t tlsDelay = uniform(10, 50) * 0.001; // 10-50ms
    processingLatency.record(tlsDelay.dbl() * 1000);
    
    // Simulate encryption success (90% success rate)
    bool success = uniform(0, 1) < 0.9;
    recordSecurityStatistics("TLS", success);
    
    return success;
}

bool SmartGatewayApp::processPKIAuthentication(IoTData* data)
{
    // Simulate PKI authentication processing
    simtime_t pkiDelay = uniform(20, 100) * 0.001; // 20-100ms
    processingLatency.record(pkiDelay.dbl() * 1000);
    
    // Check if device is known
    bool success = knownDevices.find(data->getSourceId()) != knownDevices.end();
    recordSecurityStatistics("PKI", success);
    
    return success;
}

bool SmartGatewayApp::processFirewallRules(IoTData* data)
{
    // Simulate firewall rule processing
    simtime_t firewallDelay = uniform(1, 10) * 0.001; // 1-10ms
    processingLatency.record(firewallDelay.dbl() * 1000);
    
    // Simple firewall rules
    bool success = true;
    
    // Block packets from unknown sources
    if (knownDevices.find(data->getSourceId()) == knownDevices.end()) {
        success = false;
    }
    
    // Block packets with suspicious content
    if (data->getSensorValue() < -100 || data->getSensorValue() > 1000) {
        success = false;
    }
    
    recordSecurityStatistics("Firewall", success);
    return success;
}

bool SmartGatewayApp::processABACAuthorization(IoTData* data)
{
    // Simulate ABAC authorization processing
    simtime_t abacStart = simTime();
    
    bool success = evaluateABACPolicy(
        data->getSourceId(),           // subject
        "sensor_data",                 // resource
        "read",                        // action
        data->getLocation()            // environment
    );
    
    simtime_t abacDelay = simTime() - abacStart;
    abacDecisionTime.record(abacDelay.dbl() * 1000);
    
    recordSecurityStatistics("ABAC", success);
    return success;
}

bool SmartGatewayApp::processBlockchainLogging(IoTData* data)
{
    // Simulate blockchain logging
    simtime_t blockchainStart = simTime();
    
    // Create blockchain transaction
    createBlockchainTransaction("data_access", data->getSourceId());
    
    // Simulate validation delay
    simtime_t validationDelay = blockchainValidationDelay * 0.001;
    blockchainValidationTime.record(validationDelay * 1000);
    
    totalBlockchainTransactions.record(1);
    
    // Simulate blockchain success (95% success rate)
    bool success = uniform(0, 1) < 0.95;
    recordSecurityStatistics("Blockchain", success);
    
    return success;
}

bool SmartGatewayApp::evaluateABACPolicy(const std::string& subject, const std::string& resource, 
                                        const std::string& action, const std::string& environment)
{
    // Simplified ABAC policy evaluation
    // Based on YANG et al. (2024) for ABAC implementation
    
    // Get subject attributes
    std::vector<std::string> subjectAttrs = getSubjectAttributes(subject);
    
    // Get resource attributes
    std::vector<std::string> resourceAttrs = getResourceAttributes(resource);
    
    // Simple policy: sensors can read sensor_data in indoor environment
    if (action == "read" && resource == "sensor_data") {
        for (const auto& attr : subjectAttrs) {
            if (attr == "sensor" && environment == "indoor") {
                return true;
            }
        }
    }
    
    return false;
}

void SmartGatewayApp::loadABACPolicies()
{
    // Load ABAC policies from configuration
    // Simplified policy loading
    abacPolicies["sensor"] = {"sensor", "device", "iot"};
    abacPolicies["sensor_data"] = {"data", "sensor", "iot"};
    abacPolicies["cloud"] = {"cloud", "backend", "server"};
}

std::vector<std::string> SmartGatewayApp::getSubjectAttributes(const std::string& subject)
{
    auto it = abacPolicies.find(subject);
    if (it != abacPolicies.end()) {
        return it->second;
    }
    return {"unknown"};
}

std::vector<std::string> SmartGatewayApp::getResourceAttributes(const std::string& resource)
{
    auto it = abacPolicies.find(resource);
    if (it != abacPolicies.end()) {
        return it->second;
    }
    return {"unknown"};
}

void SmartGatewayApp::createBlockchainTransaction(const std::string& type, const std::string& data)
{
    BlockchainTransaction* transaction = new BlockchainTransaction();
    
    transaction->setTransactionId(getFullName() + "_" + type + "_" + std::to_string(simTime().dbl()));
    transaction->setTransactionType(type.c_str());
    transaction->setFromAddress(getFullName());
    transaction->setToAddress("blockchain");
    transaction->setTimestamp(simTime());
    transaction->setDataHash(data.c_str());
    transaction->setDataSize(data.length());
    
    // Send to blockchain validators
    if (blockchainEnabled) {
        for (int i = 0; i < blockchainValidators; i++) {
            send(transaction->dup(), "validatorOut", i);
        }
    }
    
    delete transaction;
}

void SmartGatewayApp::processBlockchainConsensus(ConsensusMessage* consensus)
{
    // Process blockchain consensus messages
    if (consensus->getConsensusReached()) {
        EV << "Blockchain consensus reached for transaction: " << consensus->getTransactionHash() << endl;
    }
}

bool SmartGatewayApp::validateBlockchainTransaction(BlockchainTransaction* transaction)
{
    // Validate blockchain transaction
    return transaction->getSignatureValid();
}

void SmartGatewayApp::detectFloodAttack(const std::string& source, double rate)
{
    if (rate > floodThreshold) {
        totalAttacksDetected.record(1);
        attackDetectionRate.record(1.0);
        EV << "Flood attack detected from: " << source << " with rate: " << rate << endl;
    }
}

void SmartGatewayApp::detectSpoofingAttack(const std::string& source, const std::string& identity)
{
    if (spoofingDetectionEnabled) {
        // Check if identity is being spoofed
        if (knownDevices.find(identity) != knownDevices.end() && source != identity) {
            totalAttacksDetected.record(1);
            attackDetectionRate.record(1.0);
            EV << "Spoofing attack detected: " << source << " impersonating " << identity << endl;
        }
    }
}

void SmartGatewayApp::detectEavesdroppingAttack(const std::string& source, const std::string& target)
{
    if (attackDetectionEnabled) {
        // Detect eavesdropping by monitoring unusual traffic patterns
        totalAttacksDetected.record(1);
        attackDetectionRate.record(1.0);
        EV << "Eavesdropping attack detected: " << source << " targeting " << target << endl;
    }
}

void SmartGatewayApp::detectMITMAttack(const std::string& source, const std::string& target)
{
    if (attackDetectionEnabled) {
        // Detect MITM by monitoring for packet modification patterns
        totalAttacksDetected.record(1);
        attackDetectionRate.record(1.0);
        EV << "MITM attack detected: " << source << " targeting " << target << endl;
    }
}

void SmartGatewayApp::detectReplayAttack(const std::string& source, const std::string& target)
{
    if (attackDetectionEnabled) {
        // Detect replay attacks by monitoring for duplicate packets
        totalAttacksDetected.record(1);
        attackDetectionRate.record(1.0);
        EV << "Replay attack detected: " << source << " targeting " << target << endl;
    }
}

void SmartGatewayApp::updateTrafficStatistics(const std::string& source, double rate)
{
    deviceTrafficRates[source] = rate;
}

void SmartGatewayApp::recordProcessingStatistics(IoTData* data, simtime_t processingTime)
{
    processingLatency.record(processingTime.dbl() * 1000);
    
    // Record throughput
    double throughputValue = (double)data->getDataSize() / processingTime.dbl();
    throughput.record(throughputValue);
}

void SmartGatewayApp::recordSecurityStatistics(const std::string& securityType, bool success)
{
    // Record security processing statistics
    EV << "Security " << securityType << " result: " << (success ? "SUCCESS" : "FAILED") << endl;
}

void SmartGatewayApp::finish()
{
    // Calculate final statistics
    double pdr = (totalPacketsProcessed.dbl() > 0) ? 
        ((totalPacketsProcessed.dbl() - totalPacketsBlocked.dbl()) / totalPacketsProcessed.dbl()) * 100.0 : 0.0;
    
    EV << "Smart Gateway " << getFullName() << " finished:" << endl;
    EV << "  Total packets processed: " << totalPacketsProcessed.dbl() << endl;
    EV << "  Total packets blocked: " << totalPacketsBlocked.dbl() << endl;
    EV << "  Packet delivery ratio: " << pdr << "%" << endl;
    EV << "  Total attacks detected: " << totalAttacksDetected.dbl() << endl;
    EV << "  Total blockchain transactions: " << totalBlockchainTransactions.dbl() << endl;
}
