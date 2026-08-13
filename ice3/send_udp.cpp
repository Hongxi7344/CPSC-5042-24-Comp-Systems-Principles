#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>
#include <iostream>
using namespace std;

static const u_short PORT = 10101;
static const char *HOST = "10.124.72.21";

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0)
        throw runtime_error(strerror(errno));

    char message[] = "Hello, world!";
    sockaddr_in to = {};
    to.sin_family = AF_INET;
    to.sin_port = htons(PORT);
    to.sin_addr.s_addr = inet_addr(HOST);
    ssize_t sent = sendto(s, message, sizeof(message), 0, (sockaddr *)&to, sizeof(to));
    if (sent < 0)
        throw runtime_error(strerror(errno));
    close(s);

    cout << "Sent UDP postcard with " << sent << " bytes to " << HOST << ":" << PORT << endl;
    cout << "   (Message: '" << message << "')" << endl;

    return EXIT_SUCCESS;
}

