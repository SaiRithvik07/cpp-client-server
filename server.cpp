
#include <iostream>
#include <string>
#include <thread>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

using namespace std;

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

void handleClient(int clientSocket, int clientNumber) {

    cout << "Client " << clientNumber << " connected!\n";

    while (true) {

        string message = receiveMessage(clientSocket);

        if (message.empty()) {
            cout << "Client " << clientNumber << " disconnected.\n";
            break;
        }

        cout << "Client " << clientNumber << " sent: " << message << endl;

        string acknowledgement = "Message received successfully!\n";

        send(clientSocket, acknowledgement.c_str(),acknowledgement.size(), 0);
    }

    close(clientSocket);
}

int main() {

    int serverSocket;
    struct sockaddr_in serverAddress{};

    // 1. Create socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        cerr << "Socket creation failed!\n";
        return 1;
    }

    // 2. Allow reuse of the port
    int opt = 1;

    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 3. Configure server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(5000);

    // 4. Bind socket to port 5000
    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {

        cerr << "Binding failed!\n";
        close(serverSocket);
        return 1;
    }

    // 5. Start listening
    if (listen(serverSocket, 10) < 0) {

        cerr << "Listening failed!\n";
        close(serverSocket);
        return 1;
    }

    cout << "Server started on port 5000...\n";
    cout << "Waiting for clients...\n";

    int clientNumber = 0;

    // 6. Accept clients continuously
    while (true) {

        int clientSocket = accept(serverSocket, nullptr, nullptr);

        if (clientSocket < 0) {
            cerr << "Client connection failed!\n";
            continue;
        }

        clientNumber++;

        // 7. Create a separate thread for each client
        thread clientThread(handleClient, clientSocket, clientNumber);

        clientThread.detach();
    }

    close(serverSocket);
    return 0;
}
