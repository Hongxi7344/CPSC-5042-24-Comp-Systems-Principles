#include "UDPSocket.h"
#include <iostream>
using namespace std;

int main() {
	// FIXME: make it do what recv_udp.cpp does using UDPSocket instead
    UDPSocket s(10101);
    string your_message, your_host;
    u_short your_port;
    s.read(your_message,your_host, your_port);

    cout << "Received postcard from " << your_host << ":" << your_port << endl;
    cout << "   (Message: '" << your_message << "')" << endl;

}

