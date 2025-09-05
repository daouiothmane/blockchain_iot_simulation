//
// PBFT Consensus Implementation
// Based on thesis requirements for PBFT consensus in permissioned blockchain
//

#include "PBFTConsensus.h"

Define_Module(PBFTConsensus);

PBFTConsensus::PBFTConsensus() : 
    validatorId(0),
    totalValidators(3),
    faultTolerance(1),
    isPrimary(false),
    viewNumber(0),
    sequenceNumber(0),
    consensusTimer(nullptr)
{
}

PBFTConsensus::~PBFTConsensus()
{
    cancelAndDelete(consensusTimer);
    
    // Clean up messages
    for (auto& pair : prePrepareMessages) {
        delete pair.second;
    }
    for (auto& pair : prepareMessages) {
        for (auto msg : pair.second) {
            delete msg;
        }
    }
    for (auto& pair : commitMessages) {
        for (auto msg : pair.second) {
            delete msg;
        }
    }
}

void PBFTConsensus::initialize()
{
    // Get configuration parameters
    validatorId = par("validatorId").intValue();
    totalValidators = par("totalValidators").intValue();
    faultTolerance = par("faultTolerance").intValue();
    isPrimary = par("isPrimary").boolValue();
    consensusTimeout = par("consensusTimeout").doubleValue();
    
    // Initialize statistics
    consensusLatency.setName("consensusLatency");
    consensusThroughput.setName("consensusThroughput");
    consensusSuccessRate.setName("consensusSuccessRate");
    totalConsensusRounds.setName("totalConsensusRounds");
    successfulConsensusRounds.setName("successfulConsensusRounds");
    failedConsensusRounds.setName("failedConsensusRounds");
    
    // Initialize consensus timer
    consensusTimer = new cMessage("consensusTimer");
    
    EV << "PBFT Consensus " << getFullName() << " initialized as " << 
        (isPrimary ? "PRIMARY" : "BACKUP") << " validator " << validatorId << endl;
}

void PBFTConsensus::handleMessage(cMessage* msg)
{
    if (msg == consensusTimer) {
        handleConsensusTimeout();
    }
    else if (dynamic_cast<ConsensusMessage*>(msg)) {
        ConsensusMessage* consensusMsg = check_and_cast<ConsensusMessage*>(msg);
        
        if (consensusMsg->getMessageType() == "pre-prepare") {
            handlePrePrepare(consensusMsg);
        }
        else if (consensusMsg->getMessageType() == "prepare") {
            handlePrepare(consensusMsg);
        }
        else if (consensusMsg->getMessageType() == "commit") {
            handleCommit(consensusMsg);
        }
        else if (consensusMsg->getMessageType() == "view-change") {
            handleViewChange(consensusMsg);
        }
        else if (consensusMsg->getMessageType() == "new-view") {
            handleNewView(consensusMsg);
        }
        
        delete consensusMsg;
    }
    else {
        delete msg;
    }
}

void PBFTConsensus::handlePrePrepare(ConsensusMessage* msg)
{
    if (!isPrimary) {
        // Only primary can send pre-prepare messages
        return;
    }
    
    if (isValidPrePrepare(msg)) {
        // Store pre-prepare message
        std::string key = msg->getTransactionHash();
        prePrepareMessages[key] = msg->dup();
        
        // Broadcast prepare message
        ConsensusMessage* prepare = new ConsensusMessage();
        prepare->setMessageType("prepare");
        prepare->setViewNumber(viewNumber);
        prepare->setSequenceNumber(sequenceNumber);
        prepare->setTransactionHash(key);
        prepare->setValidatorId(validatorId);
        prepare->setTimestamp(simTime());
        
        broadcastMessage(prepare, "prepare");
        
        EV << "Primary validator " << validatorId << " sent PRE-PREPARE for transaction: " << key << endl;
    }
}

void PBFTConsensus::handlePrepare(ConsensusMessage* msg)
{
    if (isValidPrepare(msg)) {
        std::string key = msg->getTransactionHash();
        
        // Store prepare message
        if (prepareMessages.find(key) == prepareMessages.end()) {
            prepareMessages[key] = std::vector<ConsensusMessage*>();
        }
        prepareMessages[key].push_back(msg->dup());
        
        // Check if we have enough prepare messages
        if (hasEnoughMessages(prepareMessages[key])) {
            // Broadcast commit message
            ConsensusMessage* commit = new ConsensusMessage();
            commit->setMessageType("commit");
            commit->setViewNumber(viewNumber);
            commit->setSequenceNumber(sequenceNumber);
            commit->setTransactionHash(key);
            commit->setValidatorId(validatorId);
            commit->setTimestamp(simTime());
            
            broadcastMessage(commit, "commit");
            
            EV << "Validator " << validatorId << " sent COMMIT for transaction: " << key << endl;
        }
    }
}

void PBFTConsensus::handleCommit(ConsensusMessage* msg)
{
    if (isValidCommit(msg)) {
        std::string key = msg->getTransactionHash();
        
        // Store commit message
        if (commitMessages.find(key) == commitMessages.end()) {
            commitMessages[key] = std::vector<ConsensusMessage*>();
        }
        commitMessages[key].push_back(msg->dup());
        
        // Check if we have enough commit messages
        if (hasEnoughMessages(commitMessages[key])) {
            // Consensus reached
            committedTransactions.insert(key);
            
            // Record consensus success
            totalConsensusRounds.record(1);
            successfulConsensusRounds.record(1);
            
            // Calculate consensus latency
            simtime_t consensusTime = simTime() - msg->getTimestamp();
            consensusLatency.record(consensusTime.dbl() * 1000);
            
            // Calculate consensus throughput
            double throughput = 1.0 / consensusTime.dbl();
            consensusThroughput.record(throughput);
            
            // Calculate success rate
            double successRate = successfulConsensusRounds.dbl() / totalConsensusRounds.dbl();
            consensusSuccessRate.record(successRate);
            
            EV << "Consensus reached for transaction: " << key << " by validator " << validatorId << endl;
            
            // Send to blockchain
            send(msg->dup(), "blockOut");
        }
    }
}

void PBFTConsensus::handleViewChange(ConsensusMessage* msg)
{
    // Handle view change (simplified)
    EV << "View change requested by validator " << msg->getValidatorId() << endl;
}

void PBFTConsensus::handleNewView(ConsensusMessage* msg)
{
    // Handle new view (simplified)
    viewNumber = msg->getViewNumber();
    EV << "New view " << viewNumber << " established" << endl;
}

bool PBFTConsensus::isValidPrePrepare(ConsensusMessage* msg)
{
    // Validate pre-prepare message
    return msg->getViewNumber() == viewNumber && 
           msg->getSequenceNumber() == sequenceNumber &&
           msg->getValidatorId() == validatorId;
}

bool PBFTConsensus::isValidPrepare(ConsensusMessage* msg)
{
    // Validate prepare message
    return msg->getViewNumber() == viewNumber && 
           msg->getSequenceNumber() == sequenceNumber;
}

bool PBFTConsensus::isValidCommit(ConsensusMessage* msg)
{
    // Validate commit message
    return msg->getViewNumber() == viewNumber && 
           msg->getSequenceNumber() == sequenceNumber;
}

bool PBFTConsensus::hasEnoughMessages(const std::vector<ConsensusMessage*>& messages)
{
    // Need 2f + 1 messages (including self)
    return messages.size() >= (2 * faultTolerance);
}

void PBFTConsensus::broadcastMessage(ConsensusMessage* msg, const std::string& type)
{
    // Broadcast message to all validators
    for (int i = 0; i < totalValidators; i++) {
        if (i != validatorId) {
            send(msg->dup(), "gateOut", i);
        }
    }
    
    delete msg;
}

void PBFTConsensus::startConsensusTimer()
{
    if (consensusTimer->isScheduled()) {
        cancelEvent(consensusTimer);
    }
    scheduleAt(simTime() + consensusTimeout, consensusTimer);
}

void PBFTConsensus::handleConsensusTimeout()
{
    // Handle consensus timeout
    totalConsensusRounds.record(1);
    failedConsensusRounds.record(1);
    
    EV << "Consensus timeout for validator " << validatorId << endl;
}

void PBFTConsensus::finish()
{
    // Calculate final statistics
    double finalSuccessRate = (totalConsensusRounds.dbl() > 0) ? 
        (successfulConsensusRounds.dbl() / totalConsensusRounds.dbl()) * 100.0 : 0.0;
    
    EV << "PBFT Consensus " << getFullName() << " finished:" << endl;
    EV << "  Total consensus rounds: " << totalConsensusRounds.dbl() << endl;
    EV << "  Successful consensus rounds: " << successfulConsensusRounds.dbl() << endl;
    EV << "  Consensus success rate: " << finalSuccessRate << "%" << endl;
    EV << "  Committed transactions: " << committedTransactions.size() << endl;
}
