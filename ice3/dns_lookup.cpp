#include <netdb.h>
#include <arpa/inet.h>
#include <cstring>
#include <stdexcept>
#include <iostream>
using namespace std;

int main() {
    string hostname;
    cout << "Hostname: ";
    cin >> hostname;
    hostent *answer = gethostbyname(hostname.c_str());
    if (answer == nullptr)
        throw runtime_error(strerror(h_errno));
    cout << "h_name: " << answer->h_name << endl;
    char *their_address = inet_ntoa(*(in_addr *)answer->h_addr);
    cout << "h_addr: " << their_address << endl;
    return EXIT_SUCCESS;
}
