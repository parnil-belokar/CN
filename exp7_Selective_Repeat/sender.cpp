
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <chrono>

using namespace std;
using namespace std::chrono;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in receiver = {};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    DWORD timeout = 100;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    const int totalFrames = 8;
    const int windowSize = 4;

    bool acknowledged[totalFrames] = {};

    steady_clock::time_point sentTime[totalFrames];

    int base = 0;
    int nextFrame = 0;

    while (base < totalFrames) {

        // Send new frames within the window
        while (nextFrame < base + windowSize &&
               nextFrame < totalFrames) {

            string frame = to_string(nextFrame);

            sendto(sock, frame.c_str(), frame.size(), 0,
                   (sockaddr*)&receiver, sizeof(receiver));

            cout << "Sent Frame: " << nextFrame << endl;

            sentTime[nextFrame] = steady_clock::now();

            nextFrame++;
        }

        // Receive acknowledgement
        char buffer[100];

        int bytes = recvfrom(sock, buffer, sizeof(buffer)-1,
                             0, NULL, NULL);

        if (bytes > 0) {

            buffer[bytes] = '\0';

            int ack = stoi(buffer);

            if (ack >= base && ack < nextFrame) {

                acknowledged[ack] = true;

                cout << "Received ACK: " << ack << endl;
            }
        }

        // Slide the sender window
        while (base < nextFrame && acknowledged[base]) {
            base++;
        }

        // Check timeout for each unacknowledged frame
        for (int i = base; i < nextFrame; i++) {

            if (!acknowledged[i] &&
                steady_clock::now() - sentTime[i]
                    >= seconds(2)) {

                string frame = to_string(i);

                sendto(sock, frame.c_str(), frame.size(), 0,
                       (sockaddr*)&receiver, sizeof(receiver));

                cout << "Timeout! Resending Frame: "
                     << i << endl;

                sentTime[i] = steady_clock::now();
            }
        }
    }

    cout << "\nAll frames transmitted successfully!" << endl;

    closesocket(sock);
    WSACleanup();

    return 0;
}
