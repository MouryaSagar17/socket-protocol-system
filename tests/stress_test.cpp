#include <thread>
#include <vector>
#include <iostream>
#include <cstdlib>

// A simple stress test that launches multiple clients connecting to localhost
void clientThread(int id) {
    // on real test would spawn executable or reuse code
    std::cout << "Client " << id << " would connect." << std::endl;
}

int main() {
    const int CLIENTS = 10;
    std::vector<std::thread> threads;
    for (int i = 0; i < CLIENTS; ++i) {
        threads.emplace_back(clientThread, i);
    }
    for (auto &t : threads) t.join();
    std::cout << "Stress test completed." << std::endl;
    return 0;
}
