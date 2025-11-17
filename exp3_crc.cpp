#include <bits/stdc++.h>
using namespace std;
string findXor(string a, string b)
{
    int n = b.length();
    string result = "";
    for (int i = 1; i < n; i++)
    {
        if (a[i] == b[i])
            result += "0";
        else
            result += "1";
    }
    return result;
}
string mod2div(string dividend, string divisor)
{
    int n = dividend.length();
    int pick = divisor.length();
    string tmp = dividend.substr(0, pick);
    while (pick < n)
    {
        if (tmp[0] == '1')
            tmp = findXor(divisor, tmp) + dividend[pick];
        else
            tmp = findXor(string(pick, '0'), tmp) + dividend[pick];
        pick++;
    }
    if (tmp[0] == '1')
        tmp = findXor(divisor, tmp);
    else
        tmp = findXor(string(pick, '0'), tmp);
    return tmp;
}
string encodeData(string data, string key)
{
    int n = key.length();
    string paddedData = data + string(n - 1, '0');
    string remainder = mod2div(paddedData, key);
    return data + remainder;
}
int receiver(string code, string key)
{
    string remainder = mod2div(code, key);
    return (remainder.find('1') == string::npos) ? 1 : 0;
}
int main()
{
    string data, key;
    cout << "Enter Data" << endl;
    cin >> data;
    cout << "Enter Key" << endl;
    cin >> key;
    cout << "Sender Side" << endl;
    cout << "Data: " << data << endl;
    cout << "Key: " << key << endl;
    string code = encodeData(data, key);
    cout << "Encoded Data: " << code << endl
         << endl;
    cout << "Receiver Side" << endl;
    if (receiver(code, key))
        cout << "Data is correct (No errors detected)" << endl;
    else
        cout << "Data is incorrect (Error detected)" << endl;
    return 0;
}

// 11000001