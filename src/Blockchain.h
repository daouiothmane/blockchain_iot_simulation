//
// Blockchain Module - Manages blockchain state and transactions
// Based on thesis requirements for lightweight permissioned blockchain
//

#ifndef __SIMULATIONIOT_BLOCKCHAIN_H_
#define __SIMULATIONIOT_BLOCKCHAIN_H_

#include <omnetpp.h>
#include <string>
#include <vector>
#include <map>
#include "BlockchainTransaction_m.h"
#include "ConsensusMessage_m.h"

using namespace omnetpp;

class Blockchain : public cSimpleModule
{
private:
    // Blockchain configuration
    int maxTransactionsPerBlock;
    double blockGenerationInterval;
    int blockSize;
    
    // Blockchain state
    std::vector<BlockchainTransaction*> pendingTransactions;
    std::vector<BlockchainTransaction*> committedTransactions;
    int currentBlockNumber;
    std::string lastBlockHash;
    
    // Statistics
    cOutVector blockGenerationTime;
    cOutVector transactionThroughput;
    cOutVector blockchainSize;
    cScalar totalBlocksGenerated;
    cScalar totalTransactionsProcessed;
    cScalar totalTransactionsCommitted;
    
    // Blockchain operations
    void addTransaction(BlockchainTransaction* transaction);
    void generateBlock();
    std::string calculateBlockHash(const std::vector<BlockchainTransaction*>& transactions);
    bool validateTransaction(BlockchainTransaction* transaction);
    void commitBlock(const std::vector<BlockchainTransaction*>& transactions);
    
    // Event handling
    void handleMessage(cMessage* msg) override;
    
public:
    Blockchain();
    virtual ~Blockchain();
    
protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage* msg) override;
    virtual void finish() override;
};

#endif // __SIMULATIONIOT_BLOCKCHAIN_H_
