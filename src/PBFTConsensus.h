//
// PBFT Consensus Module - Implements Practical Byzantine Fault Tolerance
// Based on thesis requirements for lightweight blockchain with PBFT consensus
// References: YANG et al. (2024) for ABAC implementation
//

#ifndef __SIMULATIONIOT_PBFTCONSENSUS_H_
#define __SIMULATIONIOT_PBFTCONSENSUS_H_

#include <omnetpp.h>
#include <string>
#include <vector>
#include <map>
#include <set>
#include "ConsensusMessage_m.h"
#include "BlockchainTransaction_m.h"

using namespace omnetpp;

class PBFTConsensus : public cSimpleModule
{
private:
    // PBFT configuration
    int validatorId;
    int totalValidators;
    int faultTolerance;
    bool isPrimary;
    int viewNumber;
    int sequenceNumber;
    
    // Consensus state
    std::map<std::string, ConsensusMessage*> prePrepareMessages;
    std::map<std::string, std::vector<ConsensusMessage*>> prepareMessages;
    std::map<std::string, std::vector<ConsensusMessage*>> commitMessages;
    std::set<std::string> committedTransactions;
    
    // Timing
    double consensusTimeout;
    cMessage* consensusTimer;
    
    // Statistics
    cOutVector consensusLatency;
    cOutVector consensusThroughput;
    cOutVector consensusSuccessRate;
    cScalar totalConsensusRounds;
    cScalar successfulConsensusRounds;
    cScalar failedConsensusRounds;
    
    // PBFT protocol methods
    void handlePrePrepare(ConsensusMessage* msg);
    void handlePrepare(ConsensusMessage* msg);
    void handleCommit(ConsensusMessage* msg);
    void handleViewChange(ConsensusMessage* msg);
    void handleNewView(ConsensusMessage* msg);
    
    // Consensus utilities
    bool isValidPrePrepare(ConsensusMessage* msg);
    bool isValidPrepare(ConsensusMessage* msg);
    bool isValidCommit(ConsensusMessage* msg);
    bool hasEnoughMessages(const std::vector<ConsensusMessage*>& messages);
    void broadcastMessage(ConsensusMessage* msg, const std::string& type);
    void startConsensusTimer();
    void handleConsensusTimeout();
    
    // Event handling
    void handleMessage(cMessage* msg) override;
    
public:
    PBFTConsensus();
    virtual ~PBFTConsensus();
    
protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage* msg) override;
    virtual void finish() override;
};

#endif // __SIMULATIONIOT_PBFTCONSENSUS_H_
