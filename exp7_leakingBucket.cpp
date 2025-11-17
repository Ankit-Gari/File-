#include <bits/stdc++.h>
using namespace std;

class LeakyBucket
{
private:
    int bucketCapacity;
    int leakRate;
    int currentWaterLevel;
    queue<int> dataQueue;

public:
    LeakyBucket(int capacity, int leakRate) : bucketCapacity(capacity), leakRate(leakRate), currentWaterLevel(0) {}
    
    void incomingData(int data)
    {
        if (currentWaterLevel + data <= bucketCapacity)
        {
            currentWaterLevel += data;
            cout << "Incoming data: " << data << " units\n";
        }
        else
        {
            cout << "Bucket overflow! Discarding incoming data: " << data << " units\n";
        }
    }

    void leakData()
    {
        if (currentWaterLevel > 0)
        {
            int dataLeaked = min(currentWaterLevel, leakRate);
            currentWaterLevel -= dataLeaked;
            cout << "Leaking data: " << dataLeaked << " units\n";
        }
    }

    void displayStatus()
    {
        cout << "Current water level in bucket: " << currentWaterLevel << "/" << bucketCapacity << "\n";
    }

    void runSimulation(int totalTime, int dataGenerationRate)
    {
        for (int time = 0; time < totalTime; ++time)
        {
            incomingData(dataGenerationRate);
            leakData();
            displayStatus();
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
};

int main()
{
    int bucketCapacity = 10;
    int leakRate = 3;
    int dataGenerationRate = 4;
    LeakyBucket bucket(bucketCapacity, leakRate);
    int simulationTime = 10;
    bucket.runSimulation(simulationTime, dataGenerationRate);
    return 0;
}