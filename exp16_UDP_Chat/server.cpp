#include <iostream>
#include <string>
#include <thread>
#include <winsock2.h>
using namespace std;

// Sending function
void sendMessages(SOCKET serverSocket,
                  sockaddr_in clientAddress) {

    string message;

    while (getline(cin, message)) {

        if (message == "exit") {
            sendto(serverSocket, message.c_str(),
                   message.size(), 0,
                   (sockaddr*)&clientAddress,
                   sizeof(clientAddress));
            break;
        }

        sendto(serverSocket, message.c_str(),
               message.size(), 0,
               (sockaddr*)&clientAddress,
               sizeof(clientAddress));
    }
}

// Receiving function
void receiveMessages(SOCKET serverSocket) {

    char buffer[1024];
    sockaddr_in senderAddress;
    int addressSize = sizeof(senderAddress);

    while (true) {

        int bytes = recvfrom(serverSocket, buffer,
                             1023, 0,
                             (sockaddr*)&senderAddress,
                             &addressSize);

        if (bytes == SOCKET_ERROR)
            break;

        buffer[bytes] = '\0';

        if (string(buffer) == "exit")
            break;

        cout << "Client: " << buffer << endl;
    }

    cout << "Client stopped sending. Type exit to close." << endl;
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create UDP socket
    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    // Server address
    sockaddr_in serverAddress = {};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind server socket
    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR) {

        cout << "Binding failed!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Client address
    sockaddr_in clientAddress = {};

    clientAddress.sin_family = AF_INET;
    clientAddress.sin_port = htons(8081);
    clientAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "UDP Server started!" << endl;
    cout << "Type messages or exit to stop." << endl;

    // Create threads
    thread sender(sendMessages, serverSocket, clientAddress);
    thread receiver(receiveMessages, serverSocket);

    // Wait for threads
    sender.join();
    receiver.join();

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
