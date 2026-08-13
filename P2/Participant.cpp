/**
 * This program implements a transaction participant using a TCP server
 * architecture.
 * It accepts transactions in the form of credit or debit requests, processes
 * votes for commit or abort based on account balances, and can log all the
 * actions. Usage of the program requires specifying a port number, an accounts
 * file (to store account balances), and a log file (for transaction logs).
 *
 * @author Hongxi Zhang
 *
 */
#include "TCPServer.h"
#include <fstream>
#include <unordered_map>
#include <sstream>
#include <string>
#include <iostream>
#include <cstdlib>
using namespace std;

// Participant inherits from TCPServer to manage TCP connections and handle
// transaction requests.
class Participant : public TCPServer {
public:
    // TCP port on which the server will listen.
    u_short port;

    // Constructor initializes the TCP server, loads accounts from file and
    // sets up logging.
    Participant(u_short port, const std::string& accountsFile,
                const std::string& logFile)
            : TCPServer(port),port(port),
            accountsFile(accountsFile), logFile(logFile) {
        loadAccounts();
    }

protected:
    // Starts the TCP client for a connection; logs the initiation state.
    void start_client(const std::string &their_host, u_short their_port) override {
        log("\nTransaction service on port " + std::to_string(port)
        + " (Ctrl-C to stop)\nAccepting coordinator connection. State: INIT");
    }

    // Processes incoming requests and responds based on transaction logic.
    bool process(const std::string &request) override {
        std::istringstream iss(request);
        std::string command, account_id;
        float amount;
        iss >> command >> account_id >> amount;

        if (command == "VOTE-REQUEST") {
            if (accounts.count(account_id) && (accounts[account_id] >= -amount || amount > 0)) {
                // Adjust balance by amount (negative for deductions, positive for additions)
                accounts[account_id] += amount;
                log("Holding " + std::to_string(amount)
                + " from account " + account_id);
                log("Got VOTE-REQUEST, replying VOTE-COMMIT. State: READY");
                respond("VOTE-COMMIT");
            } else {
                log("Got VOTE-REQUEST, replying VOTE-ABORT. State: ABORT");
                respond("VOTE-ABORT");
            }
            return true;
        } else if (command == "GLOBAL-COMMIT") {
            updateAccountFile();
            log("Got GLOBAL-COMMIT, replying ACK. State: COMMIT");
            log("Committing " + std::to_string(amount)
            + " from account " + account_id);
            respond("ACK");
            return false;
        } else if (command == "GLOBAL-ABORT") {
            accounts[account_id] -= amount; // Reverse the temporary holding
            log("Got GLOBAL-ABORT, replying ACK. State: ABORT");
            log("Releasing hold from account " + account_id);
            respond("ACK");
            return false;
        }
        return true;
    }


private:
    // File path to the account balances file
    std::string accountsFile;
    // File path to the log file.
    std::string logFile;
    // Stores account IDs and their corresponding balances.
    std::unordered_map<std::string, float> accounts;

    // Loads account balances from a file.
    void loadAccounts() {
        std::ifstream file(accountsFile);
        std::string id;
        float balance;
        while (file >> balance >> id) {
            accounts[id] = balance;
        }
    }

    // Updates the account balances file.
    void updateAccountFile() {
        std::ofstream file(accountsFile, std::ofstream::trunc);
        for (const auto& [id, balance] : accounts) {
            file << balance << " " << id << std::endl;
        }
    }

    // Appends messages to the log file.
    void log(const std::string& message) {
        std::ofstream logStream(logFile, std::ofstream::app);
        logStream << message << std::endl;
    }
};



int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " port accountsFile logFile\n";
        std::exit(EXIT_FAILURE);
    }

    u_short port = static_cast<u_short>(std::stoi(argv[1]));
    std::string accountsFile = argv[2];
    std::string logFile = argv[3];

    try {
        Participant server(port, accountsFile, logFile);
        server.serve();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        std::exit(EXIT_FAILURE);
    }

    return 0;
}




