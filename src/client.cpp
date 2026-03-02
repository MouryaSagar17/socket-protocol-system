#include "protocol.h"
#include "logger.h"
#include <iostream>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cout << "Usage: client <server_ip>" << std::endl;
        return 1;
    }
    logger::init("log.txt");
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);
#endif
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9000);
    inet_pton(AF_INET, argv[1], &serverAddr.sin_addr);
    connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr));

    // send a sample data packet over TCP
    ProtocolHeader hdr{};
    hdr.version = 1;
    hdr.packetType = PKT_DATA;
    hdr.seqNumber = 1;
    std::string payload = "Hello, server";
    hdr.payloadLength = payload.size();
    std::vector<uint8_t> headerBuf = serializeHeader(hdr);
    hdr.checksum = computeChecksum(reinterpret_cast<const uint8_t*>(payload.data()), payload.size());
    memcpy(&headerBuf[10], &hdr.checksum, sizeof(hdr.checksum));
    send(sock, reinterpret_cast<const char*>(headerBuf.data()), headerBuf.size(), 0);
    send(sock, payload.data(), payload.size(), 0);

    // Example of reliable UDP mode (not full implementation)
    int udpSock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in udpAddr = serverAddr;
    std::vector<uint8_t> pkt = headerBuf;
    pkt.insert(pkt.end(), payload.begin(), payload.end());
    sendto(udpSock, reinterpret_cast<const char*>(pkt.data()), pkt.size(), 0,
           (sockaddr*)&udpAddr, sizeof(udpAddr));
    // wait for ACK
    char ackBuf[64];
    recvfrom(udpSock, ackBuf, sizeof(ackBuf), 0, nullptr, nullptr);
    close(udpSock);

    char buf[1024];
    ssize_t n = recv(sock, buf, sizeof(buf), 0);
    if (n > 0) {
        std::cout << "Received reply" << std::endl;
    }
#ifdef _WIN32
    closesocket(sock);
    WSACleanup();
#else
    close(sock);
#endif
    return 0;
}
