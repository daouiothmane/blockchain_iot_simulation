//
// Attack Message - Represents various attack types
// Based on thesis attack models (UDP flood, spoofing, sniffing)
//
message AttackMessage
{
    // Attack identification
    string attackId;
    string attackType; // flood, spoofing, sniffing, mitm, replay
    simtime_t timestamp;
    
    // Attacker information
    string attackerId;
    string attackerIP;
    int attackerPort;
    
    // Target information
    string targetId;
    string targetIP;
    int targetPort;
    
    // Attack parameters
    double attackRate @unit(packet/s); // For flood attacks
    int packetSize @unit(B); // Size of attack packets
    double attackDuration @unit(s); // Duration of attack
    
    // Spoofing specific
    string spoofedIdentity; // Identity being impersonated
    string spoofedIP; // IP being spoofed
    bool identityForged; // Is identity forged
    
    // Sniffing specific
    bool passiveSniffing; // Only intercept, don't modify
    bool activeSniffing; // Intercept and modify
    string interceptedData; // Data that was intercepted
    
    // Attack success metrics
    bool attackSuccessful;
    double successRate; // 0.0-1.0
    int packetsSent;
    int packetsReceived;
    int packetsDropped;
    
    // Detection information
    bool detected;
    string detectionMethod; // How the attack was detected
    double detectionTime @unit(s); // Time to detect attack
    string mitigationAction; // Action taken to mitigate
    
    // Network impact
    double latencyIncrease @unit(ms); // Latency increase due to attack
    double throughputDecrease; // Throughput decrease percentage
    int connectionsAffected; // Number of connections affected
}
