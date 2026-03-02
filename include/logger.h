#ifndef LOGGER_H
#define LOGGER_H

#include <string>

namespace logger {
    void init(const std::string &filename);
    void log(const std::string &message);
}

#endif // LOGGER_H
