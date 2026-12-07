#include <bits/stdc++.h>
using namespace std;

// Draw waveform using a matrix
void drawWaveform(vector<int> signal, int width)
{
    int columns = signal.size() * width + 1;

    vector<vector<char>> grid(3, vector<char>(columns, ' '));

    for (int i = 0; i < signal.size(); i++)
    {
        int row = 1 - signal[i];
        int start_column = i * width;

        // Draw horizontal line
        for (int j = start_column; j <= start_column + width; j++)
            grid[row][j] = '-';

        // Draw vertical transition
        if (i > 0 && signal[i] != signal[i - 1])
        {
            int previousRow = 1 - signal[i - 1];

            for (int r = min(row, previousRow);
                 r <= max(row, previousRow); r++)
            {
                grid[r][start_column] = '|';
            }

            // Connect the corners
            grid[row][start_column] = '+';
            grid[previousRow][start_column] = '+';
        }
    }

    // Print waveform
    for (int i = 0; i < 3; i++)
    {
        cout << setw(2) << 1 - i << " : ";

        for (char ch : grid[i])
            cout << ch;

        cout << endl;
    }
}

// 1. Unipolar NRZ
void unipolarNRZ(string data)
{
    vector<int> signal;

    for (char bit : data)
        signal.push_back(bit - '0');

    cout << "\nUnipolar NRZ:\n";
    drawWaveform(signal, 6);
}

// 2. Polar NRZ
void polarNRZ(string data)
{
    vector<int> signal;

    for (char bit : data)
        signal.push_back(bit == '0' ? -1 : 1);

    cout << "\nPolar NRZ:\n";
    drawWaveform(signal, 6);
}

// 3. NRZ Inverted
void nrzInverted(string data)
{
    vector<int> signal;
    int voltage = -1;

    for (char bit : data)
    {
        if (bit == '1')
            voltage = -voltage;

        signal.push_back(voltage);
    }

    cout << "\nNRZ Inverted:\n";
    drawWaveform(signal, 6);
}

// 4. Bipolar Encoding
void bipolarEncoding(string data)
{
    vector<int> signal;
    int voltage = 1;

    for (char bit : data)
    {
        if (bit == '0')
            signal.push_back(0);
        else
        {
            signal.push_back(voltage);
            voltage = -voltage;
        }
    }

    cout << "\nBipolar Encoding:\n";
    drawWaveform(signal, 6);
}

// 5. Manchester Encoding
void manchesterEncoding(string data)
{
    vector<int> signal;

    for (char bit : data)
    {
        int voltage = (bit == '0' ? 1 : -1);

        signal.push_back(voltage);
        signal.push_back(-voltage);
    }

    cout << "\nManchester Encoding:\n";
    drawWaveform(signal, 3);
}

// 6. Differential Manchester Encoding
void differentialManchester(string data)
{
    vector<int> signal;
    int voltage = 1;

    for (char bit : data)
    {
        if (bit == '0')
            voltage = -voltage;

        signal.push_back(voltage);

        voltage = -voltage;

        signal.push_back(voltage);
    }

    cout << "\nDifferential Manchester:\n";
    drawWaveform(signal, 3);
}

int main()
{
    string data;

    cout << "Enter binary data: ";
    cin >> data;

    unipolarNRZ(data);
    polarNRZ(data);
    nrzInverted(data);
    bipolarEncoding(data);
    manchesterEncoding(data);
    differentialManchester(data);

    return 0;
}