#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress = {};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to receiver!" << endl;

    // File transfer starts here

    ifstream file("input.txt", ios::binary);

    if (!file.is_open()) {
        cout << "File not found!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];

    while (file.read(buffer, 1024) || file.gcount() > 0) {

        int bytesRead = file.gcount();
        int totalSent = 0;

        while (totalSent < bytesRead) {

            int bytesSent = send(clientSocket,
                                buffer + totalSent,
                                bytesRead - totalSent, 0);

            if (bytesSent <= 0) {
                cout << "Transfer failed!" << endl;
                closesocket(clientSocket);
                WSACleanup();
                return 1;
            }

            totalSent += bytesSent;
        }
    }

    file.close();

    shutdown(clientSocket, SD_SEND);

    cout << "File data sent successfully!" << endl;

    closesocket(clientSocket);

    WSACleanup();

    return 0;
}