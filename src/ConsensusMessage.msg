//
// Consensus Message - PBFT consensus protocol messages
// Based on thesis requirements for PBFT consensus in permissioned blockchain
//
message ConsensusMessage
{
    // Message identification
    string messageId;
    string consensusRound;
    simtime_t timestamp;
    
    // PBFT message types
    string messageType; // pre-prepare, prepare, commit, view-change, new-view
    int viewNumber; // Current view number
    int sequenceNumber; // Sequence number for this view
    
    // Validator information
    string validatorId;
    int validatorIndex; // Index in validator set
    bool isPrimary; // Is this the primary validator
    
    // Block information
    string blockHash;
    string previousBlockHash;
    int blockNumber;
    int transactionCount; // Number of transactions in block
    
    // Transaction data
    string transactionHash; // Hash of transaction being agreed upon
    BlockchainTransaction transaction; // The transaction itself
    
    // Consensus state
    bool consensusReached;
    int agreementCount; // Number of validators that agreed
    int totalValidators; // Total number of validators
    int faultTolerance; // Maximum number of faulty validators (f)
    
    // Timing information
    double consensusDelay @unit(ms); // Time taken for consensus
    double blockGenerationTime @unit(s); // Block generation time
    double validationTime @unit(ms); // Validation time
    
    // Security
    string signature; // Validator signature
    bool signatureValid; // Is signature valid
    string publicKey; // Validator public key
    
    // Network information
    string sourceIP;
    int sourcePort;
    string destinationIP;
    int destinationPort;
}
