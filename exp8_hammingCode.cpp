#include <bits/stdc++.h>
using namespace std;
void calculateParityBits(vector<int> &code)
{
    code[0] = code[2] ^ code[4] ^ code[6];
    code[1] = code[2] ^ code[5] ^ code[6];
    code[3] = code[4] ^ code[5] ^ code[6];
}
vector<int> hammingEncode(vector<int> &data)
{
    vector<int> code(7, 0);
    code[2] = data[0];
    code[4] = data[1];
    code[5] = data[2];
    code[6] = data[3];
    calculateParityBits(code);
    return code;
}

void hammingDecode(vector<int> &receivedCode)
{
    int p1 = receivedCode[0] ^ receivedCode[2] ^ receivedCode[4] ^ receivedCode[6];
    int p2 = receivedCode[1] ^ receivedCode[2] ^ receivedCode[5] ^ receivedCode[6];
    int p3 = receivedCode[3] ^ receivedCode[4] ^ receivedCode[5] ^ receivedCode[6];
    int errorPosition = p1 * 1 + p2 * 2 + p3 * 4;
    if (errorPosition != 0)
    {
        cout << "Error detected at position: " << errorPosition << endl;
        receivedCode[errorPosition - 1] = !receivedCode[errorPosition - 1];
        cout << "Corrected received code: ";
    }
    else
    {
        cout << "No error detected." << endl;
    }
    for (int i = 0; i < 7; i++)
    {
        cout << receivedCode[i] << " ";
    }
    cout << endl;
    cout << "Decoded data: ";
    cout << receivedCode[2] << receivedCode[4] << receivedCode[5] << receivedCode[6] << endl;
}

int main()
{
    vector<int> data = {1, 0, 1, 1};
    cout << "Sender side encoding..." << endl;
    vector<int> encodedData = hammingEncode(data);
    cout << "Encoded Hamming code: ";
    for (int i = 0; i < 7; i++)
    {
        cout << encodedData[i] << " ";
    }
    cout << endl;
    vector<int> receivedCode = encodedData;
    receivedCode[3] = !receivedCode[3];
    cout << "\nReceiver side decoding..." << endl;
    hammingDecode(receivedCode);
    return 0;
}