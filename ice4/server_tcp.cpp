#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>
#include <iostream>
using namespace std;

string process_request(const string &request) {
    string response(request);
    for (u_long i = 0, j = response.length() - 1; i <= j; i++, j--)
        swap(response[i], response[j]);
    return response;
}

void be_a_server(u_short port) {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0)
        throw runtime_error(strerror(errno));

    sockaddr_in me = {};
    me.sin_family = AF_INET;
    me.sin_port = htons(port);
    me.sin_addr.s_addr = inet_addr("0.0.0.0");
    if (bind(s, (sockaddr *) &me, sizeof(me)) < 0)
        throw runtime_error(strerror(errno));

    listen(s, 1);
    cout << "Serving on port " << port << endl;

    int client_count;
    for (client_count = 0; client_count < 5; client_count++) {
        sockaddr_in them = {};
        socklen_t them_len = sizeof(them);
        int client = accept(s, (sockaddr *) &them, &them_len);
        if (client < 0)
            throw runtime_error(strerror(errno));
        char *their_host = inet_ntoa(them.sin_addr);
        u_short their_port = ntohs(them.sin_port);
        cout << "Accepted connection from " << their_host << ":" << their_port << endl;

        char buffer[1024];
        ssize_t received = recv(client, buffer, sizeof(buffer), 0);
        if (received < 0)
            throw runtime_error(strerror(errno));
        buffer[received] = '\0';  // null-terminate c-style string
        string request(buffer);
        cout << "Received request: '" << request << "'" << endl;

        string response = process_request(request);
        ssize_t sent = send(client, response.c_str(), response.length(), 0);
        if (sent < 0)
            throw runtime_error(strerror(errno));
        cout << "Sent reversed response: '" << response << "'" << endl;

        close(client);
        cout << "Closed server connection" << endl;
    }
    close(s);
    cout << "Closed server after serving " << client_count << " clients" << endl;
}


int main(int argc, char *argv[]) {
    if (argc < 2) {
        cerr << "usage: server_tcp port" << endl;
        return EXIT_FAILURE;
    }
    int port = atoi(argv[1]);
    if (port < 1 || port >= 1 << 16) {
        cerr << "invalid port " << port << endl;
        return EXIT_FAILURE;
    }
    be_a_server((u_short) port);
    return EXIT_SUCCESS;
}

