//
// IoT Data Message - Carries sensor data and metadata
// Based on thesis requirements for IoT sensor communication
//
message IoTData
{
    // Message identification
    int messageId;
    int sequenceNumber;
    simtime_t timestamp;
    
    // Source information
    string sourceId;
    string sensorType; // temperature, humidity, pressure, motion
    string deviceRole; // sensor, actuator, gateway
    string location; // indoor, outdoor, critical
    
    // Data payload
    double sensorValue;
    string dataUnit; // Celsius, %, Pa, etc.
    string dataType; // periodic, event-driven, alert
    
    // Security attributes for ABAC
    string securityLevel; // low, medium, high
    string accessPolicy; // ABAC policy reference
    bool encrypted; // Is data encrypted
    
    // Network information
    string sourceIP;
    int sourcePort;
    int dataSize @unit(B);
    
    // Quality of Service
    int priority; // 0-7 (0=highest priority)
    double reliability; // 0.0-1.0
}
