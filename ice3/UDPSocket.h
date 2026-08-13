/**
* UDP socket wrapper class
*/

#pragma once
#include <sys/types.h>
#include <string>

class UDPSocket {
public:
    explicit UDPSocket(u_short port = 0);
    ~UDPSocket();
    UDPSocket(const UDPSocket&) = delete;
    UDPSocket& operator=(const UDPSocket&) = delete;
    void write(const std::string &message_to_send, const std::string &host, const u_short &port) const;
    void read(std::string &message_received, std::string &host, u_short &port) const;
private:
    int s;
};
