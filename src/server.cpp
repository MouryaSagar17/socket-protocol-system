#include "protocol.h"
#include "logger.h"
#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

const int PORT = 9000;
std::atomic<bool> running(true);
static std::atomic<uint64_t> totalBytes(0);
static std::atomic<uint64_t> totalPackets(0);
static std::atomic<uint64_t> droppedPackets(0);

void handleClient(int clientSock, sockaddr_in clientAddr) {
    char buffer[1024];
    logger::log("New connection from " + std::string(inet_ntoa(clientAddr.sin_addr)));
    while (running) {
        ssize_t len = recv(clientSock, buffer, sizeof(buffer), 0);
        if (len <= 0) break;
        totalBytes += len;
        totalPackets++;
        // parse header
        ProtocolHeader hdr = deserializeHeader(reinterpret_cast<uint8_t*>(buffer), len);
        // For now, always echo back
        send(clientSock, buffer, len, 0);
    }
#ifdef _WIN32
    closesocket(clientSock);
#else
    close(clientSock);
#endif
    logger::log("Connection closed");
}

int main() {
    logger::init("log.txt");
    logger::log("Server starting");
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);
#endif
    // TCP socket for connection-oriented mode
    int serverSock = socket(AF_INET, SOCK_STREAM, 0);
    // UDP socket for reliable datagram mode
    int udpSock = socket(AF_INET, SOCK_DGRAM, 0);

    // Bind addresses
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);
    bind(serverSock, (sockaddr*)&serverAddr, sizeof(serverAddr));
    bind(udpSock, (sockaddr*)&serverAddr, sizeof(serverAddr));

    listen(serverSock, 5);

    // Placeholder: spawn a thread to handle UDP
    std::thread udpThread([&](){
        char buf[2048];
        sockaddr_in client;
        socklen_t clilen = sizeof(client);
        while (running) {
            ssize_t n = recvfrom(udpSock, buf, sizeof(buf), 0, (sockaddr*)&client, &clilen);
            if (n <= 0) continue;
            // parse hdr, send ACK back, retransmit handling would go here
            ProtocolHeader hdr = deserializeHeader(reinterpret_cast<uint8_t*>(buf), n);
            if (hdr.packetType == PKT_DATA) {
                // send ACK
                ProtocolHeader ack{hdr.version, PKT_ACK, hdr.seqNumber, 0, 0};
                auto ackBuf = serializeHeader(ack);
                sendto(udpSock, reinterpret_cast<const char*>(ackBuf.data()), ackBuf.size(), 0,
                       (sockaddr*)&client, clilen);
            }
        }
    });
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);
    bind(serverSock, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSock, 5);
    std::vector<std::thread> threads;
    // spawn a metrics thread
    std::thread metricsThread([](){
        while (running) {
            std::this_thread::sleep_for(std::chrono::seconds(5));
            uint64_t bytes = totalBytes.load();
            uint64_t pkts = totalPackets.load();
            uint64_t drops = droppedPackets.load();
            std::cout << "[stats] bytes=" << bytes << " pkts=" << pkts << " drops=" << drops << std::endl;
            logger::log("Stats: bytes=" + std::to_string(bytes) + " packets=" + std::to_string(pkts) + " drops=" + std::to_string(drops));
        }
    });
    while (running) {
        sockaddr_in clientAddr;
        socklen_t addrLen = sizeof(clientAddr);
        int clientSock = accept(serverSock, (sockaddr*)&clientAddr, &addrLen);
        if (clientSock < 0) continue;
        threads.emplace_back(handleClient, clientSock, clientAddr);
        if (threads.size() > 50) {
            // join some
            threads.front().join();
            threads.erase(threads.begin());
        }
    }
    for (auto &t : threads) t.join();
    running = false;
    metricsThread.join();
    udpThread.join();
#ifdef _WIN32
    closesocket(serverSock);
    closesocket(udpSock);
    WSACleanup();
#else
    close(serverSock);
    close(udpSock);
#endif
    logger::log("Server shutting down");
    return 0;
}
