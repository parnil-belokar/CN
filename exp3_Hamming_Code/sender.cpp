#include <winsock2.h>
#include <ws2tcpip.h>
#include <bits/stdc++.h>

using namespace std;

// Calculate number of parity bits
int calculateParityBits(int dataBits) {

    int parityBits = 0;

    while (pow(2, parityBits) < dataBits + parityBits + 1) {
        parityBits++;
    }

    return parityBits;
}

// Insert data bits
void insertDataBits(vector<int>& hamming, string binary,
                    int totalBits) {

    int index = 0;
    int p = 1;

    for (int i = 1; i <= totalBits; i++) {

        if (i == p) {
            p = p * 2;
        }
        else {
            hamming[i] = binary[index] - '0';
            index++;
        }
    }
}

// Generate Hamming Code
void generateHammingCode(vector<int>& hamming, int totalBits) {

    for (int p = 1; p <= totalBits; p = p * 2) {

        int parity = 0;

        for (int i = 1; i <= totalBits; i++) {

            if ((i & p) != 0) {
                parity = parity ^ hamming[i];
            }
        }

        hamming[p] = parity;
    }
}

// Display Hamming Code
void display(vector<int>& hamming, int totalBits) {

    for (int i = 1; i <= totalBits; i++) {
        cout << hamming[i];
    }

    cout << endl;
}

// Introduce error
void introduceError(vector<int>& hamming, int error) {

    if (error != 0) {
        hamming[error] = hamming[error] ^ 1;
    }
}

int main() {

    // PART 1: HAMMING CODE GENERATION

    int dataBits;
    string binary;

    cout << "Enter number of data bits: ";
    cin >> dataBits;

    cout << "Enter binary data: ";
    cin >> binary;

    int parityBits = calculateParityBits(dataBits);
    int totalBits = dataBits + parityBits;

    vector<int> hamming(totalBits + 1, 0);

    insertDataBits(hamming, binary, totalBits);

    generateHammingCode(hamming, totalBits);

    cout << "Generated Hamming Code: ";
    display(hamming, totalBits);

    int error;

    cout << "Enter error position (0 for no error): ";
    cin >> error;

    introduceError(hamming, error);

    cout << "Hamming Code to be transmitted: ";
    display(hamming, totalBits);


    // PART 2: CONVERT VECTOR INTO STRING

    string message = "";

    for (int i = 1; i <= totalBits; i++) {
        message += hamming[i] + '0';
    }


    // PART 3: SOCKET PROGRAMMING

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address = {};

    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&address,
                sizeof(address)) < 0) {

        cout << "Connection failed" << endl;

        closesocket(clientSocket);
        WSACleanup();

        return 0;
    }

    cout << "Connected to receiver!" << endl;

    // Send complete Hamming Code
    int totalSent = 0;

    while (totalSent < message.size()) {

        int sent = send(clientSocket,
                        message.c_str() + totalSent,
                        message.size() - totalSent, 0);

        if (sent <= 0) {
            cout << "Sending failed" << endl;
            closesocket(clientSocket);
            WSACleanup();
            return 0;
        }

        totalSent += sent;
    }

    cout << "Hamming Code sent successfully!" << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}