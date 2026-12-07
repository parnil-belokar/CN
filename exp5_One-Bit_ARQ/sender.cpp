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
    receiverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Set timeout of 3 seconds
    DWORD timeout = 3000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               (const char*)&timeout, sizeof(timeout));

    int sequenceNumber = 0;
    int totalFrames;

    cout << "Enter number of frames: ";
    cin >> totalFrames;
    cin.ignore();

    for (int i = 0; i < totalFrames; i++) {

        string data;
        cout << "\nEnter data: ";
        getline(cin, data);

        string frame = to_string(sequenceNumber) + data;

        char choice;
        cout << "Simulate frame loss? (y/n): ";
        cin >> choice;
        cin.ignore();

        bool frameLost = (choice == 'y');

        while (true) {

            if (frameLost) {
                cout << "Frame " << sequenceNumber
                     << " lost!" << endl;

                frameLost = false;
            }
            else {
                sendto(sock, frame.c_str(), frame.size(), 0,
                       (sockaddr*)&receiverAddress,
                       sizeof(receiverAddress));

                cout << "Sent frame: " << frame << endl;
            }

            // Wait for acknowledgement
            char ack[2];

            int bytesReceived = recvfrom(
                sock, ack, sizeof(ack), 0, NULL, NULL
            );

            if (bytesReceived == 1 &&
                ack[0] == '0' + sequenceNumber) {

                cout << "ACK " << sequenceNumber
                     << " received!" << endl;

                sequenceNumber = 1 - sequenceNumber;
                break;
            }

            cout << "Timeout or incorrect ACK!"
                 << endl;

            cout << "Retransmitting frame..." << endl;
        }
    }

    cout << "\nAll frames sent successfully!" << endl;

    closesocket(sock);
    WSACleanup();

    return 0;
}