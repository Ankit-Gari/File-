#include <bits/stdc++.h>
using namespace std;
#define INF 1e9
class Router
{
public:
    int id;
    vector<int> distances;
    vector<int> neighbors;
    Router() : id(-1) {}
    Router(int id, int totalRouters)
    {
        this->id = id;
        distances.resize(totalRouters, INF);
        distances[id] = 0;
    }
    void addNeighbor(int neighborId, int cost)
    {
        neighbors.push_back(neighborId);
        distances[neighborId] = cost;
    }
    void printRoutingTable() const
    {
        cout << "Routing table for Router " << id << ":\n";
        for (int i = 0; i < distances.size(); ++i)
        {
            if (distances[i] == INF)
            {
                cout << "To Router " << i << ": INF\n";
            }
            else
            {
                cout << "To Router " << i << ": " << distances[i] << endl;
            }
        }
        cout << endl;
    }
};

class DistanceVectorRouting
{
private:
    vector<Router> routers;
    int totalRouters;
    bitset<32> updatedRouters;

public:
    DistanceVectorRouting(int n)
    {
        totalRouters = n;
        routers.resize(n);
        for (int i = 0; i < n; ++i)
        {
            routers[i] = Router(i, n);
        }
    }
    void addLink(int router1, int router2, int cost)
    {
        routers[router1].addNeighbor(router2, cost);
        routers[router2].addNeighbor(router1, cost);
    }
    void updateRoutingTable()
    {
        updatedRouters.reset();
        bool changed = false;
        for (int i = 0; i < totalRouters; ++i)
        {
            for (int neighbor : routers[i].neighbors)
            {
                for (int j = 0; j < totalRouters; ++j)
                {
                    int newDist = routers[i].distances[neighbor] + routers[neighbor].distances[j];
                    if (routers[i].distances[j] > newDist)
                    {
                        routers[i].distances[j] = newDist;
                        updatedRouters.set(i);
                        changed = true;
                    }
                }
            }
        }
        if (!changed)
        {
            cout << "Network has converged." << endl;
        }
    }
    void run()
    {
        cout << "Running Distance Vector Routing Protocol...\n";
        bool converged = false;
        while (!converged)
        {
            updateRoutingTable();
            converged = !updatedRouters.any();
            for (int i = 0; i < totalRouters; ++i)
            {
                routers[i].printRoutingTable();
            }
            if (converged)
            {
                cout << "Final Convergence Reached!\n";
            }
        }
    }
};

int main()
{
    int n = 4;
    DistanceVectorRouting dvr(n);
    dvr.addLink(0, 1, 1);
    dvr.addLink(0, 2, 4);
    dvr.addLink(1, 2, 2);
    dvr.addLink(2, 3, 1);
    dvr.run();
    return 0;
}