//
// Attacker Application - Launches various attacks on IoT network
// Based on thesis attack models (UDP flood, spoofing, sniffing)
// Implements attack scenarios for security evaluation
//

#ifndef __SIMULATIONIOT_ATTACKERAPP_H_
#define __SIMULATIONIOT_ATTACKERAPP_H_

#include <omnetpp.h>
#include <string>
#include <vector>
#include <map>
#include <random>
#include "AttackMessage_m.h"
#include "IoTData_m.h"

using namespace omnetpp;

class AttackerApp : public cSimpleModule
{
private:
    // Attack configuration
    std::string attackType;
    double attackStartTime;
    double attackDuration;
    double floodRate;
    int floodPacketSize;
    std::string floodTarget;
    std::string spoofedIdentity;
    double spoofingInterval;
    bool passiveSniffing;
    bool activeSniffing;
    
    // Eavesdropping configuration
    std::string eavesdroppingTarget;
    double eavesdroppingInterval;
    
    // MITM configuration
    std::string mitmTarget;
    bool mitmInterception;
    bool mitmModification;
    bool mitmRelay;
    
    // Replay configuration
    double replayDelay;
    int replayCount;
    std::string replayTarget;
    
    // State variables
    bool attackActive;
    cMessage* attackTimer;
    cMessage* floodTimer;
    cMessage* spoofingTimer;
    cMessage* sniffingTimer;
    cMessage* eavesdroppingTimer;
    cMessage* mitmTimer;
    cMessage* replayTimer;
    
    // Attack statistics
    cOutVector attackSuccessRate;
    cOutVector packetsSent;
    cOutVector packetsReceived;
    cOutVector packetsDropped;
    cOutVector attackLatency;
    cOutVector networkThroughput;
    cScalar totalAttacksLaunched;
    cScalar successfulAttacks;
    cScalar detectedAttacks;
    
    // Spoofing state
    std::map<std::string, std::string> spoofedIdentities;
    std::vector<std::string> targetDevices;
    
    // Sniffing state
    std::vector<IoTData*> interceptedData;
    int sniffedPackets;
    
    // Eavesdropping state
    std::vector<IoTData*> eavesdroppedData;
    int eavesdroppedPackets;
    
    // MITM state
    std::vector<IoTData*> mitmInterceptedData;
    std::vector<IoTData*> mitmModifiedData;
    int mitmPacketsIntercepted;
    int mitmPacketsModified;
    
    // Replay state
    std::vector<IoTData*> replayedData;
    int replayedPackets;
    
    // Random number generation
    std::mt19937 rng;
    std::uniform_real_distribution<double> attackDistribution;
    
    // Attack methods
    void launchUDPFlood();
    void launchSpoofingAttack();
    void launchSniffingAttack();
    void launchEavesdroppingAttack();
    void launchMITMAttack();
    void launchReplayAttack();
    void launchCombinedAttack();
    
    // Attack utilities
    AttackMessage* createAttackMessage(const std::string& type);
    void sendAttackPacket(AttackMessage* attack);
    bool isAttackSuccessful(AttackMessage* attack);
    void recordAttackStatistics(AttackMessage* attack);
    
    // Event handling
    void handleAttackTimer();
    void handleFloodTimer();
    void handleSpoofingTimer();
    void handleSniffingTimer();
    void handleEavesdroppingTimer();
    void handleMITMTimer();
    void handleReplayTimer();
    void handleMessage(cMessage* msg) override;
    
public:
    AttackerApp();
    virtual ~AttackerApp();
    
protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage* msg) override;
    virtual void finish() override;
};

#endif // __SIMULATIONIOT_ATTACKERAPP_H_
