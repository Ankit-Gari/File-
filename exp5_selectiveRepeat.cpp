#include <bits/stdc++.h>
using namespace std;
const int TOTAL_FRAMES = 6;
const int WINDOW_SIZE = 3;
const double LOSS_CHANCE = 0.2;
vector<bool> ack_received(TOTAL_FRAMES, false);
bool is_lost()
{
    return (rand() % 100) < (LOSS_CHANCE * 100);
}
void send_window(const vector<int> &frames, int base)
{
    for (int i = base; i < base + WINDOW_SIZE && i < TOTAL_FRAMES; i++)
    {
        if (!ack_received[i])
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
    }
}
void receive_acks(int base)
{
    for (int i = base; i < base + WINDOW_SIZE && i < TOTAL_FRAMES; i++)
    {
        if (!ack_received[i])
        {
            if (is_lost())
            {
                cout << "ACK for frame " << i << " lost." << endl;
            }
            else
            {
                cout << "ACK received for frame " << i << endl;
                ack_received[i] = true;
            }
        }
    }
}
void selective_repeat(const vector<int> &frames)
{
    int base = 0;
    while (base < TOTAL_FRAMES)
    {
        send_window(frames, base);
        receive_acks(base);
        while (base < TOTAL_FRAMES && ack_received[base])
        {
            base++;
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
    for (int i = 0; i < TOTAL_FRAMES; i++)
        frames[i] = i;
    selective_repeat(frames);
    return 0;
}