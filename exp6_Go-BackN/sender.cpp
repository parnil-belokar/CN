#include <iostream>
#include <string>
#include <chrono>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;
using namespace chrono;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in receiver = {};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    int totalFrames = 6;
    int windowSize = 4;
    int base = 0;
    int nextFrame = 0;

    auto timer = steady_clock::now();

    while (base < totalFrames) {

        // Send frames inside the current window
        while (nextFrame < base + windowSize &&
               nextFrame < totalFrames) {

            string frame = to_string(nextFrame);

            sendto(sock, frame.c_str(), frame.size(), 0,
                   (sockaddr*)&receiver, sizeof(receiver));

            cout << "Sent Frame: " << nextFrame << endl;

            if (base == nextFrame)
                timer = steady_clock::now();

            nextFrame++;
        }

        // Calculate remaining timeout
        int elapsed = duration_cast<milliseconds>(
            steady_clock::now() - timer).count();

        int remaining = max(0, 2000 - elapsed);

        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(sock, &readSet);

        timeval timeout;
        timeout.tv_sec = remaining / 1000;
        timeout.tv_usec = (remaining % 1000) * 1000;

        int result = select(0, &readSet, NULL, NULL, &timeout);

        if (result > 0) {
            char buffer[100];

            int bytes = recvfrom(sock, buffer, sizeof(buffer)-1,
                                 0, NULL, NULL);

            if (bytes <= 0)
                continue;

            buffer[bytes] = '\0';

            int ack = stoi(buffer);

            cout << "Received ACK: " << ack << endl;

            if (ack >= base && ack < nextFrame) {
                base = ack + 1;
                timer = steady_clock::now();
            }
        }
        else if (result == 0) {
            cout << "\nTimeout! Resending from Frame "
                 << base << "\n" << endl;

            nextFrame = base;
        }
        else {
            cout << "Socket error" << endl;
            break;
        }
    }

    if (base == totalFrames)
        cout << "\nAll frames sent successfully!" << endl;

    closesocket(sock);
    WSACleanup();

    return 0;
}
