//
// Generated file, do not edit! Created by opp_msgtool 6.2 from AttackMessage.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "AttackMessage_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

Register_Class(AttackMessage)

AttackMessage::AttackMessage(const char *name, short kind) : ::omnetpp::cMessage(name, kind)
{
}

AttackMessage::AttackMessage(const AttackMessage& other) : ::omnetpp::cMessage(other)
{
    copy(other);
}

AttackMessage::~AttackMessage()
{
}

AttackMessage& AttackMessage::operator=(const AttackMessage& other)
{
    if (this == &other) return *this;
    ::omnetpp::cMessage::operator=(other);
    copy(other);
    return *this;
}

void AttackMessage::copy(const AttackMessage& other)
{
    this->attackId = other.attackId;
    this->attackType = other.attackType;
    this->timestamp = other.timestamp;
    this->attackerId = other.attackerId;
    this->attackerIP = other.attackerIP;
    this->attackerPort = other.attackerPort;
    this->targetId = other.targetId;
    this->targetIP = other.targetIP;
    this->targetPort = other.targetPort;
    this->attackRate = other.attackRate;
    this->packetSize = other.packetSize;
    this->attackDuration = other.attackDuration;
    this->spoofedIdentity = other.spoofedIdentity;
    this->spoofedIP = other.spoofedIP;
    this->identityForged = other.identityForged;
    this->passiveSniffing = other.passiveSniffing;
    this->activeSniffing = other.activeSniffing;
    this->interceptedData = other.interceptedData;
    this->attackSuccessful = other.attackSuccessful;
    this->successRate = other.successRate;
    this->packetsSent = other.packetsSent;
    this->packetsReceived = other.packetsReceived;
    this->packetsDropped = other.packetsDropped;
    this->detected = other.detected;
    this->detectionMethod = other.detectionMethod;
    this->detectionTime = other.detectionTime;
    this->mitigationAction = other.mitigationAction;
    this->latencyIncrease = other.latencyIncrease;
    this->throughputDecrease = other.throughputDecrease;
    this->connectionsAffected = other.connectionsAffected;
}

void AttackMessage::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cMessage::parsimPack(b);
    doParsimPacking(b,this->attackId);
    doParsimPacking(b,this->attackType);
    doParsimPacking(b,this->timestamp);
    doParsimPacking(b,this->attackerId);
    doParsimPacking(b,this->attackerIP);
    doParsimPacking(b,this->attackerPort);
    doParsimPacking(b,this->targetId);
    doParsimPacking(b,this->targetIP);
    doParsimPacking(b,this->targetPort);
    doParsimPacking(b,this->attackRate);
    doParsimPacking(b,this->packetSize);
    doParsimPacking(b,this->attackDuration);
    doParsimPacking(b,this->spoofedIdentity);
    doParsimPacking(b,this->spoofedIP);
    doParsimPacking(b,this->identityForged);
    doParsimPacking(b,this->passiveSniffing);
    doParsimPacking(b,this->activeSniffing);
    doParsimPacking(b,this->interceptedData);
    doParsimPacking(b,this->attackSuccessful);
    doParsimPacking(b,this->successRate);
    doParsimPacking(b,this->packetsSent);
    doParsimPacking(b,this->packetsReceived);
    doParsimPacking(b,this->packetsDropped);
    doParsimPacking(b,this->detected);
    doParsimPacking(b,this->detectionMethod);
    doParsimPacking(b,this->detectionTime);
    doParsimPacking(b,this->mitigationAction);
    doParsimPacking(b,this->latencyIncrease);
    doParsimPacking(b,this->throughputDecrease);
    doParsimPacking(b,this->connectionsAffected);
}

void AttackMessage::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->attackId);
    doParsimUnpacking(b,this->attackType);
    doParsimUnpacking(b,this->timestamp);
    doParsimUnpacking(b,this->attackerId);
    doParsimUnpacking(b,this->attackerIP);
    doParsimUnpacking(b,this->attackerPort);
    doParsimUnpacking(b,this->targetId);
    doParsimUnpacking(b,this->targetIP);
    doParsimUnpacking(b,this->targetPort);
    doParsimUnpacking(b,this->attackRate);
    doParsimUnpacking(b,this->packetSize);
    doParsimUnpacking(b,this->attackDuration);
    doParsimUnpacking(b,this->spoofedIdentity);
    doParsimUnpacking(b,this->spoofedIP);
    doParsimUnpacking(b,this->identityForged);
    doParsimUnpacking(b,this->passiveSniffing);
    doParsimUnpacking(b,this->activeSniffing);
    doParsimUnpacking(b,this->interceptedData);
    doParsimUnpacking(b,this->attackSuccessful);
    doParsimUnpacking(b,this->successRate);
    doParsimUnpacking(b,this->packetsSent);
    doParsimUnpacking(b,this->packetsReceived);
    doParsimUnpacking(b,this->packetsDropped);
    doParsimUnpacking(b,this->detected);
    doParsimUnpacking(b,this->detectionMethod);
    doParsimUnpacking(b,this->detectionTime);
    doParsimUnpacking(b,this->mitigationAction);
    doParsimUnpacking(b,this->latencyIncrease);
    doParsimUnpacking(b,this->throughputDecrease);
    doParsimUnpacking(b,this->connectionsAffected);
}

const char * AttackMessage::getAttackId() const
{
    return this->attackId.c_str();
}

void AttackMessage::setAttackId(const char * attackId)
{
    this->attackId = attackId;
}

const char * AttackMessage::getAttackType() const
{
    return this->attackType.c_str();
}

void AttackMessage::setAttackType(const char * attackType)
{
    this->attackType = attackType;
}

omnetpp::simtime_t AttackMessage::getTimestamp() const
{
    return this->timestamp;
}

void AttackMessage::setTimestamp(omnetpp::simtime_t timestamp)
{
    this->timestamp = timestamp;
}

const char * AttackMessage::getAttackerId() const
{
    return this->attackerId.c_str();
}

void AttackMessage::setAttackerId(const char * attackerId)
{
    this->attackerId = attackerId;
}

const char * AttackMessage::getAttackerIP() const
{
    return this->attackerIP.c_str();
}

void AttackMessage::setAttackerIP(const char * attackerIP)
{
    this->attackerIP = attackerIP;
}

int AttackMessage::getAttackerPort() const
{
    return this->attackerPort;
}

void AttackMessage::setAttackerPort(int attackerPort)
{
    this->attackerPort = attackerPort;
}

const char * AttackMessage::getTargetId() const
{
    return this->targetId.c_str();
}

void AttackMessage::setTargetId(const char * targetId)
{
    this->targetId = targetId;
}

const char * AttackMessage::getTargetIP() const
{
    return this->targetIP.c_str();
}

void AttackMessage::setTargetIP(const char * targetIP)
{
    this->targetIP = targetIP;
}

int AttackMessage::getTargetPort() const
{
    return this->targetPort;
}

void AttackMessage::setTargetPort(int targetPort)
{
    this->targetPort = targetPort;
}

double AttackMessage::getAttackRate() const
{
    return this->attackRate;
}

void AttackMessage::setAttackRate(double attackRate)
{
    this->attackRate = attackRate;
}

int AttackMessage::getPacketSize() const
{
    return this->packetSize;
}

void AttackMessage::setPacketSize(int packetSize)
{
    this->packetSize = packetSize;
}

double AttackMessage::getAttackDuration() const
{
    return this->attackDuration;
}

void AttackMessage::setAttackDuration(double attackDuration)
{
    this->attackDuration = attackDuration;
}

const char * AttackMessage::getSpoofedIdentity() const
{
    return this->spoofedIdentity.c_str();
}

void AttackMessage::setSpoofedIdentity(const char * spoofedIdentity)
{
    this->spoofedIdentity = spoofedIdentity;
}

const char * AttackMessage::getSpoofedIP() const
{
    return this->spoofedIP.c_str();
}

void AttackMessage::setSpoofedIP(const char * spoofedIP)
{
    this->spoofedIP = spoofedIP;
}

bool AttackMessage::getIdentityForged() const
{
    return this->identityForged;
}

void AttackMessage::setIdentityForged(bool identityForged)
{
    this->identityForged = identityForged;
}

bool AttackMessage::getPassiveSniffing() const
{
    return this->passiveSniffing;
}

void AttackMessage::setPassiveSniffing(bool passiveSniffing)
{
    this->passiveSniffing = passiveSniffing;
}

bool AttackMessage::getActiveSniffing() const
{
    return this->activeSniffing;
}

void AttackMessage::setActiveSniffing(bool activeSniffing)
{
    this->activeSniffing = activeSniffing;
}

const char * AttackMessage::getInterceptedData() const
{
    return this->interceptedData.c_str();
}

void AttackMessage::setInterceptedData(const char * interceptedData)
{
    this->interceptedData = interceptedData;
}

bool AttackMessage::getAttackSuccessful() const
{
    return this->attackSuccessful;
}

void AttackMessage::setAttackSuccessful(bool attackSuccessful)
{
    this->attackSuccessful = attackSuccessful;
}

double AttackMessage::getSuccessRate() const
{
    return this->successRate;
}

void AttackMessage::setSuccessRate(double successRate)
{
    this->successRate = successRate;
}

int AttackMessage::getPacketsSent() const
{
    return this->packetsSent;
}

void AttackMessage::setPacketsSent(int packetsSent)
{
    this->packetsSent = packetsSent;
}

int AttackMessage::getPacketsReceived() const
{
    return this->packetsReceived;
}

void AttackMessage::setPacketsReceived(int packetsReceived)
{
    this->packetsReceived = packetsReceived;
}

int AttackMessage::getPacketsDropped() const
{
    return this->packetsDropped;
}

void AttackMessage::setPacketsDropped(int packetsDropped)
{
    this->packetsDropped = packetsDropped;
}

bool AttackMessage::getDetected() const
{
    return this->detected;
}

void AttackMessage::setDetected(bool detected)
{
    this->detected = detected;
}

const char * AttackMessage::getDetectionMethod() const
{
    return this->detectionMethod.c_str();
}

void AttackMessage::setDetectionMethod(const char * detectionMethod)
{
    this->detectionMethod = detectionMethod;
}

double AttackMessage::getDetectionTime() const
{
    return this->detectionTime;
}

void AttackMessage::setDetectionTime(double detectionTime)
{
    this->detectionTime = detectionTime;
}

const char * AttackMessage::getMitigationAction() const
{
    return this->mitigationAction.c_str();
}

void AttackMessage::setMitigationAction(const char * mitigationAction)
{
    this->mitigationAction = mitigationAction;
}

double AttackMessage::getLatencyIncrease() const
{
    return this->latencyIncrease;
}

void AttackMessage::setLatencyIncrease(double latencyIncrease)
{
    this->latencyIncrease = latencyIncrease;
}

double AttackMessage::getThroughputDecrease() const
{
    return this->throughputDecrease;
}

void AttackMessage::setThroughputDecrease(double throughputDecrease)
{
    this->throughputDecrease = throughputDecrease;
}

int AttackMessage::getConnectionsAffected() const
{
    return this->connectionsAffected;
}

void AttackMessage::setConnectionsAffected(int connectionsAffected)
{
    this->connectionsAffected = connectionsAffected;
}

class AttackMessageDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_attackId,
        FIELD_attackType,
        FIELD_timestamp,
        FIELD_attackerId,
        FIELD_attackerIP,
        FIELD_attackerPort,
        FIELD_targetId,
        FIELD_targetIP,
        FIELD_targetPort,
        FIELD_attackRate,
        FIELD_packetSize,
        FIELD_attackDuration,
        FIELD_spoofedIdentity,
        FIELD_spoofedIP,
        FIELD_identityForged,
        FIELD_passiveSniffing,
        FIELD_activeSniffing,
        FIELD_interceptedData,
        FIELD_attackSuccessful,
        FIELD_successRate,
        FIELD_packetsSent,
        FIELD_packetsReceived,
        FIELD_packetsDropped,
        FIELD_detected,
        FIELD_detectionMethod,
        FIELD_detectionTime,
        FIELD_mitigationAction,
        FIELD_latencyIncrease,
        FIELD_throughputDecrease,
        FIELD_connectionsAffected,
    };
  public:
    AttackMessageDescriptor();
    virtual ~AttackMessageDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(AttackMessageDescriptor)

AttackMessageDescriptor::AttackMessageDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(AttackMessage)), "omnetpp::cMessage")
{
    propertyNames = nullptr;
}

AttackMessageDescriptor::~AttackMessageDescriptor()
{
    delete[] propertyNames;
}

bool AttackMessageDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<AttackMessage *>(obj)!=nullptr;
}

const char **AttackMessageDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *AttackMessageDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int AttackMessageDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 30+base->getFieldCount() : 30;
}

unsigned int AttackMessageDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_attackId
        FD_ISEDITABLE,    // FIELD_attackType
        FD_ISEDITABLE,    // FIELD_timestamp
        FD_ISEDITABLE,    // FIELD_attackerId
        FD_ISEDITABLE,    // FIELD_attackerIP
        FD_ISEDITABLE,    // FIELD_attackerPort
        FD_ISEDITABLE,    // FIELD_targetId
        FD_ISEDITABLE,    // FIELD_targetIP
        FD_ISEDITABLE,    // FIELD_targetPort
        FD_ISEDITABLE,    // FIELD_attackRate
        FD_ISEDITABLE,    // FIELD_packetSize
        FD_ISEDITABLE,    // FIELD_attackDuration
        FD_ISEDITABLE,    // FIELD_spoofedIdentity
        FD_ISEDITABLE,    // FIELD_spoofedIP
        FD_ISEDITABLE,    // FIELD_identityForged
        FD_ISEDITABLE,    // FIELD_passiveSniffing
        FD_ISEDITABLE,    // FIELD_activeSniffing
        FD_ISEDITABLE,    // FIELD_interceptedData
        FD_ISEDITABLE,    // FIELD_attackSuccessful
        FD_ISEDITABLE,    // FIELD_successRate
        FD_ISEDITABLE,    // FIELD_packetsSent
        FD_ISEDITABLE,    // FIELD_packetsReceived
        FD_ISEDITABLE,    // FIELD_packetsDropped
        FD_ISEDITABLE,    // FIELD_detected
        FD_ISEDITABLE,    // FIELD_detectionMethod
        FD_ISEDITABLE,    // FIELD_detectionTime
        FD_ISEDITABLE,    // FIELD_mitigationAction
        FD_ISEDITABLE,    // FIELD_latencyIncrease
        FD_ISEDITABLE,    // FIELD_throughputDecrease
        FD_ISEDITABLE,    // FIELD_connectionsAffected
    };
    return (field >= 0 && field < 30) ? fieldTypeFlags[field] : 0;
}

const char *AttackMessageDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "attackId",
        "attackType",
        "timestamp",
        "attackerId",
        "attackerIP",
        "attackerPort",
        "targetId",
        "targetIP",
        "targetPort",
        "attackRate",
        "packetSize",
        "attackDuration",
        "spoofedIdentity",
        "spoofedIP",
        "identityForged",
        "passiveSniffing",
        "activeSniffing",
        "interceptedData",
        "attackSuccessful",
        "successRate",
        "packetsSent",
        "packetsReceived",
        "packetsDropped",
        "detected",
        "detectionMethod",
        "detectionTime",
        "mitigationAction",
        "latencyIncrease",
        "throughputDecrease",
        "connectionsAffected",
    };
    return (field >= 0 && field < 30) ? fieldNames[field] : nullptr;
}

int AttackMessageDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "attackId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "attackType") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "timestamp") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "attackerId") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "attackerIP") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "attackerPort") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "targetId") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "targetIP") == 0) return baseIndex + 7;
    if (strcmp(fieldName, "targetPort") == 0) return baseIndex + 8;
    if (strcmp(fieldName, "attackRate") == 0) return baseIndex + 9;
    if (strcmp(fieldName, "packetSize") == 0) return baseIndex + 10;
    if (strcmp(fieldName, "attackDuration") == 0) return baseIndex + 11;
    if (strcmp(fieldName, "spoofedIdentity") == 0) return baseIndex + 12;
    if (strcmp(fieldName, "spoofedIP") == 0) return baseIndex + 13;
    if (strcmp(fieldName, "identityForged") == 0) return baseIndex + 14;
    if (strcmp(fieldName, "passiveSniffing") == 0) return baseIndex + 15;
    if (strcmp(fieldName, "activeSniffing") == 0) return baseIndex + 16;
    if (strcmp(fieldName, "interceptedData") == 0) return baseIndex + 17;
    if (strcmp(fieldName, "attackSuccessful") == 0) return baseIndex + 18;
    if (strcmp(fieldName, "successRate") == 0) return baseIndex + 19;
    if (strcmp(fieldName, "packetsSent") == 0) return baseIndex + 20;
    if (strcmp(fieldName, "packetsReceived") == 0) return baseIndex + 21;
    if (strcmp(fieldName, "packetsDropped") == 0) return baseIndex + 22;
    if (strcmp(fieldName, "detected") == 0) return baseIndex + 23;
    if (strcmp(fieldName, "detectionMethod") == 0) return baseIndex + 24;
    if (strcmp(fieldName, "detectionTime") == 0) return baseIndex + 25;
    if (strcmp(fieldName, "mitigationAction") == 0) return baseIndex + 26;
    if (strcmp(fieldName, "latencyIncrease") == 0) return baseIndex + 27;
    if (strcmp(fieldName, "throughputDecrease") == 0) return baseIndex + 28;
    if (strcmp(fieldName, "connectionsAffected") == 0) return baseIndex + 29;
    return base ? base->findField(fieldName) : -1;
}

const char *AttackMessageDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "string",    // FIELD_attackId
        "string",    // FIELD_attackType
        "omnetpp::simtime_t",    // FIELD_timestamp
        "string",    // FIELD_attackerId
        "string",    // FIELD_attackerIP
        "int",    // FIELD_attackerPort
        "string",    // FIELD_targetId
        "string",    // FIELD_targetIP
        "int",    // FIELD_targetPort
        "double",    // FIELD_attackRate
        "int",    // FIELD_packetSize
        "double",    // FIELD_attackDuration
        "string",    // FIELD_spoofedIdentity
        "string",    // FIELD_spoofedIP
        "bool",    // FIELD_identityForged
        "bool",    // FIELD_passiveSniffing
        "bool",    // FIELD_activeSniffing
        "string",    // FIELD_interceptedData
        "bool",    // FIELD_attackSuccessful
        "double",    // FIELD_successRate
        "int",    // FIELD_packetsSent
        "int",    // FIELD_packetsReceived
        "int",    // FIELD_packetsDropped
        "bool",    // FIELD_detected
        "string",    // FIELD_detectionMethod
        "double",    // FIELD_detectionTime
        "string",    // FIELD_mitigationAction
        "double",    // FIELD_latencyIncrease
        "double",    // FIELD_throughputDecrease
        "int",    // FIELD_connectionsAffected
    };
    return (field >= 0 && field < 30) ? fieldTypeStrings[field] : nullptr;
}

const char **AttackMessageDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_attackRate: {
            static const char *names[] = { "unit",  nullptr };
            return names;
        }
        case FIELD_packetSize: {
            static const char *names[] = { "unit",  nullptr };
            return names;
        }
        case FIELD_attackDuration: {
            static const char *names[] = { "unit",  nullptr };
            return names;
        }
        case FIELD_detectionTime: {
            static const char *names[] = { "unit",  nullptr };
            return names;
        }
        case FIELD_latencyIncrease: {
            static const char *names[] = { "unit",  nullptr };
            return names;
        }
        default: return nullptr;
    }
}

const char *AttackMessageDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_attackRate:
            if (!strcmp(propertyName, "unit")) return "packet/s";
            return nullptr;
        case FIELD_packetSize:
            if (!strcmp(propertyName, "unit")) return "B";
            return nullptr;
        case FIELD_attackDuration:
            if (!strcmp(propertyName, "unit")) return "s";
            return nullptr;
        case FIELD_detectionTime:
            if (!strcmp(propertyName, "unit")) return "s";
            return nullptr;
        case FIELD_latencyIncrease:
            if (!strcmp(propertyName, "unit")) return "ms";
            return nullptr;
        default: return nullptr;
    }
}

int AttackMessageDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    AttackMessage *pp = omnetpp::fromAnyPtr<AttackMessage>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void AttackMessageDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    AttackMessage *pp = omnetpp::fromAnyPtr<AttackMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'AttackMessage'", field);
    }
}

const char *AttackMessageDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    AttackMessage *pp = omnetpp::fromAnyPtr<AttackMessage>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string AttackMessageDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    AttackMessage *pp = omnetpp::fromAnyPtr<AttackMessage>(object); (void)pp;
    switch (field) {
        case FIELD_attackId: return oppstring2string(pp->getAttackId());
        case FIELD_attackType: return oppstring2string(pp->getAttackType());
        case FIELD_timestamp: return simtime2string(pp->getTimestamp());
        case FIELD_attackerId: return oppstring2string(pp->getAttackerId());
        case FIELD_attackerIP: return oppstring2string(pp->getAttackerIP());
        case FIELD_attackerPort: return long2string(pp->getAttackerPort());
        case FIELD_targetId: return oppstring2string(pp->getTargetId());
        case FIELD_targetIP: return oppstring2string(pp->getTargetIP());
        case FIELD_targetPort: return long2string(pp->getTargetPort());
        case FIELD_attackRate: return double2string(pp->getAttackRate());
        case FIELD_packetSize: return long2string(pp->getPacketSize());
        case FIELD_attackDuration: return double2string(pp->getAttackDuration());
        case FIELD_spoofedIdentity: return oppstring2string(pp->getSpoofedIdentity());
        case FIELD_spoofedIP: return oppstring2string(pp->getSpoofedIP());
        case FIELD_identityForged: return bool2string(pp->getIdentityForged());
        case FIELD_passiveSniffing: return bool2string(pp->getPassiveSniffing());
        case FIELD_activeSniffing: return bool2string(pp->getActiveSniffing());
        case FIELD_interceptedData: return oppstring2string(pp->getInterceptedData());
        case FIELD_attackSuccessful: return bool2string(pp->getAttackSuccessful());
        case FIELD_successRate: return double2string(pp->getSuccessRate());
        case FIELD_packetsSent: return long2string(pp->getPacketsSent());
        case FIELD_packetsReceived: return long2string(pp->getPacketsReceived());
        case FIELD_packetsDropped: return long2string(pp->getPacketsDropped());
        case FIELD_detected: return bool2string(pp->getDetected());
        case FIELD_detectionMethod: return oppstring2string(pp->getDetectionMethod());
        case FIELD_detectionTime: return double2string(pp->getDetectionTime());
        case FIELD_mitigationAction: return oppstring2string(pp->getMitigationAction());
        case FIELD_latencyIncrease: return double2string(pp->getLatencyIncrease());
        case FIELD_throughputDecrease: return double2string(pp->getThroughputDecrease());
        case FIELD_connectionsAffected: return long2string(pp->getConnectionsAffected());
        default: return "";
    }
}

void AttackMessageDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    AttackMessage *pp = omnetpp::fromAnyPtr<AttackMessage>(object); (void)pp;
    switch (field) {
        case FIELD_attackId: pp->setAttackId((value)); break;
        case FIELD_attackType: pp->setAttackType((value)); break;
        case FIELD_timestamp: pp->setTimestamp(string2simtime(value)); break;
        case FIELD_attackerId: pp->setAttackerId((value)); break;
        case FIELD_attackerIP: pp->setAttackerIP((value)); break;
        case FIELD_attackerPort: pp->setAttackerPort(string2long(value)); break;
        case FIELD_targetId: pp->setTargetId((value)); break;
        case FIELD_targetIP: pp->setTargetIP((value)); break;
        case FIELD_targetPort: pp->setTargetPort(string2long(value)); break;
        case FIELD_attackRate: pp->setAttackRate(string2double(value)); break;
        case FIELD_packetSize: pp->setPacketSize(string2long(value)); break;
        case FIELD_attackDuration: pp->setAttackDuration(string2double(value)); break;
        case FIELD_spoofedIdentity: pp->setSpoofedIdentity((value)); break;
        case FIELD_spoofedIP: pp->setSpoofedIP((value)); break;
        case FIELD_identityForged: pp->setIdentityForged(string2bool(value)); break;
        case FIELD_passiveSniffing: pp->setPassiveSniffing(string2bool(value)); break;
        case FIELD_activeSniffing: pp->setActiveSniffing(string2bool(value)); break;
        case FIELD_interceptedData: pp->setInterceptedData((value)); break;
        case FIELD_attackSuccessful: pp->setAttackSuccessful(string2bool(value)); break;
        case FIELD_successRate: pp->setSuccessRate(string2double(value)); break;
        case FIELD_packetsSent: pp->setPacketsSent(string2long(value)); break;
        case FIELD_packetsReceived: pp->setPacketsReceived(string2long(value)); break;
        case FIELD_packetsDropped: pp->setPacketsDropped(string2long(value)); break;
        case FIELD_detected: pp->setDetected(string2bool(value)); break;
        case FIELD_detectionMethod: pp->setDetectionMethod((value)); break;
        case FIELD_detectionTime: pp->setDetectionTime(string2double(value)); break;
        case FIELD_mitigationAction: pp->setMitigationAction((value)); break;
        case FIELD_latencyIncrease: pp->setLatencyIncrease(string2double(value)); break;
        case FIELD_throughputDecrease: pp->setThroughputDecrease(string2double(value)); break;
        case FIELD_connectionsAffected: pp->setConnectionsAffected(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'AttackMessage'", field);
    }
}

omnetpp::cValue AttackMessageDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    AttackMessage *pp = omnetpp::fromAnyPtr<AttackMessage>(object); (void)pp;
    switch (field) {
        case FIELD_attackId: return pp->getAttackId();
        case FIELD_attackType: return pp->getAttackType();
        case FIELD_timestamp: return pp->getTimestamp().dbl();
        case FIELD_attackerId: return pp->getAttackerId();
        case FIELD_attackerIP: return pp->getAttackerIP();
        case FIELD_attackerPort: return pp->getAttackerPort();
        case FIELD_targetId: return pp->getTargetId();
        case FIELD_targetIP: return pp->getTargetIP();
        case FIELD_targetPort: return pp->getTargetPort();
        case FIELD_attackRate: return pp->getAttackRate();
        case FIELD_packetSize: return pp->getPacketSize();
        case FIELD_attackDuration: return pp->getAttackDuration();
        case FIELD_spoofedIdentity: return pp->getSpoofedIdentity();
        case FIELD_spoofedIP: return pp->getSpoofedIP();
        case FIELD_identityForged: return pp->getIdentityForged();
        case FIELD_passiveSniffing: return pp->getPassiveSniffing();
        case FIELD_activeSniffing: return pp->getActiveSniffing();
        case FIELD_interceptedData: return pp->getInterceptedData();
        case FIELD_attackSuccessful: return pp->getAttackSuccessful();
        case FIELD_successRate: return pp->getSuccessRate();
        case FIELD_packetsSent: return pp->getPacketsSent();
        case FIELD_packetsReceived: return pp->getPacketsReceived();
        case FIELD_packetsDropped: return pp->getPacketsDropped();
        case FIELD_detected: return pp->getDetected();
        case FIELD_detectionMethod: return pp->getDetectionMethod();
        case FIELD_detectionTime: return pp->getDetectionTime();
        case FIELD_mitigationAction: return pp->getMitigationAction();
        case FIELD_latencyIncrease: return pp->getLatencyIncrease();
        case FIELD_throughputDecrease: return pp->getThroughputDecrease();
        case FIELD_connectionsAffected: return pp->getConnectionsAffected();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'AttackMessage' as cValue -- field index out of range?", field);
    }
}

void AttackMessageDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    AttackMessage *pp = omnetpp::fromAnyPtr<AttackMessage>(object); (void)pp;
    switch (field) {
        case FIELD_attackId: pp->setAttackId(value.stringValue()); break;
        case FIELD_attackType: pp->setAttackType(value.stringValue()); break;
        case FIELD_timestamp: pp->setTimestamp(value.doubleValue()); break;
        case FIELD_attackerId: pp->setAttackerId(value.stringValue()); break;
        case FIELD_attackerIP: pp->setAttackerIP(value.stringValue()); break;
        case FIELD_attackerPort: pp->setAttackerPort(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_targetId: pp->setTargetId(value.stringValue()); break;
        case FIELD_targetIP: pp->setTargetIP(value.stringValue()); break;
        case FIELD_targetPort: pp->setTargetPort(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_attackRate: pp->setAttackRate(value.doubleValue()); break;
        case FIELD_packetSize: pp->setPacketSize(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_attackDuration: pp->setAttackDuration(value.doubleValue()); break;
        case FIELD_spoofedIdentity: pp->setSpoofedIdentity(value.stringValue()); break;
        case FIELD_spoofedIP: pp->setSpoofedIP(value.stringValue()); break;
        case FIELD_identityForged: pp->setIdentityForged(value.boolValue()); break;
        case FIELD_passiveSniffing: pp->setPassiveSniffing(value.boolValue()); break;
        case FIELD_activeSniffing: pp->setActiveSniffing(value.boolValue()); break;
        case FIELD_interceptedData: pp->setInterceptedData(value.stringValue()); break;
        case FIELD_attackSuccessful: pp->setAttackSuccessful(value.boolValue()); break;
        case FIELD_successRate: pp->setSuccessRate(value.doubleValue()); break;
        case FIELD_packetsSent: pp->setPacketsSent(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_packetsReceived: pp->setPacketsReceived(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_packetsDropped: pp->setPacketsDropped(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_detected: pp->setDetected(value.boolValue()); break;
        case FIELD_detectionMethod: pp->setDetectionMethod(value.stringValue()); break;
        case FIELD_detectionTime: pp->setDetectionTime(value.doubleValue()); break;
        case FIELD_mitigationAction: pp->setMitigationAction(value.stringValue()); break;
        case FIELD_latencyIncrease: pp->setLatencyIncrease(value.doubleValue()); break;
        case FIELD_throughputDecrease: pp->setThroughputDecrease(value.doubleValue()); break;
        case FIELD_connectionsAffected: pp->setConnectionsAffected(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'AttackMessage'", field);
    }
}

const char *AttackMessageDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr AttackMessageDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    AttackMessage *pp = omnetpp::fromAnyPtr<AttackMessage>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void AttackMessageDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    AttackMessage *pp = omnetpp::fromAnyPtr<AttackMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'AttackMessage'", field);
    }
}

namespace omnetpp {

}  // namespace omnetpp

