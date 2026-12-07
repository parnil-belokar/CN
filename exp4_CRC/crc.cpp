#include <iostream>
#include <string>
using namespace std;

// Function to perform modulo-2 division
string divide(string data, string generator) {

    int dataLength = data.length();
    int genLength = generator.length();

    for (int i = 0; i <= dataLength - genLength; i++) {

        // Check the leftmost bit
        if (data[i] == '1') {

            // Perform XOR with generator
            for (int j = 0; j < genLength; j++) {

                if (data[i + j] == generator[j])
                    data[i + j] = '0';
                else
                    data[i + j] = '1';
            }
        }
    }

    // Return the last genLength - 1 bits
    return data.substr(dataLength - genLength + 1);
}

int main() {

    string data, generator, receivedData;

    cout << "Enter binary data: ";
    cin >> data;

    cout << "Enter generator: ";
    cin >> generator;

    // Sender side
    string appendedData = data;

    for (int i = 0; i < generator.length() - 1; i++) {
        appendedData += '0';
    }

    string remainder = divide(appendedData, generator);

    string codeword = data + remainder;

    cout << "\n--- Sender Side ---" << endl;
    cout << "Appended data: " << appendedData << endl;
    cout << "CRC remainder: " << remainder << endl;
    cout << "Transmitted codeword: " << codeword << endl;

    // Receiver side
    cout << "\n--- Receiver Side ---" << endl;
    cout << "Enter received codeword: ";
    cin >> receivedData;

    string receiverRemainder = divide(receivedData, generator);

    cout << "Receiver remainder: " << receiverRemainder << endl;

    bool error = false;

    for (char bit : receiverRemainder) {
        if (bit == '1') {
            error = true;
            break;
        }
    }

    if (error)
        cout << "Error detected!" << endl;
    else
        cout << "No error detected!" << endl;

    return 0;
}