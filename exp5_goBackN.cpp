#include <bits/stdc++.h>
using namespace std;
const int TOTAL_FRAMES = 8;
const int WINDOW_SIZE = 4;
const double LOSS_CHANCE = 0.2;
int base = 0;
int next_seq = 0;
int expected_ack = 0;
bool is_lost()
{
    return (rand() % 100) < (LOSS_CHANCE * 100);
}
void send_window(const vector<int> &frames)
{
    for (int i = next_seq; i < base + WINDOW_SIZE && i < TOTAL_FRAMES; i++)
    {
        cout << "Sending frame " << frames[i];
        if (is_lost())
        {
            cout << " [LOST]" << endl;
        }
        else
        {
            cout << " [OK]" << endl;
        }
    }
    next_seq = base + WINDOW_SIZE;
}
int receive_ack(const vector<int> &frames)
{
    for (int i = base; i < base + WINDOW_SIZE && i < TOTAL_FRAMES; i++)
    {
        if (is_lost())
        {
            cout << "ACK for frame " << i << " lost." << endl;
            return base; // Timeout triggered
        }
        else
        {
            cout << "ACK received for frame " << i << endl;
            expected_ack = i + 1;
        }
    }
    return expected_ack;
}
void go_back_n(const vector<int> &frames)
{
    while (base < TOTAL_FRAMES)
    {
        send_window(frames);
        int ack = receive_ack(frames);
        if (ack > base)
        {
            base = ack;
        }
        else
        {
            cout << "Timeout! Resending from frame " << base << endl;
            next_seq = base;
        }
        cout << "Window slides to " << base << "\n"
             << endl;
    }
    cout << "All frames sent and acknowledged." << endl;
}
int main()
{
    srand(time(0));
    vector<int> frames(TOTAL_FRAMES);
    for (int i = 0; i < TOTAL_FRAMES; ++i)
        frames[i] = i;
    go_back_n(frames);
    return 0;
}