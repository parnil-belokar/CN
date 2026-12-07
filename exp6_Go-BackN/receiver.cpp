#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in receiver = {};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (sockaddr*)&receiver,
             sizeof(receiver)) == SOCKET_ERROR) {
        cout << "Binding failed" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    sockaddr_in sender = {};
    int senderSize = sizeof(sender);

    int expectedFrame = 0;
    int totalFrames = 6;
    bool frameLost = false;

    cout << "Receiver is ready..." << endl;

    while (expectedFrame < totalFrames) {

        char buffer[100];

        int bytes = recvfrom(sock, buffer, sizeof(buffer)-1,
                             0, (sockaddr*)&sender, &senderSize);

        if (bytes <= 0)
            continue;

        buffer[bytes] = '\0';

        int frame = stoi(buffer);

        // Simulate loss of Frame 1 only once
        if (frame == 1 && frameLost == false) {
            cout << "Frame 1 lost!" << endl;
            frameLost = true;
            continue;
        }

        if (frame == expectedFrame) {
            cout << "Accepted Frame: " << frame << endl;
            expectedFrame++;
        }
        else {
            cout << "Discarded Frame: " << frame << endl;
        }

        // Send cumulative acknowledgement
        int ack = expectedFrame - 1;
        string message = to_string(ack);

        sendto(sock, message.c_str(), message.size(), 0,
               (sockaddr*)&sender, senderSize);

        cout << "Sent ACK: " << ack << endl;
    }

    cout << "\nAll frames received successfully!" << endl;

    closesocket(sock);
    WSACleanup();

    return 0;
}
