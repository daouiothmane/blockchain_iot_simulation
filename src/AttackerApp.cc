//
// Attacker Application Implementation
// Based on thesis attack models for security evaluation
//

#include "AttackerApp.h"
#include "inet/common/ModuleAccess.h"
#include "inet/networklayer/common/L3AddressResolver.h"

Define_Module(AttackerApp);

AttackerApp::AttackerApp() : 
    attackActive(false),
    attackTimer(nullptr),
    floodTimer(nullptr),
    spoofingTimer(nullptr),
    sniffingTimer(nullptr),
    eavesdroppingTimer(nullptr),
    mitmTimer(nullptr),
    replayTimer(nullptr),
    sniffedPackets(0),
    eavesdroppedPackets(0),
    mitmPacketsIntercepted(0),
    mitmPacketsModified(0),
    replayedPackets(0),
    rng(std::random_device{}()),
    attackDistribution(0.0, 1.0)
{
}

AttackerApp::~AttackerApp()
{
    cancelAndDelete(attackTimer);
    cancelAndDelete(floodTimer);
    cancelAndDelete(spoofingTimer);
    cancelAndDelete(sniffingTimer);
    cancelAndDelete(eavesdroppingTimer);
    cancelAndDelete(mitmTimer);
    cancelAndDelete(replayTimer);
    
    // Clean up intercepted data
    for (auto data : interceptedData) {
        delete data;
    }
    for (auto data : eavesdroppedData) {
        delete data;
    }
    for (auto data : mitmInterceptedData) {
        delete data;
    }
    for (auto data : mitmModifiedData) {
        delete data;
    }
    for (auto data : replayedData) {
        delete data;
    }
}

void AttackerApp::initialize()
{
    // Get attack configuration
    attackType = par("attackType").stringValue();
    attackStartTime = par("attackStartTime").doubleValue();
    attackDuration = par("attackDuration").doubleValue();
    floodRate = par("floodRate").doubleValue();
    floodPacketSize = par("floodPacketSize").intValue();
    floodTarget = par("floodTarget").stringValue();
    spoofedIdentity = par("spoofedIdentity").stringValue();
    spoofingInterval = par("spoofingInterval").doubleValue();
    passiveSniffing = par("passiveSniffing").boolValue();
    activeSniffing = par("activeSniffing").boolValue();
    
    // Eavesdropping configuration
    eavesdroppingTarget = par("eavesdroppingTarget").stringValue();
    eavesdroppingInterval = par("eavesdroppingInterval").doubleValue();
    
    // MITM configuration
    mitmTarget = par("mitmTarget").stringValue();
    mitmInterception = par("mitmInterception").boolValue();
    mitmModification = par("mitmModification").boolValue();
    mitmRelay = par("mitmRelay").boolValue();
    
    // Replay configuration
    replayDelay = par("replayDelay").doubleValue();
    replayCount = par("replayCount").intValue();
    replayTarget = par("replayTarget").stringValue();
    
    // Initialize statistics
    attackSuccessRate.setName("attackSuccessRate");
    packetsSent.setName("packetsSent");
    packetsReceived.setName("packetsReceived");
    packetsDropped.setName("packetsDropped");
    attackLatency.setName("attackLatency");
    networkThroughput.setName("networkThroughput");
    totalAttacksLaunched.setName("totalAttacksLaunched");
    successfulAttacks.setName("successfulAttacks");
    detectedAttacks.setName("detectedAttacks");
    
    // Initialize target devices
    targetDevices = {"sensor1", "sensor2", "sensor3", "gateway", "cloud"};
    
    // Schedule attack start
    if (attackType != "none") {
        attackTimer = new cMessage("attackTimer");
        scheduleAt(simTime() + attackStartTime, attackTimer);
    }
    
    EV << "Attacker " << getFullName() << " initialized with attack type: " << attackType << endl;
}

void AttackerApp::handleMessage(cMessage* msg)
{
    if (msg == attackTimer) {
        handleAttackTimer();
    }
    else if (msg == floodTimer) {
        handleFloodTimer();
    }
    else if (msg == spoofingTimer) {
        handleSpoofingTimer();
    }
    else if (msg == sniffingTimer) {
        handleSniffingTimer();
    }
    else if (msg == eavesdroppingTimer) {
        handleEavesdroppingTimer();
    }
    else if (msg == mitmTimer) {
        handleMITMTimer();
    }
    else if (msg == replayTimer) {
        handleReplayTimer();
    }
    else if (dynamic_cast<IoTData*>(msg)) {
        // Handle intercepted IoT data
        IoTData* data = check_and_cast<IoTData*>(msg);
        if (passiveSniffing || activeSniffing) {
            interceptedData.push_back(data->dup());
            sniffedPackets++;
            EV << "Sniffed packet from: " << data->getSourceId() << endl;
        }
        delete data;
    }
    else if (dynamic_cast<AttackMessage*>(msg)) {
        // Handle attack response
        AttackMessage* response = check_and_cast<AttackMessage*>(msg);
        recordAttackStatistics(response);
        delete response;
    }
    else {
        delete msg;
    }
}

void AttackerApp::handleAttackTimer()
{
    attackActive = true;
    EV << "Starting attack: " << attackType << " at " << simTime() << endl;
    
    if (attackType == "flood") {
        launchUDPFlood();
    }
    else if (attackType == "spoofing") {
        launchSpoofingAttack();
    }
    else if (attackType == "sniffing") {
        launchSniffingAttack();
    }
    else if (attackType == "eavesdropping") {
        launchEavesdroppingAttack();
    }
    else if (attackType == "mitm") {
        launchMITMAttack();
    }
    else if (attackType == "replay") {
        launchReplayAttack();
    }
    else if (attackType == "combined") {
        launchCombinedAttack();
    }
    
    // Schedule attack end
    scheduleAt(simTime() + attackDuration, new cMessage("attackEnd"));
}

void AttackerApp::handleFloodTimer()
{
    if (attackActive) {
        launchUDPFlood();
        scheduleAt(simTime() + (1.0 / floodRate), floodTimer);
    }
}

void AttackerApp::handleSpoofingTimer()
{
    if (attackActive) {
        launchSpoofingAttack();
        scheduleAt(simTime() + spoofingInterval, spoofingTimer);
    }
}

void AttackerApp::handleSniffingTimer()
{
    if (attackActive) {
        launchSniffingAttack();
        scheduleAt(simTime() + 1.0, sniffingTimer);
    }
}

void AttackerApp::handleEavesdroppingTimer()
{
    if (attackActive) {
        launchEavesdroppingAttack();
        scheduleAt(simTime() + eavesdroppingInterval, eavesdroppingTimer);
    }
}

void AttackerApp::handleMITMTimer()
{
    if (attackActive) {
        launchMITMAttack();
        scheduleAt(simTime() + 5.0, mitmTimer);
    }
}

void AttackerApp::handleReplayTimer()
{
    if (attackActive) {
        launchReplayAttack();
        scheduleAt(simTime() + replayDelay, replayTimer);
    }
}

void AttackerApp::launchUDPFlood()
{
    AttackMessage* attack = createAttackMessage("flood");
    attack->setAttackRate(floodRate);
    attack->setPacketSize(floodPacketSize);
    attack->setTargetId(floodTarget.c_str());
    
    sendAttackPacket(attack);
    
    EV << "Launched UDP flood attack targeting: " << floodTarget << endl;
}

void AttackerApp::launchSpoofingAttack()
{
    AttackMessage* attack = createAttackMessage("spoofing");
    attack->setSpoofedIdentity(spoofedIdentity.c_str());
    attack->setIdentityForged(true);
    
    // Randomly select target
    std::string target = targetDevices[rng() % targetDevices.size()];
    attack->setTargetId(target.c_str());
    
    sendAttackPacket(attack);
    
    EV << "Launched spoofing attack impersonating: " << spoofedIdentity << " targeting: " << target << endl;
}

void AttackerApp::launchSniffingAttack()
{
    AttackMessage* attack = createAttackMessage("sniffing");
    attack->setPassiveSniffing(passiveSniffing);
    attack->setActiveSniffing(activeSniffing);
    
    sendAttackPacket(attack);
    
    EV << "Launched sniffing attack (passive: " << passiveSniffing << ", active: " << activeSniffing << ")" << endl;
}

void AttackerApp::launchEavesdroppingAttack()
{
    AttackMessage* attack = createAttackMessage("eavesdropping");
    attack->setEavesdroppingTarget(eavesdroppingTarget.c_str());
    attack->setEavesdroppingInterval(eavesdroppingInterval);
    attack->setDataIntercepted(false);
    
    sendAttackPacket(attack);
    
    EV << "Launched eavesdropping attack targeting: " << eavesdroppingTarget << endl;
}

void AttackerApp::launchMITMAttack()
{
    AttackMessage* attack = createAttackMessage("mitm");
    attack->setMitmTarget(mitmTarget.c_str());
    attack->setMitmInterception(mitmInterception);
    attack->setMitmModification(mitmModification);
    attack->setMitmRelay(mitmRelay);
    attack->setMitmPacketsIntercepted(0);
    attack->setMitmPacketsModified(0);
    
    sendAttackPacket(attack);
    
    EV << "Launched MITM attack targeting: " << mitmTarget << 
        " (intercept: " << mitmInterception << ", modify: " << mitmModification << 
        ", relay: " << mitmRelay << ")" << endl;
}

void AttackerApp::launchReplayAttack()
{
    AttackMessage* attack = createAttackMessage("replay");
    attack->setReplayDelay(replayDelay);
    attack->setReplayCount(replayCount);
    attack->setReplayTarget(replayTarget.c_str());
    attack->setReplaySuccessful(false);
    attack->setReplayedPackets(0);
    
    sendAttackPacket(attack);
    
    EV << "Launched replay attack targeting: " << replayTarget << 
        " (delay: " << replayDelay << "s, count: " << replayCount << ")" << endl;
}

void AttackerApp::launchCombinedAttack()
{
    // Launch all attack types simultaneously
    launchUDPFlood();
    launchSpoofingAttack();
    launchSniffingAttack();
    launchEavesdroppingAttack();
    launchMITMAttack();
    launchReplayAttack();
}

AttackMessage* AttackerApp::createAttackMessage(const std::string& type)
{
    AttackMessage* attack = new AttackMessage();
    
    // Set attack identification
    attack->setAttackId(getFullName() + "_" + type + "_" + std::to_string(simTime().dbl()));
    attack->setAttackType(type.c_str());
    attack->setTimestamp(simTime());
    
    // Set attacker information
    attack->setAttackerId(getFullName());
    attack->setAttackerIP(getParentModule()->getSubmodule("networkLayer")->par("ip").stringValue());
    attack->setAttackerPort(8080);
    
    // Set attack parameters
    attack->setAttackDuration(attackDuration);
    attack->setAttackSuccessful(false);
    attack->setSuccessRate(0.0);
    attack->setDetected(false);
    
    return attack;
}

void AttackerApp::sendAttackPacket(AttackMessage* attack)
{
    // Send attack packet
    send(attack, "out", 0);
    
    // Update statistics
    totalAttacksLaunched.record(1);
    packetsSent.record(1);
    
    // Record attack latency
    simtime_t latency = simTime() - attack->getTimestamp();
    attackLatency.record(latency.dbl() * 1000); // Convert to ms
}

bool AttackerApp::isAttackSuccessful(AttackMessage* attack)
{
    // Simplified success determination based on attack type
    double successProbability = 0.0;
    
    if (attack->getAttackType() == "flood") {
        successProbability = 0.7; // 70% success rate for flood attacks
    }
    else if (attack->getAttackType() == "spoofing") {
        successProbability = 0.5; // 50% success rate for spoofing
    }
    else if (attack->getAttackType() == "sniffing") {
        successProbability = 0.8; // 80% success rate for sniffing
    }
    else if (attack->getAttackType() == "eavesdropping") {
        successProbability = 0.9; // 90% success rate for eavesdropping
    }
    else if (attack->getAttackType() == "mitm") {
        successProbability = 0.6; // 60% success rate for MITM
    }
    else if (attack->getAttackType() == "replay") {
        successProbability = 0.7; // 70% success rate for replay
    }
    
    return attackDistribution(rng) < successProbability;
}

void AttackerApp::recordAttackStatistics(AttackMessage* attack)
{
    bool successful = isAttackSuccessful(attack);
    attack->setAttackSuccessful(successful);
    attack->setSuccessRate(successful ? 1.0 : 0.0);
    
    if (successful) {
        successfulAttacks.record(1);
    }
    
    // Record success rate
    double currentSuccessRate = successfulAttacks.dbl() / totalAttacksLaunched.dbl();
    attackSuccessRate.record(currentSuccessRate);
    
    // Record network impact
    if (attack->getAttackType() == "flood") {
        networkThroughput.record(attack->getAttackRate());
    }
}

void AttackerApp::finish()
{
    // Calculate final statistics
    double finalSuccessRate = (totalAttacksLaunched.dbl() > 0) ? 
        (successfulAttacks.dbl() / totalAttacksLaunched.dbl()) * 100.0 : 0.0;
    
    EV << "Attacker " << getFullName() << " finished:" << endl;
    EV << "  Total attacks launched: " << totalAttacksLaunched.dbl() << endl;
    EV << "  Successful attacks: " << successfulAttacks.dbl() << endl;
    EV << "  Attack success rate: " << finalSuccessRate << "%" << endl;
    EV << "  Packets sniffed: " << sniffedPackets << endl;
    EV << "  Packets eavesdropped: " << eavesdroppedPackets << endl;
    EV << "  MITM packets intercepted: " << mitmPacketsIntercepted << endl;
    EV << "  MITM packets modified: " << mitmPacketsModified << endl;
    EV << "  Packets replayed: " << replayedPackets << endl;
}
