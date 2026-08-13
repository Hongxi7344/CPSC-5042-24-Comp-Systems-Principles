#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <cstring>
#include <iostream>
using namespace std;

void be_a_client(const char *host, u_short port, const char *message) {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0)
        throw runtime_error(strerror(errno));

    hostent *answer;
    answer = gethostbyname(host);
    if (answer == nullptr)
        throw runtime_error(strerror(h_errno));

    sockaddr_in to = {};
    to.sin_family = AF_INET;
    to.sin_addr.s_addr = *(in_addr_t *)answer->h_addr;
    to.sin_port = htons(port);
    if (connect(s, (struct sockaddr *) &to, sizeof(to)) < 0)
        throw runtime_error(strerror(errno));
    cout << "Connected to " << host << ":" << port << endl;

    ssize_t sent = send(s, message, strlen(message), 0);
    if (sent < 0)
        throw runtime_error(strerror(errno));
    cout << "Sent to server: '" << message << "'" << endl;

    char buffer[4096];
    ssize_t received = recv(s, buffer, sizeof(buffer), 0);
    if (received < 0)
        throw runtime_error(strerror(errno));
    cout << "Received from server: '" << buffer << "'" << endl;

    close(s);
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        cerr << "usage: client_tcp hostname port message" << endl;
        return EXIT_FAILURE;
    }
    int port = atoi(argv[2]);
    if (port < 1 || port >= 1 << 16) {
        cerr << "invalid port " << port << endl;
        return EXIT_FAILURE;
    }
    be_a_client(argv[1], (u_short) port, argv[3]);
    return EXIT_SUCCESS;
}

