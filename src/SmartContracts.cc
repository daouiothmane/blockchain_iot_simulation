//
// Smart Contracts Implementation
// Based on thesis requirements and YANG et al. (2024) for ABAC implementation
//

#include "SmartContracts.h"

Define_Module(SmartContracts);

SmartContracts::SmartContracts()
{
}

SmartContracts::~SmartContracts()
{
    // Clean up logs
    for (auto log : accessLogs) {
        delete log;
    }
    for (auto log : authenticationLogs) {
        delete log;
    }
    for (auto log : authorizationLogs) {
        delete log;
    }
}

void SmartContracts::initialize()
{
    // Get configuration parameters
    abacContractEnabled = par("abacContractEnabled").boolValue();
    loggingContractEnabled = par("loggingContractEnabled").boolValue();
    contractExecutionDelay = par("contractExecutionDelay").doubleValue();
    
    // Initialize statistics
    contractExecutionTime.setName("contractExecutionTime");
    abacDecisionTime.setName("abacDecisionTime");
    loggingTime.setName("loggingTime");
    totalContractsExecuted.setName("totalContractsExecuted");
    totalABACDecisions.setName("totalABACDecisions");
    totalLoggingOperations.setName("totalLoggingOperations");
    
    // Initialize ABAC policies
    if (abacContractEnabled) {
        initializeABACPolicies();
    }
    
    EV << "Smart Contracts " << getFullName() << " initialized" << endl;
}

void SmartContracts::initializeABACPolicies()
{
    // Initialize subject attributes
    subjectAttributes["sensor1"] = {"sensor", "temperature", "indoor", "low_power"};
    subjectAttributes["sensor2"] = {"sensor", "humidity", "outdoor", "solar_powered"};
    subjectAttributes["sensor3"] = {"sensor", "pressure", "critical", "battery_powered"};
    subjectAttributes["gateway"] = {"gateway", "router", "secure", "high_power"};
    subjectAttributes["cloud"] = {"cloud", "backend", "secure", "unlimited_power"};
    
    // Initialize resource attributes
    resourceAttributes["sensor_data"] = {"data", "sensor", "readable", "encrypted"};
    resourceAttributes["control_commands"] = {"command", "actuator", "writable", "authenticated"};
    resourceAttributes["configuration"] = {"config", "system", "writable", "admin_only"};
    resourceAttributes["logs"] = {"log", "system", "readable", "audit_trail"};
    
    // Initialize access policies
    accessPolicies["sensor_read_data"] = {"sensor", "sensor_data", "read", "indoor"};
    accessPolicies["gateway_read_data"] = {"gateway", "sensor_data", "read", "any"};
    accessPolicies["cloud_read_data"] = {"cloud", "sensor_data", "read", "any"};
    accessPolicies["admin_write_config"] = {"admin", "configuration", "write", "any"};
}

void SmartContracts::handleMessage(cMessage* msg)
{
    if (dynamic_cast<BlockchainTransaction*>(msg)) {
        BlockchainTransaction* transaction = check_and_cast<BlockchainTransaction*>(msg);
        
        simtime_t executionStart = simTime();
        
        bool success = false;
        
        if (transaction->getTransactionType() == "abac") {
            success = executeABACContract(transaction);
        }
        else if (transaction->getTransactionType() == "log") {
            success = executeLoggingContract(transaction);
        }
        else {
            // Generic contract execution
            success = true;
        }
        
        simtime_t executionTime = simTime() - executionStart;
        contractExecutionTime.record(executionTime.dbl() * 1000);
        totalContractsExecuted.record(1);
        
        // Set transaction result
        transaction->setAccessGranted(success);
        transaction->setDecisionReason(success ? "Contract executed successfully" : "Contract execution failed");
        
        // Send result back
        send(transaction, "contractOut");
        
        EV << "Smart contract executed: " << transaction->getTransactionType() << 
            " with result: " << (success ? "SUCCESS" : "FAILED") << endl;
    }
    else {
        delete msg;
    }
}

bool SmartContracts::executeABACContract(BlockchainTransaction* transaction)
{
    if (!abacContractEnabled) {
        return false;
    }
    
    simtime_t abacStart = simTime();
    
    // Extract ABAC attributes from transaction
    std::string subject = transaction->getSubject();
    std::string resource = transaction->getResource();
    std::string action = transaction->getAction();
    std::string environment = transaction->getEnvironment();
    
    // Evaluate ABAC policy
    bool decision = evaluateABACPolicy(subject, resource, action, environment);
    
    simtime_t abacTime = simTime() - abacStart;
    abacDecisionTime.record(abacTime.dbl() * 1000);
    totalABACDecisions.record(1);
    
    // Set ABAC decision
    transaction->setAccessGranted(decision);
    transaction->setAccessPolicy("ABAC_POLICY");
    transaction->setDecisionReason(decision ? "ABAC policy allows access" : "ABAC policy denies access");
    
    return decision;
}

bool SmartContracts::executeLoggingContract(BlockchainTransaction* transaction)
{
    if (!loggingContractEnabled) {
        return false;
    }
    
    simtime_t loggingStart = simTime();
    
    // Log the transaction based on type
    if (transaction->getTransactionType() == "data_access") {
        logAccess(transaction);
    }
    else if (transaction->getTransactionType() == "authentication") {
        logAuthentication(transaction);
    }
    else if (transaction->getTransactionType() == "authorization") {
        logAuthorization(transaction);
    }
    
    simtime_t loggingTime = simTime() - loggingStart;
    this->loggingTime.record(loggingTime.dbl() * 1000);
    totalLoggingOperations.record(1);
    
    return true;
}

bool SmartContracts::evaluateABACPolicy(const std::string& subject, const std::string& resource, 
                                       const std::string& action, const std::string& environment)
{
    // Get subject attributes
    auto subjectIt = subjectAttributes.find(subject);
    if (subjectIt == subjectAttributes.end()) {
        return false; // Unknown subject
    }
    
    // Get resource attributes
    auto resourceIt = resourceAttributes.find(resource);
    if (resourceIt == resourceAttributes.end()) {
        return false; // Unknown resource
    }
    
    // Simple ABAC policy evaluation
    // Policy: sensors can read sensor_data, gateways can read/write, cloud can read all
    
    if (action == "read" && resource == "sensor_data") {
        // Allow sensors, gateways, and cloud to read sensor data
        for (const auto& attr : subjectIt->second) {
            if (attr == "sensor" || attr == "gateway" || attr == "cloud") {
                return true;
            }
        }
    }
    else if (action == "write" && resource == "control_commands") {
        // Only gateways and cloud can write control commands
        for (const auto& attr : subjectIt->second) {
            if (attr == "gateway" || attr == "cloud") {
                return true;
            }
        }
    }
    else if (action == "write" && resource == "configuration") {
        // Only cloud can write configuration
        for (const auto& attr : subjectIt->second) {
            if (attr == "cloud") {
                return true;
            }
        }
    }
    
    return false;
}

void SmartContracts::logAccess(BlockchainTransaction* transaction)
{
    // Log data access
    BlockchainTransaction* logEntry = transaction->dup();
    logEntry->setTransactionType("access_log");
    logEntry->setTimestamp(simTime());
    accessLogs.push_back(logEntry);
    
    EV << "Logged data access: " << transaction->getSubject() << " -> " << transaction->getResource() << endl;
}

void SmartContracts::logAuthentication(BlockchainTransaction* transaction)
{
    // Log authentication event
    BlockchainTransaction* logEntry = transaction->dup();
    logEntry->setTransactionType("auth_log");
    logEntry->setTimestamp(simTime());
    authenticationLogs.push_back(logEntry);
    
    EV << "Logged authentication: " << transaction->getSubject() << endl;
}

void SmartContracts::logAuthorization(BlockchainTransaction* transaction)
{
    // Log authorization event
    BlockchainTransaction* logEntry = transaction->dup();
    logEntry->setTransactionType("authz_log");
    logEntry->setTimestamp(simTime());
    authorizationLogs.push_back(logEntry);
    
    EV << "Logged authorization: " << transaction->getSubject() << " -> " << transaction->getResource() << endl;
}

void SmartContracts::finish()
{
    EV << "Smart Contracts " << getFullName() << " finished:" << endl;
    EV << "  Total contracts executed: " << totalContractsExecuted.dbl() << endl;
    EV << "  Total ABAC decisions: " << totalABACDecisions.dbl() << endl;
    EV << "  Total logging operations: " << totalLoggingOperations.dbl() << endl;
    EV << "  Access logs: " << accessLogs.size() << endl;
    EV << "  Authentication logs: " << authenticationLogs.size() << endl;
    EV << "  Authorization logs: " << authorizationLogs.size() << endl;
}
