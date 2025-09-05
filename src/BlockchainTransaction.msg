//
// Blockchain Transaction Message - Represents blockchain transactions
// Based on thesis requirements for blockchain integration
// References: YANG et al. (2024) for ABAC implementation
//
message BlockchainTransaction
{
    // Transaction identification
    string transactionId;
    string blockHash;
    int blockNumber;
    simtime_t timestamp;
    
    // Transaction type
    string transactionType; // auth, access, log, abac, consensus
    string smartContract; // Contract address/name
    
    // Participants
    string fromAddress; // Sender address
    string toAddress; // Receiver address
    string validatorId; // Validator that processed the transaction
    
    // ABAC attributes (from YANG et al. 2024)
    string subject; // User/device requesting access
    string resource; // Resource being accessed
    string action; // Action being performed (read, write, execute)
    string environment; // Environmental context (time, location, etc.)
    
    // Access control decision
    bool accessGranted;
    string accessPolicy; // Policy that was evaluated
    string decisionReason; // Reason for access decision
    
    // Data payload
    string dataHash; // Hash of the data being logged
    int dataSize @unit(B);
    string dataType; // Type of data being processed
    
    // Consensus information
    string consensusRound; // PBFT consensus round
    int validatorCount; // Number of validators
    bool consensusReached;
    
    // Security
    string signature; // Digital signature
    string publicKey; // Public key for verification
    bool signatureValid;
    
    // Network information
    double processingDelay @unit(ms);
    double validationDelay @unit(ms);
}
