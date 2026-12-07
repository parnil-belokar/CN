#include <iostream>
#include <winsock2.h>
#include <cmath>
using namespace std;

struct Calculator
{
    char operation;
    double num1;
    double num2;
};

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress = {};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddress,
         sizeof(serverAddress));

    listen(serverSocket, 1);

    cout << "Waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    cout << "Client connected!" << endl;

    Calculator data;
    double result;
    double pi = acos(-1);

    while(true)
    {
        int bytes = recv(clientSocket, (char*)&data,
                         sizeof(data), 0);

        if(bytes != sizeof(data) || data.operation == 'q')
            break;

        double angle = data.num1 * pi / 180;

        switch(data.operation)
        {
            case '+':
                result = data.num1 + data.num2;
                break;

            case '-':
                result = data.num1 - data.num2;
                break;

            case '*':
                result = data.num1 * data.num2;
                break;

            case '/':
                result = data.num1 / data.num2;
                break;

            case 's':
                result = sin(angle);
                break;

            case 'c':
                result = cos(angle);
                break;

            case 't':
                result = tan(angle);
                break;

            default:
                result = 0;
        }

        cout << "Calculated result: " << result << endl;

        send(clientSocket, (char*)&result,
             sizeof(result), 0);
    }

    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();

    return 0;
}