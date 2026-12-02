
#include <iostream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

using namespace std;

// Receive the server's acknowledgement
string receiveMessage(int clientSocket) {

    string message;
    char ch;

    while (true) {

        int bytes = recv(clientSocket, &ch, 1, 0);

        if (bytes <= 0) {
            return "";
        }

        if (ch == '\n') {
            break;
        }

        message += ch;
    }

    return message;
}

// Send all bytes, even if send() writes partially
bool sendAll(int socketFD, const string& message) {

    size_t totalSent = 0;

    while (totalSent < message.size()) {

        int bytes = send(socketFD,message.c_str() + totalSent,message.size() - totalSent,0);

        if (bytes <= 0) {
            return false;
        }

        totalSent += bytes;
    }

    return true;
}

int main() {

    int clientSocket;
    struct sockaddr_in serverAddress{};

    // 1. Create client socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0) {
        cerr << "Socket creation failed!\n";
        return 1;
    }

    // 2. Configure server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(5000);

    inet_pton(AF_INET, "127.0.0.1",&serverAddress.sin_addr);

    // 3. Connect to the server
    if (connect(clientSocket,(struct sockaddr*)&serverAddress,sizeof(serverAddress)) < 0) {

        cerr << "Connection to server failed!\n";
        close(clientSocket);
        return 1;
    }

    cout << "Connected to server successfully!\n";

    string message;

    // 4. Send messages continuously
    while (true) {

        cout << "\nEnter message (/quit to exit): ";

        getline(cin, message);

        if (message == "/quit") {
            break;
        }

        if (message.empty()) {
            cout << "Please enter a message.\n";
            continue;
        }

        // Add newline as message delimiter
        if (!sendAll(clientSocket, message + "\n")) {
            cerr << "Sending failed!\n";
            break;
        }

        // 5. Receive acknowledgement
        string response = receiveMessage(clientSocket);

        if (response.empty()) {
            cout << "Server disconnected!\n";
            break;
        }

        cout << "Server acknowledgement: " << response << endl;
    }

    // 6. Close connection
    close(clientSocket);

    cout << "Disconnected from server.\n";

    return 0;
}
