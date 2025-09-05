//
// Smart Gateway Application - Handles security, filtering, and blockchain integration
// Based on thesis requirements for centralized vs decentralized security
// Implements both traditional (TLS/PKI) and blockchain-based security
//

#ifndef __SIMULATIONIOT_SMARTGATEWAYAPP_H_
#define __SIMULATIONIOT_SMARTGATEWAYAPP_H_

#include <omnetpp.h>
#include <string>
#include <vector>
#include <map>
#include <set>
#include "IoTData_m.h"
#include "BlockchainTransaction_m.h"
#include "AttackMessage_m.h"
#include "ConsensusMessage_m.h"

using namespace omnetpp;

class SmartGatewayApp : public cSimpleModule
{
private:
    // Security mode configuration
    bool blockchainEnabled;
    bool tlsEnabled;
    bool pkiEnabled;
    bool firewallEnabled;
    bool abacEnabled;
    bool attackDetectionEnabled;
    
    // Processing delays
    double gatewayProcessingDelay;
    double blockchainValidationDelay;
    
    // ABAC configuration
    std::string abacPolicyFile;
    std::map<std::string, std::vector<std::string>> abacPolicies;
    
    // Attack detection
    double floodThreshold;
    bool spoofingDetectionEnabled;
    std::map<std::string, double> deviceTrafficRates;
    std::set<std::string> knownDevices;
    
    // Blockchain configuration
    int blockchainValidators;
    std::string consensusAlgorithm;
    double blockGenerationTime;
    
    // State variables
    cMessage* processingTimer;
    cMessage* blockGenerationTimer;
    cMessage* attackDetectionTimer;
    
    // Statistics
    cOutVector packetDeliveryRatio;
    cOutVector processingLatency;
    cOutVector throughput;
    cOutVector attackDetectionRate;
    cOutVector blockchainValidationTime;
    cOutVector abacDecisionTime;
    cScalar totalPacketsProcessed;
    cScalar totalPacketsBlocked;
    cScalar totalAttacksDetected;
    cScalar totalBlockchainTransactions;
    
    // ABAC decision engine
    bool evaluateABACPolicy(const std::string& subject, const std::string& resource, 
                           const std::string& action, const std::string& environment);
    void loadABACPolicies();
    std::vector<std::string> getSubjectAttributes(const std::string& subject);
    std::vector<std::string> getResourceAttributes(const std::string& resource);
    
    // Blockchain integration
    void createBlockchainTransaction(const std::string& type, const std::string& data);
    void processBlockchainConsensus(ConsensusMessage* consensus);
    bool validateBlockchainTransaction(BlockchainTransaction* transaction);
    
    // Attack detection
    void detectFloodAttack(const std::string& source, double rate);
    void detectSpoofingAttack(const std::string& source, const std::string& identity);
    void detectEavesdroppingAttack(const std::string& source, const std::string& target);
    void detectMITMAttack(const std::string& source, const std::string& target);
    void detectReplayAttack(const std::string& source, const std::string& target);
    void updateTrafficStatistics(const std::string& source, double rate);
    
    // Security processing
    bool processTLSEncryption(IoTData* data);
    bool processPKIAuthentication(IoTData* data);
    bool processFirewallRules(IoTData* data);
    bool processABACAuthorization(IoTData* data);
    bool processBlockchainLogging(IoTData* data);
    
    // Event handling
    void handleProcessingTimer();
    void handleBlockGenerationTimer();
    void handleAttackDetectionTimer();
    void handleMessage(cMessage* msg) override;
    
    // Statistics collection
    void recordProcessingStatistics(IoTData* data, simtime_t processingTime);
    void recordSecurityStatistics(const std::string& securityType, bool success);
    
public:
    SmartGatewayApp();
    virtual ~SmartGatewayApp();
    
protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage* msg) override;
    virtual void finish() override;
};

#endif // __SIMULATIONIOT_SMARTGATEWAYAPP_H_
