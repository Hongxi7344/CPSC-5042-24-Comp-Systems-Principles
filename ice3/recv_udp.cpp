#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>
#include <iostream>
using namespace std;

static const u_short MY_PORT = 10101;
static const char *MY_HOST = "0.0.0.0";

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0)
        throw runtime_error(strerror(errno));

    sockaddr_in me = {};
    me.sin_family = AF_INET;
    me.sin_port = htons(MY_PORT);
    me.sin_addr.s_addr = inet_addr(MY_HOST);
    if (bind(s, (sockaddr *)&me, sizeof(me)) < 0)
        throw runtime_error(strerror(errno));

    sockaddr_in them = {};
    char message[1024];
    ssize_t received;
    socklen_t them_len = sizeof(them);
    received = recvfrom(s, message, sizeof(message), 0, (sockaddr *)&them, &them_len);
    if (received < 0)
        throw runtime_error(strerror(errno));
    close(s);

    char *their_host = inet_ntoa(them.sin_addr);
    int their_port = ntohs(them.sin_port);
    cout << "Received UDP postcard with " << received << " bytes";
    cout << " from " << their_host << ":" << their_port << endl;
    cout << "   (Message: '" << message << "')" << endl;

    return EXIT_SUCCESS;
}

