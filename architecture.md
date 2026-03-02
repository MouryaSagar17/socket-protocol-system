# Architecture Overview

The system is designed to mimic a simple protocol stack. The core concepts include:

- **Protocol Header:** Defined in `protocol.h`. Contains version, packet type (DATA, ACK, CONTROL), sequence number for ordering and reliability, payload length, and a checksum.
- **Serialization/Deserialization:** Functions convert between raw bytes and `ProtocolHeader` struct to prepare packets for network transmission.
- **Server:** A multi-threaded TCP server (`server.cpp`) that accepts connections and echoes received packets. It logs connection events and data handling. There are placeholders for UDP mode with reliability (ACK handling, timeouts).
- **Client:** Connects to server, builds a packet with header and payload, calculates checksum, and sends the data.
- **Logging:** Thread-safe logger outputs to `log.txt` with timestamps. Used by both server and client.
- **Tests:** A simple stress test spawns multiple threads representing clients.

This layout imitates a mini protocol stack by separating header processing, transport logic, and application code.
