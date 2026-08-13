/**
 * ICE 1: implementation of UDPSocket class methods
 */
#include "UDPSocket.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>
#include <iostream>
using namespace std;

UDPSocket::UDPSocket(u_short port) {
	// FIXME - implement the ctor
    s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0){
        throw runtime_error(strerror(errno));
    }


    if(port > 0){
        sockaddr_in me = {};
        me.sin_family = AF_INET;
        me.sin_port = htons(port);
        me.sin_addr.s_addr = inet_addr("0.0.0.0");
        if (bind(s, (sockaddr *)&me, sizeof(me)) < 0){
            throw runtime_error(strerror(errno));
        }
    }
}

UDPSocket::~UDPSocket() {
    // FIXME - implement the dtor
    close(s);
}

void UDPSocket::write(const string &message, const string &host, const u_short &port) const {
	// FIXME - implement with sendto
    sockaddr_in to = {};
    to.sin_family = AF_INET;
    to.sin_port = htons(port);
    to.sin_addr.s_addr = inet_addr(host.c_str());// really need to translate to string
    ssize_t sent = sendto(s, message.c_str(), message.size(), 0, (sockaddr *)&to, sizeof(to));
    if (sent < 0)
        throw runtime_error(strerror(errno));
}

void UDPSocket::read(string &message, std::string &host, u_short &port) const {
	// FIXME - implement with recvfrom
    sockaddr_in them = {};
    char buffer[8192];
    ssize_t received;
    socklen_t them_len = sizeof(them);
    received = recvfrom(s, buffer, sizeof(buffer), 0, (sockaddr *)&them, &them_len);
    if (received < 0)
        throw runtime_error(strerror(errno));

    char *their_host = inet_ntoa(them.sin_addr);
    port = ntohs(them.sin_port);
    message = string(buffer);
    host = string(their_host);

}

