//
// Generated file, do not edit! Created by opp_msgtool 6.2 from BlockchainTransaction.msg.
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
#include "BlockchainTransaction_m.h"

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

Register_Class(BlockchainTransaction)

BlockchainTransaction::BlockchainTransaction(const char *name, short kind) : ::omnetpp::cMessage(name, kind)
{
}

BlockchainTransaction::BlockchainTransaction(const BlockchainTransaction& other) : ::omnetpp::cMessage(other)
{
    copy(other);
}

BlockchainTransaction::~BlockchainTransaction()
{
}

BlockchainTransaction& BlockchainTransaction::operator=(const BlockchainTransaction& other)
{
    if (this == &other) return *this;
    ::omnetpp::cMessage::operator=(other);
    copy(other);
    return *this;
}

void BlockchainTransaction::copy(const BlockchainTransaction& other)
{
    this->transactionId = other.transactionId;
    this->blockHash = other.blockHash;
    this->blockNumber = other.blockNumber;
    this->timestamp = other.timestamp;
    this->transactionType = other.transactionType;
    this->smartContract = other.smartContract;
    this->fromAddress = other.fromAddress;
    this->toAddress = other.toAddress;
    this->validatorId = other.validatorId;
    this->subject = other.subject;
    this->resource = other.resource;
    this->action = other.action;
    this->environment = other.environment;
    this->accessGranted = other.accessGranted;
    this->accessPolicy = other.accessPolicy;
    this->decisionReason = other.decisionReason;
    this->dataHash = other.dataHash;
    this->dataSize = other.dataSize;
    this->dataType = other.dataType;
    this->consensusRound = other.consensusRound;
    this->validatorCount = other.validatorCount;
    this->consensusReached = other.consensusReached;
    this->signature = other.signature;
    this->publicKey = other.publicKey;
    this->signatureValid = other.signatureValid;
    this->processingDelay = other.processingDelay;
    this->validationDelay = other.validationDelay;
}

void BlockchainTransaction::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cMessage::parsimPack(b);
    doParsimPacking(b,this->transactionId);
    doParsimPacking(b,this->blockHash);
    doParsimPacking(b,this->blockNumber);
    doParsimPacking(b,this->timestamp);
    doParsimPacking(b,this->transactionType);
    doParsimPacking(b,this->smartContract);
    doParsimPacking(b,this->fromAddress);
    doParsimPacking(b,this->toAddress);
    doParsimPacking(b,this->validatorId);
    doParsimPacking(b,this->subject);
    doParsimPacking(b,this->resource);
    doParsimPacking(b,this->action);
    doParsimPacking(b,this->environment);
    doParsimPacking(b,this->accessGranted);
    doParsimPacking(b,this->accessPolicy);
    doParsimPacking(b,this->decisionReason);
    doParsimPacking(b,this->dataHash);
    doParsimPacking(b,this->dataSize);
    doParsimPacking(b,this->dataType);
    doParsimPacking(b,this->consensusRound);
    doParsimPacking(b,this->validatorCount);
    doParsimPacking(b,this->consensusReached);
    doParsimPacking(b,this->signature);
    doParsimPacking(b,this->publicKey);
    doParsimPacking(b,this->signatureValid);
    doParsimPacking(b,this->processingDelay);
    doParsimPacking(b,this->validationDelay);
}

void BlockchainTransaction::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cMessage::parsimUnpack(b);
    doParsimUnpacking(b,this->transactionId);
    doParsimUnpacking(b,this->blockHash);
    doParsimUnpacking(b,this->blockNumber);
    doParsimUnpacking(b,this->timestamp);
    doParsimUnpacking(b,this->transactionType);
    doParsimUnpacking(b,this->smartContract);
    doParsimUnpacking(b,this->fromAddress);
    doParsimUnpacking(b,this->toAddress);
    doParsimUnpacking(b,this->validatorId);
    doParsimUnpacking(b,this->subject);
    doParsimUnpacking(b,this->resource);
    doParsimUnpacking(b,this->action);
    doParsimUnpacking(b,this->environment);
    doParsimUnpacking(b,this->accessGranted);
    doParsimUnpacking(b,this->accessPolicy);
    doParsimUnpacking(b,this->decisionReason);
    doParsimUnpacking(b,this->dataHash);
    doParsimUnpacking(b,this->dataSize);
    doParsimUnpacking(b,this->dataType);
    doParsimUnpacking(b,this->consensusRound);
    doParsimUnpacking(b,this->validatorCount);
    doParsimUnpacking(b,this->consensusReached);
    doParsimUnpacking(b,this->signature);
    doParsimUnpacking(b,this->publicKey);
    doParsimUnpacking(b,this->signatureValid);
    doParsimUnpacking(b,this->processingDelay);
    doParsimUnpacking(b,this->validationDelay);
}

const char * BlockchainTransaction::getTransactionId() const
{
    return this->transactionId.c_str();
}

void BlockchainTransaction::setTransactionId(const char * transactionId)
{
    this->transactionId = transactionId;
}

const char * BlockchainTransaction::getBlockHash() const
{
    return this->blockHash.c_str();
}

void BlockchainTransaction::setBlockHash(const char * blockHash)
{
    this->blockHash = blockHash;
}

int BlockchainTransaction::getBlockNumber() const
{
    return this->blockNumber;
}

void BlockchainTransaction::setBlockNumber(int blockNumber)
{
    this->blockNumber = blockNumber;
}

omnetpp::simtime_t BlockchainTransaction::getTimestamp() const
{
    return this->timestamp;
}

void BlockchainTransaction::setTimestamp(omnetpp::simtime_t timestamp)
{
    this->timestamp = timestamp;
}

const char * BlockchainTransaction::getTransactionType() const
{
    return this->transactionType.c_str();
}

void BlockchainTransaction::setTransactionType(const char * transactionType)
{
    this->transactionType = transactionType;
}

const char * BlockchainTransaction::getSmartContract() const
{
    return this->smartContract.c_str();
}

void BlockchainTransaction::setSmartContract(const char * smartContract)
{
    this->smartContract = smartContract;
}

const char * BlockchainTransaction::getFromAddress() const
{
    return this->fromAddress.c_str();
}

void BlockchainTransaction::setFromAddress(const char * fromAddress)
{
    this->fromAddress = fromAddress;
}

const char * BlockchainTransaction::getToAddress() const
{
    return this->toAddress.c_str();
}

void BlockchainTransaction::setToAddress(const char * toAddress)
{
    this->toAddress = toAddress;
}

const char * BlockchainTransaction::getValidatorId() const
{
    return this->validatorId.c_str();
}

void BlockchainTransaction::setValidatorId(const char * validatorId)
{
    this->validatorId = validatorId;
}

const char * BlockchainTransaction::getSubject() const
{
    return this->subject.c_str();
}

void BlockchainTransaction::setSubject(const char * subject)
{
    this->subject = subject;
}

const char * BlockchainTransaction::getResource() const
{
    return this->resource.c_str();
}

void BlockchainTransaction::setResource(const char * resource)
{
    this->resource = resource;
}

const char * BlockchainTransaction::getAction() const
{
    return this->action.c_str();
}

void BlockchainTransaction::setAction(const char * action)
{
    this->action = action;
}

const char * BlockchainTransaction::getEnvironment() const
{
    return this->environment.c_str();
}

void BlockchainTransaction::setEnvironment(const char * environment)
{
    this->environment = environment;
}

bool BlockchainTransaction::getAccessGranted() const
{
    return this->accessGranted;
}

void BlockchainTransaction::setAccessGranted(bool accessGranted)
{
    this->accessGranted = accessGranted;
}

const char * BlockchainTransaction::getAccessPolicy() const
{
    return this->accessPolicy.c_str();
}

void BlockchainTransaction::setAccessPolicy(const char * accessPolicy)
{
    this->accessPolicy = accessPolicy;
}

const char * BlockchainTransaction::getDecisionReason() const
{
    return this->decisionReason.c_str();
}

void BlockchainTransaction::setDecisionReason(const char * decisionReason)
{
    this->decisionReason = decisionReason;
}

const char * BlockchainTransaction::getDataHash() const
{
    return this->dataHash.c_str();
}

void BlockchainTransaction::setDataHash(const char * dataHash)
{
    this->dataHash = dataHash;
}

int BlockchainTransaction::getDataSize() const
{
    return this->dataSize;
}

void BlockchainTransaction::setDataSize(int dataSize)
{
    this->dataSize = dataSize;
}

const char * BlockchainTransaction::getDataType() const
{
    return this->dataType.c_str();
}

void BlockchainTransaction::setDataType(const char * dataType)
{
    this->dataType = dataType;
}

const char * BlockchainTransaction::getConsensusRound() const
{
    return this->consensusRound.c_str();
}

void BlockchainTransaction::setConsensusRound(const char * consensusRound)
{
    this->consensusRound = consensusRound;
}

int BlockchainTransaction::getValidatorCount() const
{
    return this->validatorCount;
}

void BlockchainTransaction::setValidatorCount(int validatorCount)
{
    this->validatorCount = validatorCount;
}

bool BlockchainTransaction::getConsensusReached() const
{
    return this->consensusReached;
}

void BlockchainTransaction::setConsensusReached(bool consensusReached)
{
    this->consensusReached = consensusReached;
}

const char * BlockchainTransaction::getSignature() const
{
    return this->signature.c_str();
}

void BlockchainTransaction::setSignature(const char * signature)
{
    this->signature = signature;
}

const char * BlockchainTransaction::getPublicKey() const
{
    return this->publicKey.c_str();
}

void BlockchainTransaction::setPublicKey(const char * publicKey)
{
    this->publicKey = publicKey;
}

bool BlockchainTransaction::getSignatureValid() const
{
    return this->signatureValid;
}

void BlockchainTransaction::setSignatureValid(bool signatureValid)
{
    this->signatureValid = signatureValid;
}

double BlockchainTransaction::getProcessingDelay() const
{
    return this->processingDelay;
}

void BlockchainTransaction::setProcessingDelay(double processingDelay)
{
    this->processingDelay = processingDelay;
}

double BlockchainTransaction::getValidationDelay() const
{
    return this->validationDelay;
}

void BlockchainTransaction::setValidationDelay(double validationDelay)
{
    this->validationDelay = validationDelay;
}

class BlockchainTransactionDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_transactionId,
        FIELD_blockHash,
        FIELD_blockNumber,
        FIELD_timestamp,
        FIELD_transactionType,
        FIELD_smartContract,
        FIELD_fromAddress,
        FIELD_toAddress,
        FIELD_validatorId,
        FIELD_subject,
        FIELD_resource,
        FIELD_action,
        FIELD_environment,
        FIELD_accessGranted,
        FIELD_accessPolicy,
        FIELD_decisionReason,
        FIELD_dataHash,
        FIELD_dataSize,
        FIELD_dataType,
        FIELD_consensusRound,
        FIELD_validatorCount,
        FIELD_consensusReached,
        FIELD_signature,
        FIELD_publicKey,
        FIELD_signatureValid,
        FIELD_processingDelay,
        FIELD_validationDelay,
    };
  public:
    BlockchainTransactionDescriptor();
    virtual ~BlockchainTransactionDescriptor();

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

Register_ClassDescriptor(BlockchainTransactionDescriptor)

BlockchainTransactionDescriptor::BlockchainTransactionDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(BlockchainTransaction)), "omnetpp::cMessage")
{
    propertyNames = nullptr;
}

BlockchainTransactionDescriptor::~BlockchainTransactionDescriptor()
{
    delete[] propertyNames;
}

bool BlockchainTransactionDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<BlockchainTransaction *>(obj)!=nullptr;
}

const char **BlockchainTransactionDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *BlockchainTransactionDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int BlockchainTransactionDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 27+base->getFieldCount() : 27;
}

unsigned int BlockchainTransactionDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_transactionId
        FD_ISEDITABLE,    // FIELD_blockHash
        FD_ISEDITABLE,    // FIELD_blockNumber
        FD_ISEDITABLE,    // FIELD_timestamp
        FD_ISEDITABLE,    // FIELD_transactionType
        FD_ISEDITABLE,    // FIELD_smartContract
        FD_ISEDITABLE,    // FIELD_fromAddress
        FD_ISEDITABLE,    // FIELD_toAddress
        FD_ISEDITABLE,    // FIELD_validatorId
        FD_ISEDITABLE,    // FIELD_subject
        FD_ISEDITABLE,    // FIELD_resource
        FD_ISEDITABLE,    // FIELD_action
        FD_ISEDITABLE,    // FIELD_environment
        FD_ISEDITABLE,    // FIELD_accessGranted
        FD_ISEDITABLE,    // FIELD_accessPolicy
        FD_ISEDITABLE,    // FIELD_decisionReason
        FD_ISEDITABLE,    // FIELD_dataHash
        FD_ISEDITABLE,    // FIELD_dataSize
        FD_ISEDITABLE,    // FIELD_dataType
        FD_ISEDITABLE,    // FIELD_consensusRound
        FD_ISEDITABLE,    // FIELD_validatorCount
        FD_ISEDITABLE,    // FIELD_consensusReached
        FD_ISEDITABLE,    // FIELD_signature
        FD_ISEDITABLE,    // FIELD_publicKey
        FD_ISEDITABLE,    // FIELD_signatureValid
        FD_ISEDITABLE,    // FIELD_processingDelay
        FD_ISEDITABLE,    // FIELD_validationDelay
    };
    return (field >= 0 && field < 27) ? fieldTypeFlags[field] : 0;
}

const char *BlockchainTransactionDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "transactionId",
        "blockHash",
        "blockNumber",
        "timestamp",
        "transactionType",
        "smartContract",
        "fromAddress",
        "toAddress",
        "validatorId",
        "subject",
        "resource",
        "action",
        "environment",
        "accessGranted",
        "accessPolicy",
        "decisionReason",
        "dataHash",
        "dataSize",
        "dataType",
        "consensusRound",
        "validatorCount",
        "consensusReached",
        "signature",
        "publicKey",
        "signatureValid",
        "processingDelay",
        "validationDelay",
    };
    return (field >= 0 && field < 27) ? fieldNames[field] : nullptr;
}

int BlockchainTransactionDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "transactionId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "blockHash") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "blockNumber") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "timestamp") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "transactionType") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "smartContract") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "fromAddress") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "toAddress") == 0) return baseIndex + 7;
    if (strcmp(fieldName, "validatorId") == 0) return baseIndex + 8;
    if (strcmp(fieldName, "subject") == 0) return baseIndex + 9;
    if (strcmp(fieldName, "resource") == 0) return baseIndex + 10;
    if (strcmp(fieldName, "action") == 0) return baseIndex + 11;
    if (strcmp(fieldName, "environment") == 0) return baseIndex + 12;
    if (strcmp(fieldName, "accessGranted") == 0) return baseIndex + 13;
    if (strcmp(fieldName, "accessPolicy") == 0) return baseIndex + 14;
    if (strcmp(fieldName, "decisionReason") == 0) return baseIndex + 15;
    if (strcmp(fieldName, "dataHash") == 0) return baseIndex + 16;
    if (strcmp(fieldName, "dataSize") == 0) return baseIndex + 17;
    if (strcmp(fieldName, "dataType") == 0) return baseIndex + 18;
    if (strcmp(fieldName, "consensusRound") == 0) return baseIndex + 19;
    if (strcmp(fieldName, "validatorCount") == 0) return baseIndex + 20;
    if (strcmp(fieldName, "consensusReached") == 0) return baseIndex + 21;
    if (strcmp(fieldName, "signature") == 0) return baseIndex + 22;
    if (strcmp(fieldName, "publicKey") == 0) return baseIndex + 23;
    if (strcmp(fieldName, "signatureValid") == 0) return baseIndex + 24;
    if (strcmp(fieldName, "processingDelay") == 0) return baseIndex + 25;
    if (strcmp(fieldName, "validationDelay") == 0) return baseIndex + 26;
    return base ? base->findField(fieldName) : -1;
}

const char *BlockchainTransactionDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "string",    // FIELD_transactionId
        "string",    // FIELD_blockHash
        "int",    // FIELD_blockNumber
        "omnetpp::simtime_t",    // FIELD_timestamp
        "string",    // FIELD_transactionType
        "string",    // FIELD_smartContract
        "string",    // FIELD_fromAddress
        "string",    // FIELD_toAddress
        "string",    // FIELD_validatorId
        "string",    // FIELD_subject
        "string",    // FIELD_resource
        "string",    // FIELD_action
        "string",    // FIELD_environment
        "bool",    // FIELD_accessGranted
        "string",    // FIELD_accessPolicy
        "string",    // FIELD_decisionReason
        "string",    // FIELD_dataHash
        "int",    // FIELD_dataSize
        "string",    // FIELD_dataType
        "string",    // FIELD_consensusRound
        "int",    // FIELD_validatorCount
        "bool",    // FIELD_consensusReached
        "string",    // FIELD_signature
        "string",    // FIELD_publicKey
        "bool",    // FIELD_signatureValid
        "double",    // FIELD_processingDelay
        "double",    // FIELD_validationDelay
    };
    return (field >= 0 && field < 27) ? fieldTypeStrings[field] : nullptr;
}

const char **BlockchainTransactionDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_dataSize: {
            static const char *names[] = { "unit",  nullptr };
            return names;
        }
        case FIELD_processingDelay: {
            static const char *names[] = { "unit",  nullptr };
            return names;
        }
        case FIELD_validationDelay: {
            static const char *names[] = { "unit",  nullptr };
            return names;
        }
        default: return nullptr;
    }
}

const char *BlockchainTransactionDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_dataSize:
            if (!strcmp(propertyName, "unit")) return "B";
            return nullptr;
        case FIELD_processingDelay:
            if (!strcmp(propertyName, "unit")) return "ms";
            return nullptr;
        case FIELD_validationDelay:
            if (!strcmp(propertyName, "unit")) return "ms";
            return nullptr;
        default: return nullptr;
    }
}

int BlockchainTransactionDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    BlockchainTransaction *pp = omnetpp::fromAnyPtr<BlockchainTransaction>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void BlockchainTransactionDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    BlockchainTransaction *pp = omnetpp::fromAnyPtr<BlockchainTransaction>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'BlockchainTransaction'", field);
    }
}

const char *BlockchainTransactionDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    BlockchainTransaction *pp = omnetpp::fromAnyPtr<BlockchainTransaction>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string BlockchainTransactionDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    BlockchainTransaction *pp = omnetpp::fromAnyPtr<BlockchainTransaction>(object); (void)pp;
    switch (field) {
        case FIELD_transactionId: return oppstring2string(pp->getTransactionId());
        case FIELD_blockHash: return oppstring2string(pp->getBlockHash());
        case FIELD_blockNumber: return long2string(pp->getBlockNumber());
        case FIELD_timestamp: return simtime2string(pp->getTimestamp());
        case FIELD_transactionType: return oppstring2string(pp->getTransactionType());
        case FIELD_smartContract: return oppstring2string(pp->getSmartContract());
        case FIELD_fromAddress: return oppstring2string(pp->getFromAddress());
        case FIELD_toAddress: return oppstring2string(pp->getToAddress());
        case FIELD_validatorId: return oppstring2string(pp->getValidatorId());
        case FIELD_subject: return oppstring2string(pp->getSubject());
        case FIELD_resource: return oppstring2string(pp->getResource());
        case FIELD_action: return oppstring2string(pp->getAction());
        case FIELD_environment: return oppstring2string(pp->getEnvironment());
        case FIELD_accessGranted: return bool2string(pp->getAccessGranted());
        case FIELD_accessPolicy: return oppstring2string(pp->getAccessPolicy());
        case FIELD_decisionReason: return oppstring2string(pp->getDecisionReason());
        case FIELD_dataHash: return oppstring2string(pp->getDataHash());
        case FIELD_dataSize: return long2string(pp->getDataSize());
        case FIELD_dataType: return oppstring2string(pp->getDataType());
        case FIELD_consensusRound: return oppstring2string(pp->getConsensusRound());
        case FIELD_validatorCount: return long2string(pp->getValidatorCount());
        case FIELD_consensusReached: return bool2string(pp->getConsensusReached());
        case FIELD_signature: return oppstring2string(pp->getSignature());
        case FIELD_publicKey: return oppstring2string(pp->getPublicKey());
        case FIELD_signatureValid: return bool2string(pp->getSignatureValid());
        case FIELD_processingDelay: return double2string(pp->getProcessingDelay());
        case FIELD_validationDelay: return double2string(pp->getValidationDelay());
        default: return "";
    }
}

void BlockchainTransactionDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    BlockchainTransaction *pp = omnetpp::fromAnyPtr<BlockchainTransaction>(object); (void)pp;
    switch (field) {
        case FIELD_transactionId: pp->setTransactionId((value)); break;
        case FIELD_blockHash: pp->setBlockHash((value)); break;
        case FIELD_blockNumber: pp->setBlockNumber(string2long(value)); break;
        case FIELD_timestamp: pp->setTimestamp(string2simtime(value)); break;
        case FIELD_transactionType: pp->setTransactionType((value)); break;
        case FIELD_smartContract: pp->setSmartContract((value)); break;
        case FIELD_fromAddress: pp->setFromAddress((value)); break;
        case FIELD_toAddress: pp->setToAddress((value)); break;
        case FIELD_validatorId: pp->setValidatorId((value)); break;
        case FIELD_subject: pp->setSubject((value)); break;
        case FIELD_resource: pp->setResource((value)); break;
        case FIELD_action: pp->setAction((value)); break;
        case FIELD_environment: pp->setEnvironment((value)); break;
        case FIELD_accessGranted: pp->setAccessGranted(string2bool(value)); break;
        case FIELD_accessPolicy: pp->setAccessPolicy((value)); break;
        case FIELD_decisionReason: pp->setDecisionReason((value)); break;
        case FIELD_dataHash: pp->setDataHash((value)); break;
        case FIELD_dataSize: pp->setDataSize(string2long(value)); break;
        case FIELD_dataType: pp->setDataType((value)); break;
        case FIELD_consensusRound: pp->setConsensusRound((value)); break;
        case FIELD_validatorCount: pp->setValidatorCount(string2long(value)); break;
        case FIELD_consensusReached: pp->setConsensusReached(string2bool(value)); break;
        case FIELD_signature: pp->setSignature((value)); break;
        case FIELD_publicKey: pp->setPublicKey((value)); break;
        case FIELD_signatureValid: pp->setSignatureValid(string2bool(value)); break;
        case FIELD_processingDelay: pp->setProcessingDelay(string2double(value)); break;
        case FIELD_validationDelay: pp->setValidationDelay(string2double(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'BlockchainTransaction'", field);
    }
}

omnetpp::cValue BlockchainTransactionDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    BlockchainTransaction *pp = omnetpp::fromAnyPtr<BlockchainTransaction>(object); (void)pp;
    switch (field) {
        case FIELD_transactionId: return pp->getTransactionId();
        case FIELD_blockHash: return pp->getBlockHash();
        case FIELD_blockNumber: return pp->getBlockNumber();
        case FIELD_timestamp: return pp->getTimestamp().dbl();
        case FIELD_transactionType: return pp->getTransactionType();
        case FIELD_smartContract: return pp->getSmartContract();
        case FIELD_fromAddress: return pp->getFromAddress();
        case FIELD_toAddress: return pp->getToAddress();
        case FIELD_validatorId: return pp->getValidatorId();
        case FIELD_subject: return pp->getSubject();
        case FIELD_resource: return pp->getResource();
        case FIELD_action: return pp->getAction();
        case FIELD_environment: return pp->getEnvironment();
        case FIELD_accessGranted: return pp->getAccessGranted();
        case FIELD_accessPolicy: return pp->getAccessPolicy();
        case FIELD_decisionReason: return pp->getDecisionReason();
        case FIELD_dataHash: return pp->getDataHash();
        case FIELD_dataSize: return pp->getDataSize();
        case FIELD_dataType: return pp->getDataType();
        case FIELD_consensusRound: return pp->getConsensusRound();
        case FIELD_validatorCount: return pp->getValidatorCount();
        case FIELD_consensusReached: return pp->getConsensusReached();
        case FIELD_signature: return pp->getSignature();
        case FIELD_publicKey: return pp->getPublicKey();
        case FIELD_signatureValid: return pp->getSignatureValid();
        case FIELD_processingDelay: return pp->getProcessingDelay();
        case FIELD_validationDelay: return pp->getValidationDelay();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'BlockchainTransaction' as cValue -- field index out of range?", field);
    }
}

void BlockchainTransactionDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    BlockchainTransaction *pp = omnetpp::fromAnyPtr<BlockchainTransaction>(object); (void)pp;
    switch (field) {
        case FIELD_transactionId: pp->setTransactionId(value.stringValue()); break;
        case FIELD_blockHash: pp->setBlockHash(value.stringValue()); break;
        case FIELD_blockNumber: pp->setBlockNumber(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_timestamp: pp->setTimestamp(value.doubleValue()); break;
        case FIELD_transactionType: pp->setTransactionType(value.stringValue()); break;
        case FIELD_smartContract: pp->setSmartContract(value.stringValue()); break;
        case FIELD_fromAddress: pp->setFromAddress(value.stringValue()); break;
        case FIELD_toAddress: pp->setToAddress(value.stringValue()); break;
        case FIELD_validatorId: pp->setValidatorId(value.stringValue()); break;
        case FIELD_subject: pp->setSubject(value.stringValue()); break;
        case FIELD_resource: pp->setResource(value.stringValue()); break;
        case FIELD_action: pp->setAction(value.stringValue()); break;
        case FIELD_environment: pp->setEnvironment(value.stringValue()); break;
        case FIELD_accessGranted: pp->setAccessGranted(value.boolValue()); break;
        case FIELD_accessPolicy: pp->setAccessPolicy(value.stringValue()); break;
        case FIELD_decisionReason: pp->setDecisionReason(value.stringValue()); break;
        case FIELD_dataHash: pp->setDataHash(value.stringValue()); break;
        case FIELD_dataSize: pp->setDataSize(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_dataType: pp->setDataType(value.stringValue()); break;
        case FIELD_consensusRound: pp->setConsensusRound(value.stringValue()); break;
        case FIELD_validatorCount: pp->setValidatorCount(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_consensusReached: pp->setConsensusReached(value.boolValue()); break;
        case FIELD_signature: pp->setSignature(value.stringValue()); break;
        case FIELD_publicKey: pp->setPublicKey(value.stringValue()); break;
        case FIELD_signatureValid: pp->setSignatureValid(value.boolValue()); break;
        case FIELD_processingDelay: pp->setProcessingDelay(value.doubleValue()); break;
        case FIELD_validationDelay: pp->setValidationDelay(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'BlockchainTransaction'", field);
    }
}

const char *BlockchainTransactionDescriptor::getFieldStructName(int field) const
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

omnetpp::any_ptr BlockchainTransactionDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    BlockchainTransaction *pp = omnetpp::fromAnyPtr<BlockchainTransaction>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void BlockchainTransactionDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    BlockchainTransaction *pp = omnetpp::fromAnyPtr<BlockchainTransaction>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'BlockchainTransaction'", field);
    }
}

namespace omnetpp {

}  // namespace omnetpp

