#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <cstdint>
#include <vector>

// Custom protocol header definition
struct ProtocolHeader {
    uint8_t version;        // protocol version
    uint8_t packetType;     // e.g., DATA, ACK, CONTROL
    uint32_t seqNumber;     // sequence number for reliability
    uint32_t payloadLength; // length of following payload
    uint32_t checksum;      // simple checksum over header+payload
};

// Packet types
enum PacketType : uint8_t {
    PKT_DATA = 1,
    PKT_ACK  = 2,
    PKT_CONTROL = 3
};

// Serialize header to a byte vector (network byte order)
std::vector<uint8_t> serializeHeader(const ProtocolHeader &hdr);
ProtocolHeader deserializeHeader(const uint8_t *data, size_t len);

uint32_t computeChecksum(const uint8_t *data, size_t len);

#endif // PROTOCOL_H
