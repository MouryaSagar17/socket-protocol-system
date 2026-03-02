#include "protocol.h"
#include <cstring>
#include <arpa/inet.h> // for htonl, ntohl if UNIX-like; on Windows may need winsock2

uint32_t computeChecksum(const uint8_t *data, size_t len) {
    uint32_t sum = 0;
    for (size_t i = 0; i < len; ++i) {
        sum += data[i];
    }
    return sum;
}

std::vector<uint8_t> serializeHeader(const ProtocolHeader &hdr) {
    std::vector<uint8_t> buf(sizeof(ProtocolHeader));
    buf[0] = hdr.version;
    buf[1] = hdr.packetType;
    uint32_t seq = htonl(hdr.seqNumber);
    uint32_t len = htonl(hdr.payloadLength);
    uint32_t chk = htonl(hdr.checksum);
    memcpy(&buf[2], &seq, sizeof(seq));
    memcpy(&buf[6], &len, sizeof(len));
    memcpy(&buf[10], &chk, sizeof(chk));
    return buf;
}

ProtocolHeader deserializeHeader(const uint8_t *data, size_t len) {
    ProtocolHeader hdr {0,0,0,0,0};
    if (len < sizeof(ProtocolHeader)) return hdr;
    hdr.version = data[0];
    hdr.packetType = data[1];
    uint32_t seq, plen, chk;
    memcpy(&seq, &data[2], sizeof(seq));
    memcpy(&plen, &data[6], sizeof(plen));
    memcpy(&chk, &data[10], sizeof(chk));
    hdr.seqNumber = ntohl(seq);
    hdr.payloadLength = ntohl(plen);
    hdr.checksum = ntohl(chk);
    return hdr;
}
