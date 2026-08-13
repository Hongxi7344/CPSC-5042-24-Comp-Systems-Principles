#include "TCPServer.h"
using namespace std;


class ICE4Server : public TCPServer {
public:
    explicit ICE4Server(u_short listening_port) : TCPServer(listening_port) {}

protected:
	// FIXME
    void start_client(const string &their_host, u_short their_port) {
        cout << "Accepted connection from " << their_host << ":" << their_port << endl;
    }

    bool process(const string &request) override{
        cout << "Received request: '" << request << "'" << endl;

        string response = request;
        respond(response);

        return false;
    }
};

int main(int argc, char *argv[]) {
	// FIXME
    if (argc < 2) {
        cerr << "usage: server_tcp port" << endl;
        return EXIT_FAILURE;
    }
    int port = atoi(argv[1]);
    if (port < 1 || port >= 1 << 16) {
        cerr << "invalid port " << port << endl;
        return EXIT_FAILURE;
    }

    cout << "Serving on port " << port << endl;
    ICE4Server server((u_short) port);
    server.serve();
    return EXIT_SUCCESS;
}

