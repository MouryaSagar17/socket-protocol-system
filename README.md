# Socket-Based Protocol System

This project implements a simple network protocol stack with custom headers, multi-client support, logging, and basic performance metrics. It includes both server and client applications and a stress test module.

## Features

- Custom protocol header with version, packet type, sequence number, payload length, checksum
- Multi-threaded server supporting multiple simultaneous clients
- Reliable UDP mode example with ACK and retransmission logic (skeleton comments)
- Logging system writing to `log.txt` with timestamps
- Basic performance metrics printed to console (transfer speed, packet drop count)

## Building

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Running

1. Start server: `./server`
2. Run client: `./client 127.0.0.1`
   - the client contains both TCP and a rudimentary UDP send with ACK
3. Execute stress test: `./stress_test`

## Architecture
See [architecture.md](architecture.md) for protocol design details.
