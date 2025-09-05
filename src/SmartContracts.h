//
// Smart Contracts Module - Implements ABAC and logging smart contracts
// Based on thesis requirements and YANG et al. (2024) for ABAC implementation
//

#ifndef __SIMULATIONIOT_SMARTCONTRACTS_H_
#define __SIMULATIONIOT_SMARTCONTRACTS_H_

#include <omnetpp.h>
#include <string>
#include <vector>
#include <map>
#include "BlockchainTransaction_m.h"

using namespace omnetpp;

class SmartContracts : public cSimpleModule
{
private:
    // Smart contract configuration
    bool abacContractEnabled;
    bool loggingContractEnabled;
    double contractExecutionDelay;
    
    // ABAC contract state
    std::map<std::string, std::vector<std::string>> subjectAttributes;
    std::map<std::string, std::vector<std::string>> resourceAttributes;
    std::map<std::string, std::vector<std::string>> accessPolicies;
    
    // Logging contract state
    std::vector<BlockchainTransaction*> accessLogs;
    std::vector<BlockchainTransaction*> authenticationLogs;
    std::vector<BlockchainTransaction*> authorizationLogs;
    
    // Statistics
    cOutVector contractExecutionTime;
    cOutVector abacDecisionTime;
    cOutVector loggingTime;
    cScalar totalContractsExecuted;
    cScalar totalABACDecisions;
    cScalar totalLoggingOperations;
    
    // Smart contract methods
    bool executeABACContract(BlockchainTransaction* transaction);
    bool executeLoggingContract(BlockchainTransaction* transaction);
    bool evaluateABACPolicy(const std::string& subject, const std::string& resource, 
                           const std::string& action, const std::string& environment);
    void logAccess(BlockchainTransaction* transaction);
    void logAuthentication(BlockchainTransaction* transaction);
    void logAuthorization(BlockchainTransaction* transaction);
    
    // Event handling
    void handleMessage(cMessage* msg) override;
    
public:
    SmartContracts();
    virtual ~SmartContracts();
    
protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage* msg) override;
    virtual void finish() override;
};

#endif // __SIMULATIONIOT_SMARTCONTRACTS_H_
