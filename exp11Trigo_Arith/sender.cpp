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

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress = {};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(clientSocket, (sockaddr*)&serverAddress,
               sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Connection failed";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

    Calculator data = {};
    double result;

    cout << "\n+ : Addition";
    cout << "\n- : Subtraction";
    cout << "\n* : Multiplication";
    cout << "\n/ : Division";
    cout << "\ns : Sine";
    cout << "\nc : Cosine";
    cout << "\nt : Tangent";
    cout << "\nq : Exit\n";

    while(true)
    {
        cout << "\nEnter operation: ";
        cin >> data.operation;

        if(data.operation == 'q')
        {
            send(clientSocket, (char*)&data,
                 sizeof(data), 0);
            break;
        }

        if(data.operation == 's' ||
           data.operation == 'c' ||
           data.operation == 't')
        {
            cout << "Enter angle in degrees: ";
            cin >> data.num1;
            data.num2 = 0;
        }
        else if(data.operation == '+' ||
                data.operation == '-' ||
                data.operation == '*' ||
                data.operation == '/')
        {
            cout << "Enter two numbers: ";
            cin >> data.num1 >> data.num2;
        }
        else
        {
            cout << "Invalid operation" << endl;
            continue;
        }

        send(clientSocket, (char*)&data,
             sizeof(data), 0);

        int bytes = recv(clientSocket, (char*)&result,
                         sizeof(result), 0);

        if(bytes != sizeof(result))
            break;

        cout << "Result: " << result << endl;
    }

    closesocket(clientSocket);

    WSACleanup();

    return 0;
}