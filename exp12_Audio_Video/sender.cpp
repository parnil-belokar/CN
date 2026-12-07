#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    string fileName;

    cout << "Enter file name: ";
    getline(cin, fileName);

    ifstream file(fileName, ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        WSACleanup();
        return 1;
    }

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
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

    char buffer[4096];
    bool success = true;

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {

        int bytesRead = file.gcount();
        int totalSent = 0;

        while (totalSent < bytesRead) {

            int bytesSent = send(clientSocket,
                                 buffer + totalSent,
                                 bytesRead - totalSent, 0);

            if (bytesSent <= 0) {
                success = false;
                break;
            }

            totalSent += bytesSent;
        }

        if (!success)
            break;
    }

    if (file.bad())
        success = false;

    file.close();

    if (success)
        cout << "File sent successfully!" << endl;
    else
        cout << "File transfer failed!" << endl;

    shutdown(clientSocket, SD_SEND);
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
