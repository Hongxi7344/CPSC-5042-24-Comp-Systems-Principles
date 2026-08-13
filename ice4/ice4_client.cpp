#include "TCPClient.h"
using namespace std;


int main(int argc, char *argv[]) {
	// FIXME

    if (argc < 4) {
        cerr << "usage: ice4_client hostname port message" << endl;
        return EXIT_FAILURE;
    }
    int port = atoi(argv[2]);
    if (port < 1 || port >= 1 << 16) {
        cerr << "invalid port " << port << endl;
        return EXIT_FAILURE;
    }

    string host(argv[1]);
    TCPClient client(host, (u_short) port);
    cout << "Connected to " << host << ":" << port << endl;

    string message(argv[3]);
    client.send_request(message);
    cout << "Sent to server: '" << message << "'" << endl;


    message = client.get_response();
    cout << "Received from server: '" << message << "'" << endl;


    return EXIT_SUCCESS;
}

