#include "UDPSocket.h"
using namespace std;
#include <iostream>

int main() {
	// FIXME - make it do what recv_udp.cpp does but with UDPSocket instead
    UDPSocket s;
    const string message = "Hello, World!";
    const string host = "127.0.0.1";
    const u_short port = 10101;
    s.write(message, host, port);

    cout << "Sent UDP postcard  to " << host << ":" << port << endl;
    cout << "   (Message: '" << message << "')" << endl;


    return EXIT_SUCCESS;
}

