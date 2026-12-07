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
    SOCKET senderSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    // Configure receiver address
    sockaddr_in receiverAddress = {};

    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(8080);
    receiverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Enter file name
    string fileName;

    cout << "Enter file name: ";
    getline(cin, fileName);

    // Open file in binary mode
    ifstream file(fileName, ios::binary);

    if (!file.is_open())
    {
        cout << "File not found!" << endl;
        closesocket(senderSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];

    // Send file in chunks
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        int bytesRead = file.gcount();

        sendto(senderSocket, buffer, bytesRead, 0,
               (sockaddr*)&receiverAddress,
               sizeof(receiverAddress));
    }

    // Send empty packet to indicate end of file
    sendto(senderSocket, "", 0, 0,
           (sockaddr*)&receiverAddress,
           sizeof(receiverAddress));

    cout << "File sending completed!" << endl;

    // Close file and socket
    file.close();
    closesocket(senderSocket);
    WSACleanup();

    return 0;
}