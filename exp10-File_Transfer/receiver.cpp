#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress = {};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddress,
         sizeof(serverAddress));

    listen(serverSocket, 1);

    cout << "Waiting for sender..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    cout << "Sender connected!" << endl;

    // File transfer starts here

    ofstream file("received.txt", ios::binary);

    char buffer[1024];
    int bytesReceived;

    while ((bytesReceived = recv(clientSocket,
                                  buffer, 1024, 0)) > 0) {

        file.write(buffer, bytesReceived);
    }

    file.close();

    if (bytesReceived == 0)
        cout << "File received successfully!" << endl;
    else
        cout << "File transfer failed!" << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();

    return 0;
}