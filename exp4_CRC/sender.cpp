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
    SOCKET senderSocket = socket(AF_INET, SOCK_STREAM, 0);

    // Receiver address
    sockaddr_in receiverAddress{};
    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(8080);
    receiverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to receiver
    if (connect(senderSocket,
        (sockaddr*)&receiverAddress,
        sizeof(receiverAddress)) == SOCKET_ERROR) {

        cout << "Connection failed!" << endl;
        closesocket(senderSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to receiver!" << endl;

    // CRC generation
    string data, generator = "1011";

    cout << "Enter binary data: ";
    cin >> data;

    string appendedData = data;

    for (int i = 0; i < generator.length() - 1; i++) {
        appendedData += '0';
    }

    string remainder = divide(appendedData, generator);
    string codeword = data + remainder;

    cout << "Generator: " << generator << endl;
    cout << "CRC remainder: " << remainder << endl;
    cout << "Codeword: " << codeword << endl;

    // Introduce error for demonstration
    int position;

    cout << "Enter bit position to corrupt (0 for no error): ";
    cin >> position;

    if (position > 0 && position <= codeword.length()) {

        if (codeword[position - 1] == '0')
            codeword[position - 1] = '1';
        else
            codeword[position - 1] = '0';
    }

    // Send codeword
    int totalSent = 0;

    while (totalSent < codeword.length()) {
        int bytesSent = send(
            senderSocket,
            codeword.c_str() + totalSent,
            codeword.length() - totalSent,
            0
        );

        if (bytesSent <= 0) {
            cout << "Sending failed!" << endl;
            closesocket(senderSocket);
            WSACleanup();
            return 1;
        }

        totalSent += bytesSent;
    }

    cout << "Sent codeword: " << codeword << endl;

    // Close connection
    closesocket(senderSocket);
    WSACleanup();

    return 0;
}