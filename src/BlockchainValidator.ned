package simulationiot;

//
// Blockchain Validator Node - Implements PBFT consensus for permissioned blockchain
// Based on thesis requirements for lightweight blockchain with PBFT consensus
// References: YANG et al. (2024) for ABAC implementation
//
module BlockchainValidator
{
    parameters:
        // Validator configuration
        int validatorId = default(0); // Unique validator ID
        string validatorRole = default("validator"); // validator, primary, backup
        bool isPrimary = default(false); // Is this the primary validator
        
        // PBFT consensus parameters
        int totalValidators = default(3); // Total number of validators
        int faultTolerance = default(1); // Maximum number of faulty validators (f)
        double consensusTimeout @unit(ms) = default(5000ms); // Consensus timeout
        
        // Block configuration
        int maxTransactionsPerBlock = default(100); // Maximum transactions per block
        double blockGenerationInterval @unit(s) = default(10s); // Block generation time
        int blockSize @unit(B) = default(1024B); // Block size limit
        
        // Smart contract configuration
        bool abacContractEnabled = default(true); // Enable ABAC smart contract
        bool loggingContractEnabled = default(true); // Enable logging smart contract
        double contractExecutionDelay @unit(ms) = default(50ms); // Smart contract execution time
        
        // Network configuration
        @display("i=device/blockchain");
        
    gates:
        input gateIn;
        output gateOut;
        
    submodules:
        // Blockchain components
        consensus: PBFTConsensus;
        blockChain: Blockchain;
        smartContracts: SmartContracts;
        
    connections:
        gateIn <--> consensus.gateIn;
        consensus.gateOut <--> gateOut;
        consensus.blockOut <--> blockChain.blockIn;
        blockChain.blockOut <--> consensus.blockIn;
        consensus.contractOut <--> smartContracts.contractIn;
        smartContracts.contractOut <--> consensus.contractIn;
}
