/**
 * This program implements a transaction coordinator that manages transactions
 * between two participants. It ensures transactions are either committed or
 * aborted based on responses from the participants.
 * Usage of the program requires specifying a log file, transaction amount,
 * source and destination hosts, ports, and account IDs.
 *
 *  @author Hongxi Zhang
 *
 */

#include "TCPClient.h"
#include <vector>
#include <sstream>
#include <fstream>
#include <string>
#include <iostream>
#include <cstdlib>
using namespace std;

// Coordinator class to manage transactions between two participants
class Coordinator {
public:
    // Constructor initializes the log file path
    explicit Coordinator(const std::string& logFile) : logFile(logFile) {}

    // Perform a transaction between two accounts on different hosts
    void performTransaction(const std::string& fromHost, unsigned short fromPort,
                            const std::string& fromAccount,
                            const std::string& toHost, unsigned short toPort,
                            const std::string& toAccount, float amount) {
        // Log transaction details
        std::ostringstream logEntry;
        logEntry << "\nTransaction: $" << amount << "\n"
                 << "   From: " << fromHost << ":" << fromPort << " account #"
                 << fromAccount << "\n"
                 << "   To:   " << toHost << ":" << toPort << " account #"
                 << toAccount;
        log(logEntry.str());

        try {
            // Establish connections to both participants
            TCPClient fromClient(fromHost, fromPort);
            TCPClient toClient(toHost, toPort);

            // Log connection success
            log("Connected to participant " + fromHost + ":"
            + std::to_string(fromPort));
            log("Connected to participant " + toHost + ":"
            + std::to_string(toPort));

            // Send vote requests
            fromClient.send_request("VOTE-REQUEST " + fromAccount
            + " -" + std::to_string(amount));
            toClient.send_request("VOTE-REQUEST " + toAccount
            + " " + std::to_string(amount));
            log("Sending message 'VOTE-REQUEST " + fromAccount
            + " -" + std::to_string(amount) + "' to " + fromHost + ":"
            + std::to_string(fromPort));
            log("Sending message 'VOTE-REQUEST " + toAccount + " "
            + std::to_string(amount) + "' to " + toHost + ":"
            + std::to_string(toPort));

            // Receive responses
            std::string fromResponse = fromClient.get_response();
            std::string toResponse = toClient.get_response();

            // Determine action based on votes
            if (fromResponse == "VOTE-COMMIT" && toResponse == "VOTE-COMMIT") {
                fromClient.send_request("GLOBAL-COMMIT");
                toClient.send_request("GLOBAL-COMMIT");
                log("Sending message 'GLOBAL-COMMIT' to " + fromHost
                + ":" + std::to_string(fromPort));
                log("Sending message 'GLOBAL-COMMIT' to " + toHost
                + ":" + std::to_string(toPort));
                log("Transaction committed");
            } else {
                fromClient.send_request("GLOBAL-ABORT");
                toClient.send_request("GLOBAL-ABORT");
                log("Sending message 'GLOBAL-ABORT' to " + fromHost
                + ":" + std::to_string(fromPort));
                log("Sending message 'GLOBAL-ABORT' to " + toHost
                + ":" + std::to_string(toPort));
                log("Transaction committed");
            }

            // Await ACKs
            fromClient.get_response();  // Wait for ACK
            toClient.get_response();  // Wait for ACK
        } catch (const std::runtime_error& e) {
            log("Error during transaction: " + std::string(e.what()));
        }
    }

private:
    // Path to the log file
    std::string logFile;

    // Log a message to the log file
    void log(const std::string& message) {
        std::ofstream logStream(logFile, std::ofstream::app);
        logStream << message << std::endl;
        logStream.close();
    }

};

int main(int argc, char* argv[]) {
    if (argc < 9) {
        std::cerr << "Usage: " << argv[0]
        << " logFile amount fromHost fromPort fromAccount toHost toPort toAccount\n";
        std::exit(EXIT_FAILURE);
    }

    // Parse command line arguments
    std::string logFile = argv[1];
    float amount = std::stof(argv[2]);
    std::string fromHost = argv[3];
    u_short fromPort = static_cast<u_short>(std::stoi(argv[4]));
    std::string fromAccount = argv[5];
    std::string toHost = argv[6];
    u_short toPort = static_cast<u_short>(std::stoi(argv[7]));
    std::string toAccount = argv[8];

    // Create a Coordinator object and perform the transaction
    Coordinator coordinator(logFile);
    coordinator.performTransaction(fromHost, fromPort, fromAccount, toHost,
                                   toPort, toAccount, amount);

    return 0;
}


