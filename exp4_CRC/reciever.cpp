#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string divide(string data, string generator) {

    int n = data.length();
    int m = generator.length();

    for (int i = 0; i <= n - m; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < m; j++) {
                if (data[i + j] == generator[j])
                    data[i + j] = '0';
                else
                    data[i + j] = '1';
            }
        }
    }

    return data.substr(n - m + 1);
}

int main() {

    // Initialize Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create TCP socket
    SOCKET receiverSocket = socket(AF_INET, SOCK_STREAM, 0);

    // Set receiver address
    sockaddr_in receiverAddress{};
    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(8080);
    receiverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(receiverSocket,
        (sockaddr*)&receiverAddress,
        sizeof(receiverAddress)) == SOCKET_ERROR) {

        cout << "Binding failed!" << endl;
        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    // Listen for incoming connection
    listen(receiverSocket, 1);

    cout << "Waiting for sender..." << endl;

    // Accept connection
    SOCKET senderSocket = accept(receiverSocket, NULL, NULL);

    if (senderSocket == INVALID_SOCKET) {
        cout << "Connection failed!" << endl;
        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Sender connected!" << endl;

    // Receive codeword
    char buffer[1024];
    string receivedData;
    int bytesReceived;

    while ((bytesReceived = recv(
        senderSocket, buffer, sizeof(buffer), 0)) > 0) {

        receivedData.append(buffer, bytesReceived);
    }

    string generator = "1011";

    if (bytesReceived == 0 &&
        receivedData.length() >= generator.length()) {

        cout << "Received codeword: " << receivedData << endl;

        // CRC verification
        string remainder = divide(receivedData, generator);

        cout << "Receiver remainder: " << remainder << endl;

        bool error = false;

        for (char bit : remainder) {
            if (bit == '1') {
                error = true;
                break;
            }
        }

        if (error)
            cout << "Error detected!" << endl;
        else
            cout << "No error detected!" << endl;
    }
    else {
        cout << "Invalid or incomplete data received!" << endl;
    }

    // Close sockets
    closesocket(senderSocket);
    closesocket(receiverSocket);
    WSACleanup();

    return 0;
}