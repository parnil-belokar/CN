#include <iostream>
#include <string>
#include <thread>
#include <winsock2.h>
using namespace std;

// Function for sending messages
void sendMessages(SOCKET clientSocket) {
    string message;

    while (getline(cin, message)) {
        if (message == "exit")
            break;

        if (send(clientSocket, message.c_str(),
                 message.size(), 0) == SOCKET_ERROR)
            break;
    }

    shutdown(clientSocket, SD_SEND);
}

// Function for receiving messages
void receiveMessages(SOCKET clientSocket) {
    char buffer[1024];

    while (true) {
        int bytes = recv(clientSocket, buffer, 1023, 0);

        if (bytes <= 0)
            break;

        buffer[bytes] = '\0';

        cout << "Client: " << buffer << endl;
    }

    cout << "Client stopped sending. Type exit to close." << endl;
}

int main() {
    // Initialize Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create TCP socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    sockaddr_in serverAddress = {};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(serverSocket, (sockaddr*)&serverAddress,
         sizeof(serverAddress));

    // Listen for connection
    listen(serverSocket, 1);

    cout << "Waiting for client..." << endl;

    // Accept connection
    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    cout << "Client connected!" << endl;
    cout << "Type messages or exit to stop." << endl;

    // Create two threads
    thread sender(sendMessages, clientSocket);
    thread receiver(receiveMessages, clientSocket);

    // Wait for both threads to complete
    sender.join();
    receiver.join();

    // Close sockets
    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();

    return 0;
}
