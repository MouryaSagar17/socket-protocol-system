#include "logger.h"
#include <fstream>
#include <mutex>
#include <chrono>
#include <ctime>

static std::ofstream logFile;
static std::mutex logMutex;

namespace logger {
    void init(const std::string &filename) {
        std::lock_guard<std::mutex> guard(logMutex);
        if (logFile.is_open()) logFile.close();
        logFile.open(filename, std::ios::out | std::ios::app);
    }

    void log(const std::string &message) {
        std::lock_guard<std::mutex> guard(logMutex);
        if (!logFile.is_open()) return;
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        logFile << std::ctime(&t) << " - " << message << std::endl;
    }
}
