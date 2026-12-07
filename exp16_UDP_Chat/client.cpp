#include <iostream>
#include <string>
#include <thread>
#include <winsock2.h>
using namespace std;

// Sending function
void sendMessages(SOCKET clientSocket,
                  sockaddr_in serverAddress) {

    string message;

    while (getline(cin, message)) {

        if (message == "exit") {
            sendto(clientSocket, message.c_str(),
                   message.size(), 0,
                   (sockaddr*)&serverAddress,
                   sizeof(serverAddress));
            break;
        }

        sendto(clientSocket, message.c_str(),
               message.size(), 0,
               (sockaddr*)&serverAddress,
               sizeof(serverAddress));
    }
}

// Receiving function
void receiveMessages(SOCKET clientSocket) {

    char buffer[1024];
    sockaddr_in senderAddress;
    int addressSize = sizeof(senderAddress);

    while (true) {

        int bytes = recvfrom(clientSocket, buffer,
                             1023, 0,
                             (sockaddr*)&senderAddress,
                             &addressSize);

        if (bytes == SOCKET_ERROR)
            break;

        buffer[bytes] = '\0';

        if (string(buffer) == "exit")
            break;

        cout << "Server: " << buffer << endl;
    }

    cout << "Server stopped sending. Type exit to close." << endl;
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create UDP socket
    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    // Client address
    sockaddr_in clientAddress = {};

    clientAddress.sin_family = AF_INET;
    clientAddress.sin_port = htons(8081);
    clientAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind client socket
    if (bind(clientSocket, (sockaddr*)&clientAddress,
             sizeof(clientAddress)) == SOCKET_ERROR) {

        cout << "Binding failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Server address
    sockaddr_in serverAddress = {};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "UDP Client started!" << endl;
    cout << "Type messages or exit to stop." << endl;

    // Create threads
    thread sender(sendMessages, clientSocket, serverAddress);
    thread receiver(receiveMessages, clientSocket);

    // Wait for threads
    sender.join();
    receiver.join();

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
