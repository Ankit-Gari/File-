#include <bits/stdc++.h>
using namespace std;
string bitStuffing(const string &data)
{
    string stuffed = "";
    int count = 0;
    for (char bit : data)
    {
        stuffed += bit;
        if (bit == '1')
        {
            count++;
            if (count == 5)
            {
                stuffed += '0';
                count = 0;
            }
        }
        else
        {
            count = 0;
        }
    }
    return stuffed;
}

string bitDestuffing(const string &stuffed)
{
    string destuffed = "";
    int count = 0;
    for (size_t i = 0; i < stuffed.size(); i++)
    {
        destuffed += stuffed[i];
        if (stuffed[i] == '1')
        {
            count++;
            if (count == 5 && i + 1 < stuffed.size() && stuffed[i + 1] == '0')
            {
                i++;
                count = 0;
            }
        }
        else
        {
            count = 0;
        }
    }
    return destuffed;
}

int main()
{
    string data;
    cout << "Enter the binary data: ";
    cin >> data;
    string stuffed = bitStuffing(data);
    cout << "\nAfter Bit Stuffing : " << stuffed << endl;
    string destuffed = bitDestuffing(stuffed);
    cout << "After Bit De-stuffing : " << destuffed << endl;
    return 0;
}


// 11111001010