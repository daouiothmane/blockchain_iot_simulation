//
// Blockchain Implementation
// Based on thesis requirements for lightweight permissioned blockchain
//

#include "Blockchain.h"

Define_Module(Blockchain);

Blockchain::Blockchain() : 
    currentBlockNumber(0),
    lastBlockHash("genesis")
{
}

Blockchain::~Blockchain()
{
    // Clean up transactions
    for (auto tx : pendingTransactions) {
        delete tx;
    }
    for (auto tx : committedTransactions) {
        delete tx;
    }
}

void Blockchain::initialize()
{
    // Get configuration parameters
    maxTransactionsPerBlock = par("maxTransactionsPerBlock").intValue();
    blockGenerationInterval = par("blockGenerationInterval").doubleValue();
    blockSize = par("blockSize").intValue();
    
    // Initialize statistics
    blockGenerationTime.setName("blockGenerationTime");
    transactionThroughput.setName("transactionThroughput");
    blockchainSize.setName("blockchainSize");
    totalBlocksGenerated.setName("totalBlocksGenerated");
    totalTransactionsProcessed.setName("totalTransactionsProcessed");
    totalTransactionsCommitted.setName("totalTransactionsCommitted");
    
    EV << "Blockchain " << getFullName() << " initialized" << endl;
}

void Blockchain::handleMessage(cMessage* msg)
{
    if (dynamic_cast<BlockchainTransaction*>(msg)) {
        BlockchainTransaction* transaction = check_and_cast<BlockchainTransaction*>(msg);
        addTransaction(transaction);
    }
    else if (dynamic_cast<ConsensusMessage*>(msg)) {
        ConsensusMessage* consensus = check_and_cast<ConsensusMessage*>(msg);
        
        if (consensus->getConsensusReached()) {
            // Consensus reached, commit the transaction
            std::string txHash = consensus->getTransactionHash();
            
            // Find and commit the transaction
            for (auto it = pendingTransactions.begin(); it != pendingTransactions.end(); ++it) {
                if ((*it)->getTransactionId() == txHash) {
                    committedTransactions.push_back(*it);
                    pendingTransactions.erase(it);
                    totalTransactionsCommitted.record(1);
                    break;
                }
            }
            
            // Check if we should generate a new block
            if (pendingTransactions.size() >= maxTransactionsPerBlock) {
                generateBlock();
            }
        }
        
        delete consensus;
    }
    else {
        delete msg;
    }
}

void Blockchain::addTransaction(BlockchainTransaction* transaction)
{
    if (validateTransaction(transaction)) {
        pendingTransactions.push_back(transaction);
        totalTransactionsProcessed.record(1);
        
        EV << "Added transaction to blockchain: " << transaction->getTransactionId() << endl;
        
        // Check if we should generate a new block
        if (pendingTransactions.size() >= maxTransactionsPerBlock) {
            generateBlock();
        }
    } else {
        delete transaction;
    }
}

void Blockchain::generateBlock()
{
    if (pendingTransactions.empty()) {
        return;
    }
    
    simtime_t blockStart = simTime();
    
    // Create block with pending transactions
    std::vector<BlockchainTransaction*> blockTransactions;
    for (int i = 0; i < maxTransactionsPerBlock && !pendingTransactions.empty(); i++) {
        blockTransactions.push_back(pendingTransactions.front());
        pendingTransactions.erase(pendingTransactions.begin());
    }
    
    // Calculate block hash
    std::string blockHash = calculateBlockHash(blockTransactions);
    
    // Update blockchain state
    currentBlockNumber++;
    lastBlockHash = blockHash;
    
    // Commit block
    commitBlock(blockTransactions);
    
    // Record statistics
    simtime_t blockTime = simTime() - blockStart;
    blockGenerationTime.record(blockTime.dbl() * 1000);
    
    double throughput = blockTransactions.size() / blockTime.dbl();
    transactionThroughput.record(throughput);
    
    blockchainSize.record(committedTransactions.size());
    totalBlocksGenerated.record(1);
    
    EV << "Generated block " << currentBlockNumber << " with " << blockTransactions.size() << " transactions" << endl;
}

std::string Blockchain::calculateBlockHash(const std::vector<BlockchainTransaction*>& transactions)
{
    // Simplified hash calculation
    std::string hashInput = lastBlockHash + std::to_string(currentBlockNumber);
    for (auto tx : transactions) {
        hashInput += tx->getTransactionId();
    }
    
    // Simple hash function (in real implementation, use SHA-256)
    std::hash<std::string> hasher;
    return std::to_string(hasher(hashInput));
}

bool Blockchain::validateTransaction(BlockchainTransaction* transaction)
{
    // Validate transaction
    return transaction->getTransactionId() != "" && 
           transaction->getFromAddress() != "" &&
           transaction->getToAddress() != "";
}

void Blockchain::commitBlock(const std::vector<BlockchainTransaction*>& transactions)
{
    // Commit transactions to blockchain
    for (auto tx : transactions) {
        tx->setBlockNumber(currentBlockNumber);
        tx->setBlockHash(lastBlockHash.c_str());
        committedTransactions.push_back(tx);
        totalTransactionsCommitted.record(1);
    }
    
    EV << "Committed block " << currentBlockNumber << " with " << transactions.size() << " transactions" << endl;
}

void Blockchain::finish()
{
    EV << "Blockchain " << getFullName() << " finished:" << endl;
    EV << "  Total blocks generated: " << totalBlocksGenerated.dbl() << endl;
    EV << "  Total transactions processed: " << totalTransactionsProcessed.dbl() << endl;
    EV << "  Total transactions committed: " << totalTransactionsCommitted.dbl() << endl;
    EV << "  Pending transactions: " << pendingTransactions.size() << endl;
}
