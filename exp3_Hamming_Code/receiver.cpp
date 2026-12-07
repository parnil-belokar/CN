#include <winsock2.h>
#include <ws2tcpip.h>
#include <bits/stdc++.h>

using namespace std;

// Detect error position
int detectError(vector<int>& hamming, int totalBits) {

    int errorPosition = 0;

    for (int p = 1; p <= totalBits; p = p * 2) {

        int parity = 0;

        for (int i = 1; i <= totalBits; i++) {

            if ((i & p) != 0) {
                parity = parity ^ hamming[i];
            }
        }

        if (parity == 1) {
            errorPosition += p;
        }
    }

    return errorPosition;
}

// Correct error
void correctError(vector<int>& hamming, int errorPosition) {

    if (errorPosition == 0) {
        cout << "No error detected" << endl;
    }
    else {

        cout << "Error detected at position: "
             << errorPosition << endl;

        hamming[errorPosition] = hamming[errorPosition] ^ 1;

        cout << "Error corrected successfully" << endl;
    }
}

// Display Hamming Code
void display(vector<int>& hamming, int totalBits) {

    for (int i = 1; i <= totalBits; i++) {
        cout << hamming[i];
    }

    cout << endl;
}

// Recover original data
void recoverData(vector<int>& hamming, int totalBits) {

    int p = 1;

    for (int i = 1; i <= totalBits; i++) {

        if (i == p) {
            p = p * 2;
        }
        else {
            cout << hamming[i];
        }
    }

    cout << endl;
}

int main() {

    // PART 1: SOCKET PROGRAMMING

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address = {};

    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&address,
             sizeof(address)) == SOCKET_ERROR ||
        listen(serverSocket, 5) == SOCKET_ERROR) {

        cout << "Server setup failed" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    cout << "Waiting for sender..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    if (clientSocket == INVALID_SOCKET) {
        cout << "Connection failed" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    cout << "Sender connected!" << endl;

    // Receive complete Hamming Code
    char buffer[1024];
    string message = "";

    int bytesReceived;

    while ((bytesReceived =
            recv(clientSocket, buffer, 1023, 0)) > 0) {

        buffer[bytesReceived] = '\0';
        message += buffer;
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    cout << "Received Hamming Code: " << message << endl;

    // PART 2: CONVERT STRING INTO VECTOR

    int totalBits = message.size();

    vector<int> hamming(totalBits + 1, 0);

    for (int i = 1; i <= totalBits; i++) {
        hamming[i] = message[i - 1] - '0';
    }

    // PART 3: HAMMING CODE ERROR DETECTION AND CORRECTION

    int errorPosition = detectError(hamming, totalBits);

    correctError(hamming, errorPosition);

    cout << "Corrected Hamming Code: ";
    display(hamming, totalBits);

    cout << "Recovered data: ";
    recoverData(hamming, totalBits);

    return 0;
}