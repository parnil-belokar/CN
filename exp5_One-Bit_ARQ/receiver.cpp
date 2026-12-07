#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main() {
    // Initialize Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create UDP socket
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    // Receiver address
    sockaddr_in receiverAddress{};
    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(8080);
    receiverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(sock, (sockaddr*)&receiverAddress,
         sizeof(receiverAddress));

    int expectedSequence = 0;

    cout << "Receiver is waiting for frames..." << endl;

    while (true) {

        char buffer[1024];

        sockaddr_in senderAddress{};
        int addressSize = sizeof(senderAddress);

        // Receive frame
        int bytesReceived = recvfrom(
            sock, buffer, sizeof(buffer) - 1, 0,
            (sockaddr*)&senderAddress, &addressSize
        );

        if (bytesReceived <= 0)
            continue;

        buffer[bytesReceived] = '\0';

        string frame = buffer;

        // Extract sequence number and data
        int sequenceNumber = frame[0] - '0';
        string data = frame.substr(1);

        if (sequenceNumber != 0 && sequenceNumber != 1)
            continue;

        cout << "\nReceived frame: " << frame << endl;

        if (sequenceNumber == expectedSequence) {

            cout << "Data accepted: " << data << endl;

            expectedSequence = 1 - expectedSequence;

            char choice;
            cout << "Simulate ACK loss? (y/n): ";
            cin >> choice;

            if (choice == 'y') {
                cout << "ACK lost!" << endl;
                continue;
            }
        }
        else {
            cout << "Duplicate frame detected!" << endl;
            cout << "Data discarded!" << endl;
        }

        // Send acknowledgement
        string ack = to_string(sequenceNumber);

        sendto(sock, ack.c_str(), ack.size(), 0,
               (sockaddr*)&senderAddress,
               sizeof(senderAddress));

        cout << "ACK " << sequenceNumber
             << " sent!" << endl;
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}