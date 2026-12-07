#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main()
{
    // Initialize Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create UDP socket
    SOCKET receiverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    // Configure receiver address
    sockaddr_in receiverAddress = {};

    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(8080);
    receiverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(receiverSocket, (sockaddr*)&receiverAddress,
             sizeof(receiverAddress)) == SOCKET_ERROR)
    {
        cout << "Binding failed!" << endl;
        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    // Enter output file name
    string fileName;

    cout << "Enter name to save received file: ";
    getline(cin, fileName);

    // Create output file
    ofstream file(fileName, ios::binary);

    if (!file.is_open())
    {
        cout << "Unable to create file!" << endl;
        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];

    // Store sender address
    sockaddr_in senderAddress = {};
    int addressSize = sizeof(senderAddress);

    cout << "Waiting for file..." << endl;

    // Receive file in chunks
    while (true)
    {
        int bytesReceived = recvfrom(
            receiverSocket, buffer, sizeof(buffer), 0,
            (sockaddr*)&senderAddress, &addressSize
        );

        if (bytesReceived == SOCKET_ERROR)
        {
            cout << "Receiving failed!" << endl;
            break;
        }

        // Empty packet indicates end of file
        if (bytesReceived == 0)
        {
            cout << "File receiving completed!" << endl;
            break;
        }

        file.write(buffer, bytesReceived);
    }

    // Close file and socket
    file.close();
    closesocket(receiverSocket);
    WSACleanup();

    return 0;
}