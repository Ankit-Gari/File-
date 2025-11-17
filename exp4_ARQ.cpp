#include <iostream>
#include <chrono>
#include <thread>
using namespace std;
using namespace std::chrono;
bool ackReceived = false;

void receiver(int frame, bool simulateAckLoss)
{
    cout << "Receiver: Frame " << frame << " received." << endl;
    if (!simulateAckLoss)
    {
        cout << "Receiver: Sending ACK for Frame " << frame << endl;
        ackReceived = true;
    }
    else
    {
        cout << "Receiver: ACK for Frame " << frame << " lost (simulated)." << endl;
        ackReceived = false;
    }
}

void sender(int totalFrames, int timeoutMillis)
{
    for (int frame = 0; frame < totalFrames;)
    {
        ackReceived = false;
        cout << "\nSender: Sending Frame " << frame << endl;
        char simulateLoss;
        cout << "Simulate ACK loss for Frame " << frame << "? (y/n): ";
        cin >> simulateLoss;
        receiver(frame, simulateLoss == 'y' || simulateLoss == 'Y');
        auto start = high_resolution_clock::now();
        while (true)
        {
            auto now = high_resolution_clock::now();
            auto elapsed = duration_cast<milliseconds>(now - start);
            if (ackReceived)
            {
                cout << "Sender: ACK for Frame " << frame << " received." << endl;
                frame++; // Move to next frame
                break;
            }
            if (elapsed.count() >= timeoutMillis)
            {
                cout << "Sender: Timeout waiting for ACK of Frame " << frame << "!" << endl;
                cout << "Sender: Resending Frame " << frame << endl;
                break; // Exit loop and re-send
            }
            this_thread::sleep_for(milliseconds(100));
        }
    }
    cout << "\nAll frames sent and acknowledged successfully.\n";
}

int main()
{
    int totalFrames;
    int timeoutMillis;
    cout << "Enter number of frames to send: ";
    cin >> totalFrames;
    cout << "Enter timeout duration in milliseconds (e.g., 2000): ";
    cin >> timeoutMillis;
    sender(totalFrames, timeoutMillis);
    return 0;
}

//4