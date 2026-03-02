cmake_minimum_required(VERSION 3.10)
project(SocketProtocolSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# Sources
set(SRC
    src/server.cpp
    src/client.cpp
    src/protocol.cpp
    src/logger.cpp
)

add_executable(server src/server.cpp src/protocol.cpp src/logger.cpp)
add_executable(client src/client.cpp src/protocol.cpp src/logger.cpp)
add_executable(stress_test tests/stress_test.cpp)

# Link Winsock on Windows
if (WIN32)
    target_link_libraries(server ws2_32)
    target_link_libraries(client ws2_32)
endif()
