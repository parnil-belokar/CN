#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddress,
         sizeof(serverAddress));

    listen(serverSocket, 1);

    cout << "Waiting for sender..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    cout << "Sender connected!" << endl;

    string fileName;
    cout << "Enter name to save file: ";
    getline(cin, fileName);

    ofstream file(fileName, ios::binary);

    if (!file) {
        cout << "Cannot create file!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    char buffer[4096];
    int bytesReceived;

    while ((bytesReceived = recv(clientSocket, buffer,
                                 sizeof(buffer), 0)) > 0) {

        file.write(buffer, bytesReceived);
    }

    file.close();

    if (bytesReceived == 0 && file)
        cout << "File received successfully!" << endl;
    else
        cout << "File transfer failed!" << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
