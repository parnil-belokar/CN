
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>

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

        cout << "Binding failed!" << endl;

        closesocket(sock);
        WSACleanup();

        return 1;
    }

    const int totalFrames = 8;
    const int windowSize = 4;

    bool received[totalFrames] = {};

    bool frameLost = false;

    int base = 0;

    cout << "Receiver is waiting for frames..." << endl;

    while (true) {

        char buffer[100];

        sockaddr_in sender = {};
        int senderSize = sizeof(sender);

        int bytes = recvfrom(sock, buffer, sizeof(buffer)-1,
                             0, (sockaddr*)&sender, &senderSize);

        if (bytes <= 0) {
            continue;
        }

        buffer[bytes] = '\0';

        int frame = stoi(buffer);

        // Simulate loss of Frame 2 only once
        if (frame == 2 && !frameLost) {

            cout << "Frame 2 lost!" << endl;

            frameLost = true;

            continue;
        }

        // Check whether frame is valid
        if (frame < 0 || frame >= totalFrames) {
            continue;
        }

        // Accept frames within the receiver window
        if (frame >= base && frame < base + windowSize) {

            received[frame] = true;

            cout << "Received Frame: " << frame << endl;

        } else if (frame >= base + windowSize) {

            continue;
        }

        // Send individual acknowledgement
        string ack = to_string(frame);

        sendto(sock, ack.c_str(), ack.size(), 0,
               (sockaddr*)&sender, senderSize);

        cout << "Sent ACK: " << frame << endl;

        // Deliver frames in correct order
        while (base < totalFrames && received[base]) {

            cout << "Delivered Frame: " << base << endl;

            base++;
        }
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}
